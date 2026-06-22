#include "lol_sim.hpp"
#include <algorithm>
#include <cmath>
#include <sstream>

namespace lol {

// ---- Helper: ma pasywę? ----
static bool hasPassive(const Champion& c, ItemPassive p) {
    for (auto& it : c.items)
        if (it->passive == p) return true;
    return false;
}

// ---- Helper: ma runę? ----
static bool hasRune(const Champion& c, RuneEffect e) {
    for (auto& r : c.runes)
        if (r->effect == e) return true;
    return false;
}

// ---- Helper: znajdź runę i jej wartość ----
static const Rune* findRune(const Champion& c, RuneEffect e) {
    for (auto& r : c.runes)
        if (r->effect == e) return r.get();
    return nullptr;
}

// ---- Helper: znajdź item passive i jego wartość ----
static const Item* findItem(const Champion& c, ItemPassive p) {
    for (auto& it : c.items)
        if (it->passive == p) return it.get();
    return nullptr;
}

// ---- On-hit effects ----
static DamageBreakdown applyOnHitEffects(Champion& attacker, Champion& target, double baseAd) {
    DamageBreakdown dmg;

    // Blade of the Ruined King — % current HP physical
    if (auto* it = findItem(attacker, ItemPassive::BotrkPassive)) {
        double pct = it->passiveValue;
        double botrkDmg = target.currentHp * pct;
        // Melee vs ranged: uproszczenie: 6% dla wszystkich
        dmg.physical += botrkDmg;
    }

    // Wit's End — magic on hit
    if (auto* it = findItem(attacker, ItemPassive::WitSEnd)) {
        double wd = it->passiveValue + attacker.effectiveAp() * 0.25;
        dmg.magic += wd;
    }

    // Nashor's Tooth — AP on hit
    if (auto* it = findItem(attacker, ItemPassive::NashorsTooth)) {
        double nd = it->passiveValue + attacker.effectiveAp() * it->passiveValue2;
        dmg.magic += nd;
    }

    // Titanic Hydra — % max HP physical
    if (auto* it = findItem(attacker, ItemPassive::TitanicHydra)) {
        double td = attacker.effectiveHp() * 0.012; // ~1.2% max HP
        dmg.physical += td;
    }

    // Statikk Shiv — energized lightning (uproszczenie: co 4 atak)
    // (obsługiwane w simulatorze przez licznik ataków)

    // Lich Bane / Trinity Force / Sheen — spellblade (co 1.5s po spellu)
    // (uproszczenie: ignorujemy CD, dajemy spellblade co 2s w symulacji)

    return dmg;
}

// ---- Burn effects (per tick) ----
static DamageBreakdown applyBurnEffects(Champion& source, Champion& target, double dt) {
    DamageBreakdown dmg;

    // Liandry's Torment — % current HP per second
    if (auto* it = findItem(source, ItemPassive::LiandrysTorment)) {
        double burnDmg = target.currentHp * it->passiveValue * dt;
        dmg.magic += burnDmg;
    }

    // Demonic Embrace — % max HP per second
    if (auto* it = findItem(source, ItemPassive::DemonicEmbrace)) {
        double burnDmg = target.effectiveHp() * it->passiveValue * dt;
        dmg.magic += burnDmg;
    }

    return dmg;
}

// ---- Rune effects on hit ----
static DamageBreakdown applyRuneOnHit(Champion& attacker, Champion& target,
                                       int& conquerorStacks, int& ptStacks) {
    DamageBreakdown dmg;

    // Conqueror — stacking adaptive force
    if (hasRune(attacker, RuneEffect::Conqueror)) {
        if (conquerorStacks < 12) conquerorStacks++;
    }

    // Press the Attack — 3 hits → bonus dmg
    if (hasRune(attacker, RuneEffect::PressTheAttack)) {
        ptStacks++;
        if (ptStacks >= 3) {
            dmg.trueDmg += 40 + 0.40 * attacker.effectiveAd() + 0.25 * attacker.effectiveAp();
            ptStacks = 0;
        }
    }

    // Dark Harvest — execute bonus (if target below 50% HP)
    if (hasRune(attacker, RuneEffect::DarkHarvest) && target.currentHp < target.effectiveHp() * 0.5) {
        double dh = 20 + 5 + 0.80 * (attacker.effectiveAd() - attacker.baseAd - attacker.adPerLevel * (attacker.level - 1))
                    + 0.15 * attacker.effectiveAp();
        dmg.magic += dh; // uproszczenie: traktujemy jako magic
    }

    return dmg;
}

// ---- Armor/MR after penetration ----
double CombatSimulator::effectiveArmorAfterPen(double armor, double lethality,
                                                 double pctArmorPen) {
    double a = armor * (1.0 - pctArmorPen) - lethality;
    return std::max(a, 0.0);
}
double CombatSimulator::effectiveMrAfterPen(double mr, double flatMagicPen,
                                              double pctMagicPen) {
    double m = mr * (1.0 - pctMagicPen) - flatMagicPen;
    return std::max(m, 0.0);
}

// ---- Main simulation ----
SimResult CombatSimulator::simulate(Champion& attacker, Champion& defender, double maxDuration) {
    SimResult result;
    std::ostringstream log;

    attacker.fullHeal();
    defender.fullHeal();

    double time = 0;
    double dt = 0.05; // 50ms tick = 20 ticks/sec

    // Attack cooldowns
    double atkCdA = 0, atkCdD = 0;
    // On-hit counters
    int conquerorStacksA = 0, conquerorStacksD = 0;
    int ptStacksA = 0, ptStacksD = 0;
    int attackCountA = 0, attackCountD = 0;
    int statikkCountA = 0, statikkCountD = 0;
    // Spellblade CD
    double spellbladeCdA = 0, spellbladeCdD = 0;

    while (time < maxDuration) {
        bool aAlive = attacker.isAlive();
        bool dAlive = defender.isAlive();
        if (!aAlive || !dAlive) break;

        // Tick status
        attacker.tickStatus(dt);
        defender.tickStatus(dt);

        // Regen
        attacker.currentHp = std::min(attacker.currentHp + attacker.effectiveHpRegen() * dt,
                                        attacker.effectiveHp());
        defender.currentHp = std::min(defender.currentHp + defender.effectiveHpRegen() * dt,
                                        defender.effectiveHp());

        // Burn effects (attacker → defender)
        {
            auto burn = applyBurnEffects(attacker, defender, dt);
            if (burn.total() > 0) {
                defender.takeDamage(burn.magic, DamageType::Magic, attacker);
                result.attackerDamage.magic += burn.magic;
            }
        }
        // Burn effects (defender → attacker)
        {
            auto burn = applyBurnEffects(defender, attacker, dt);
            if (burn.total() > 0) {
                attacker.takeDamage(burn.magic, DamageType::Magic, defender);
                result.defenderDamage.magic += burn.magic;
            }
        }

        // Attacker attacks
        if (atkCdA <= 0 && attacker.canAct()) {
            double ad = attacker.effectiveAd();
            // Crit roll (uproszczenie: expected value)
            double critChance = attacker.effectiveCrit();
            double critMult = attacker.effectiveCritDmg();
            double rawAd = ad * (1.0 - critChance + critChance * critMult);

            // On-hit physical
            DamageBreakdown onHit = applyOnHitEffects(attacker, defender, ad);
            DamageBreakdown runeDmg = applyRuneOnHit(attacker, defender, conquerorStacksA, ptStacksA);

            // Spellblade
            if (spellbladeCdA <= 0) {
                if (hasPassive(attacker, ItemPassive::TrinityForce)) {
                    onHit.physical += ad * 2.0; // 200% base AD
                    spellbladeCdA = 1.5;
                } else if (hasPassive(attacker, ItemPassive::LichBane)) {
                    onHit.magic += ad * 0.75 + attacker.effectiveAp() * 0.50;
                    spellbladeCdA = 1.5;
                } else if (hasPassive(attacker, ItemPassive::Sheen)) {
                    onHit.physical += ad * 1.0;
                    spellbladeCdA = 1.5;
                }
            }

            // Statikk Shiv (co ~4 ataki)
            attackCountA++;
            if (hasPassive(attacker, ItemPassive::StatikkShiv) && attackCountA % 4 == 0) {
                onHit.magic += 80 + 0.0; // uproszczenie
            }

            // Apply physical damage
            double totalPhys = rawAd + onHit.physical + runeDmg.physical;
            if (totalPhys > 0) {
                defender.takeDamage(totalPhys, DamageType::Physical, attacker);
                result.attackerDamage.physical += totalPhys;
            }
            // Apply magic damage
            double totalMagic = onHit.magic + runeDmg.magic;
            if (totalMagic > 0) {
                defender.takeDamage(totalMagic, DamageType::Magic, attacker);
                result.attackerDamage.magic += totalMagic;
            }
            // Apply true damage
            if (runeDmg.trueDmg > 0) {
                defender.currentHp -= runeDmg.trueDmg;
                result.attackerDamage.trueDmg += runeDmg.trueDmg;
            }

            // Life steal
            double ls = attacker.effectiveLifeSteal();
            if (ls > 0) {
                double healed = rawAd * ls; // lifesteal from raw AD only
                attacker.heal(healed);
            }

            result.attackerHits++;
            atkCdA = 1.0 / attacker.effectiveAs();

            if (verbose) {
                log << "[" << time << "s] " << attacker.name << " hits " << defender.name
                    << " for " << (totalPhys + totalMagic + runeDmg.trueDmg)
                    << " (def HP: " << defender.currentHp << "/" << defender.effectiveHp() << ")\n";
            }
        }

        // Defender attacks
        if (atkCdD <= 0 && defender.canAct()) {
            double ad = defender.effectiveAd();
            double critChance = defender.effectiveCrit();
            double critMult = defender.effectiveCritDmg();
            double rawAd = ad * (1.0 - critChance + critChance * critMult);

            DamageBreakdown onHit = applyOnHitEffects(defender, attacker, ad);
            DamageBreakdown runeDmg = applyRuneOnHit(defender, attacker, conquerorStacksD, ptStacksD);

            if (spellbladeCdD <= 0) {
                if (hasPassive(defender, ItemPassive::TrinityForce)) {
                    onHit.physical += ad * 2.0;
                    spellbladeCdD = 1.5;
                } else if (hasPassive(defender, ItemPassive::LichBane)) {
                    onHit.magic += ad * 0.75 + defender.effectiveAp() * 0.50;
                    spellbladeCdD = 1.5;
                } else if (hasPassive(defender, ItemPassive::Sheen)) {
                    onHit.physical += ad * 1.0;
                    spellbladeCdD = 1.5;
                }
            }

            attackCountD++;
            if (hasPassive(defender, ItemPassive::StatikkShiv) && attackCountD % 4 == 0) {
                onHit.magic += 80;
            }

            double totalPhys = rawAd + onHit.physical + runeDmg.physical;
            if (totalPhys > 0) {
                attacker.takeDamage(totalPhys, DamageType::Physical, defender);
                result.defenderDamage.physical += totalPhys;
            }
            double totalMagic = onHit.magic + runeDmg.magic;
            if (totalMagic > 0) {
                attacker.takeDamage(totalMagic, DamageType::Magic, defender);
                result.defenderDamage.magic += totalMagic;
            }
            if (runeDmg.trueDmg > 0) {
                attacker.currentHp -= runeDmg.trueDmg;
                result.defenderDamage.trueDmg += runeDmg.trueDmg;
            }

            double ls = defender.effectiveLifeSteal();
            if (ls > 0) {
                double healed = rawAd * ls;
                defender.heal(healed);
            }

            result.defenderHits++;
            atkCdD = 1.0 / defender.effectiveAs();

            if (verbose) {
                log << "[" << time << "s] " << defender.name << " hits " << attacker.name
                    << " for " << (totalPhys + totalMagic + runeDmg.trueDmg)
                    << " (atk HP: " << attacker.currentHp << "/" << attacker.effectiveHp() << ")\n";
            }
        }

        // Cooldowns
        atkCdA -= dt;
        atkCdD -= dt;
        spellbladeCdA -= dt;
        spellbladeCdD -= dt;

        time += dt;
    }

    result.duration = time;
    result.attackerWon = attacker.isAlive();
    result.attackerHpRemaining = attacker.currentHp;
    result.defenderHpRemaining = defender.currentHp;
    result.log = log.str();

    return result;
}

SimResult CombatSimulator::simulateWithAbilities(
    Champion& attacker, Champion& defender,
    std::function<double(Champion& self, Champion& target, double time)> abilityFn,
    double abilityInterval, double maxDuration) {

    SimResult result;
    attacker.fullHeal();
    defender.fullHeal();

    double time = 0;
    double dt = 0.05;
    double atkCdA = 0, atkCdD = 0;
    double abilityCd = 0;

    while (time < maxDuration) {
        if (!attacker.isAlive() || !defender.isAlive()) break;

        attacker.tickStatus(dt);
        defender.tickStatus(dt);

        // Regen
        attacker.currentHp = std::min(attacker.currentHp + attacker.effectiveHpRegen() * dt, attacker.effectiveHp());
        defender.currentHp = std::min(defender.currentHp + defender.effectiveHpRegen() * dt, defender.effectiveHp());

        // Auto-attacks (attacker)
        if (atkCdA <= 0 && attacker.canAct()) {
            double ad = attacker.effectiveAd();
            double critChance = attacker.effectiveCrit();
            double critMult = attacker.effectiveCritDmg();
            double rawAd = ad * (1.0 - critChance + critChance * critMult);

            defender.takeDamage(rawAd, DamageType::Physical, attacker);
            result.attackerDamage.physical += rawAd;

            // Lifesteal
            double ls = attacker.effectiveLifeSteal();
            if (ls > 0) attacker.heal(rawAd * ls);

            result.attackerHits++;
            atkCdA = 1.0 / attacker.effectiveAs();
        }

        // Auto-attacks (defender)
        if (atkCdD <= 0 && defender.canAct()) {
            double ad = defender.effectiveAd();
            double critChance = defender.effectiveCrit();
            double critMult = defender.effectiveCritDmg();
            double rawAd = ad * (1.0 - critChance + critChance * critMult);

            attacker.takeDamage(rawAd, DamageType::Physical, defender);
            result.defenderDamage.physical += rawAd;

            double ls = defender.effectiveLifeSteal();
            if (ls > 0) defender.heal(rawAd * ls);

            result.defenderHits++;
            atkCdD = 1.0 / defender.effectiveAs();
        }

        // Abilities
        if (abilityCd <= 0) {
            double abilityDmg = abilityFn(attacker, defender, time);
            if (abilityDmg > 0) {
                defender.takeDamage(abilityDmg, DamageType::Magic, attacker);
                result.attackerDamage.magic += abilityDmg;
            }
            abilityCd = abilityInterval;
        }

        atkCdA -= dt;
        atkCdD -= dt;
        abilityCd -= dt;
        time += dt;
    }

    result.duration = time;
    result.attackerWon = attacker.isAlive();
    result.attackerHpRemaining = attacker.currentHp;
    result.defenderHpRemaining = defender.currentHp;

    return result;
}

double CombatSimulator::dpsTest(Champion& champ, double targetArmor, double targetMr, double duration) {
    double time = 0;
    double dt = 0.05;
    double totalDmg = 0;
    double atkCd = 0;

    while (time < duration) {
        if (atkCd <= 0) {
            double ad = champ.effectiveAd();
            double critChance = champ.effectiveCrit();
            double critMult = champ.effectiveCritDmg();
            double rawAd = ad * (1.0 - critChance + critChance * critMult);

            // On-hit
            double physDmg = rawAd;
            double magicDmg = 0;

            // Apply penetration
            double armor = effectiveArmorAfterPen(targetArmor, champ.effectiveLethality(),
                                                     champ.effectiveArmorPenPct());
            double mr = effectiveMrAfterPen(targetMr, champ.effectiveMagicPenFlat(),
                                              champ.effectiveMagicPenPct());

            double dealtPhys = physDmg * (100.0 / (100.0 + armor));
            double dealtMagic = magicDmg * (100.0 / (100.0 + mr));
            totalDmg += dealtPhys + dealtMagic;

            atkCd = 1.0 / champ.effectiveAs();
        }
        atkCd -= dt;
        time += dt;
    }

    return totalDmg / duration;
}

} // namespace lol