#include "lol_sim.hpp"
#include <algorithm>
#include <cmath>

namespace lol {

// ---- StatBonus ----
StatBonus StatBonus::operator+(const StatBonus& o) const {
    StatBonus r = *this;
    r += o;
    return r;
}
StatBonus& StatBonus::operator+=(const StatBonus& o) {
    flatHp += o.flatHp;       flatHpRegen += o.flatHpRegen;
    flatMp += o.flatMp;       flatMpRegen += o.flatMpRegen;
    flatAd += o.flatAd;       flatAp += o.flatAp;
    flatArmor += o.flatArmor; flatMr += o.flatMr;
    flatAs += o.flatAs;       flatCrit += o.flatCrit;
    flatMoveSpeed += o.flatMoveSpeed;
    flatLethality += o.flatLethality;
    flatMagicPen += o.flatMagicPen;
    flatLifeSteal += o.flatLifeSteal;
    flatOmnivamp += o.flatOmnivamp;
    flatTenacity += o.flatTenacity;
    pctHp += o.pctHp;         pctArmor += o.pctArmor; pctMr += o.pctMr;
    pctMoveSpeed += o.pctMoveSpeed; pctAs += o.pctAs;
    pctAp += o.pctAp;         pctAd += o.pctAd;
    pctArmorPen += o.pctArmorPen;
    pctMagicPen += o.pctMagicPen;
    return *this;
}

// ---- Damage ----
double Damage::compute(double raw, DamageType type, double armor, double mr,
                        double armorPenFlat, double armorPenPct,
                        double magicPenFlat, double magicPenPct,
                        double lethality) {
    if (type == DamageType::True) return raw;
    double resist = 0, penFlat = 0, penPct = 0;
    if (type == DamageType::Physical) {
        // Lethality scales with attacker level: flatPen = lethality * (0.6 + 0.4*level/18)
        // For simplicity use lethality directly as flat pen (caller can pre-scale)
        resist = armor;
        penFlat = armorPenFlat + lethality;
        penPct = armorPenPct;
    } else {
        resist = mr;
        penFlat = magicPenFlat;
        penPct = magicPenPct;
    }
    // Apply % pen first, then flat pen
    resist *= (1.0 - penPct);
    resist -= penFlat;
    resist = std::max(resist, 0.0); // can't go negative in simple model
    // Damage multiplier: 100 / (100 + resist)
    double mult = 100.0 / (100.0 + resist);
    return raw * mult;
}

// ---- Champion ----
Champion::Champion(std::string name, std::string title)
    : name(std::move(name)), title(std::move(title)),
      baseHp(600), baseHpRegen(5), baseMp(300), baseMpRegen(8),
      baseAd(60), baseArmor(30), baseMr(32), baseAs(0.65),
      baseMoveSpeed(340), baseRange(550),
      hpPerLevel(90), hpRegenPerLevel(0.5),
      mpPerLevel(40), mpRegenPerLevel(0.5),
      adPerLevel(3.5), armorPerLevel(4), mrPerLevel(1.25),
      asPerLevel(2.5), moveSpeedPerLevel(0),
      level(1), currentHp(600), currentMp(300) {}

StatBonus Champion::totalBonus() const {
    StatBonus b;
    for (auto& it : items) b += it->stats;
    for (auto& r : runes) {
        // Runy mogą dawać stat bonus — tu uproszczenie
        // (pełne efekty run są modelowane w simulatorze)
        }
    return b;
}

double Champion::effectiveHp() const {
    auto b = totalBonus();
    double base = baseHp + hpPerLevel * (level - 1);
    return base + b.flatHp + base * b.pctHp;
}
double Champion::effectiveHpRegen() const {
    auto b = totalBonus();
    double base = baseHpRegen + hpRegenPerLevel * (level - 1);
    return base + b.flatHpRegen;
}
double Champion::effectiveMp() const {
    auto b = totalBonus();
    double base = baseMp + mpPerLevel * (level - 1);
    return base + b.flatMp;
}
double Champion::effectiveMpRegen() const {
    auto b = totalBonus();
    double base = baseMpRegen + mpRegenPerLevel * (level - 1);
    return base + b.flatMpRegen;
}
double Champion::effectiveAd() const {
    auto b = totalBonus();
    double base = baseAd + adPerLevel * (level - 1);
    return (base + b.flatAd) * (1.0 + b.pctAd);
}
double Champion::effectiveAp() const {
    auto b = totalBonus();
    return b.flatAp * (1.0 + b.pctAp);
}
double Champion::effectiveArmor() const {
    auto b = totalBonus();
    double base = baseArmor + armorPerLevel * (level - 1);
    return (base + b.flatArmor) * (1.0 + b.pctArmor);
}
double Champion::effectiveMr() const {
    auto b = totalBonus();
    double base = baseMr + mrPerLevel * (level - 1);
    return (base + b.flatMr) * (1.0 + b.pctMr);
}
double Champion::effectiveAs() const {
    auto b = totalBonus();
    double growthAs = baseAs * (asPerLevel / 100.0) * (level - 1);
    double bonusAs = b.flatAs + growthAs;
    double totalAs = baseAs * (1.0 + bonusAs / baseAs) * (1.0 + b.pctAs);
    // Cap at 2.5 attacks/sec
    return std::min(totalAs, 2.5);
}
double Champion::effectiveMoveSpeed() const {
    auto b = totalBonus();
    double ms = baseMoveSpeed + b.flatMoveSpeed;
    ms *= (1.0 + b.pctMoveSpeed);
    // Soft caps
    if (ms > 415) ms = 415 + (ms - 415) * 0.8;
    if (ms > 490) ms = 490 + (ms - 490) * 0.5;
    return std::min(ms, 1200.0);
}
double Champion::effectiveRange() const { return baseRange; }
double Champion::effectiveCrit() const {
    auto b = totalBonus();
    return std::min(baseCrit + b.flatCrit, 1.0);
}
double Champion::effectiveCritDmg() const { return critDmg; }
double Champion::effectiveLethality() const {
    auto b = totalBonus();
    return b.flatLethality;
}
double Champion::effectiveMagicPenFlat() const {
    auto b = totalBonus();
    return b.flatMagicPen;
}
double Champion::effectiveArmorPenPct() const {
    auto b = totalBonus();
    return b.pctArmorPen;
}
double Champion::effectiveMagicPenPct() const {
    auto b = totalBonus();
    return b.pctMagicPen;
}
double Champion::effectiveLifeSteal() const {
    auto b = totalBonus();
    return b.flatLifeSteal;
}
double Champion::effectiveOmnivamp() const {
    auto b = totalBonus();
    return b.flatOmnivamp;
}
double Champion::effectiveTenacity() const {
    auto b = totalBonus();
    return b.flatTenacity;
}

void Champion::addItem(std::shared_ptr<Item> item) {
    if (items.size() < 6) items.push_back(std::move(item));
}
void Champion::removeItem(int index) {
    if (index >= 0 && index < (int)items.size()) items.erase(items.begin() + index);
}
void Champion::addRune(std::shared_ptr<Rune> rune) {
    runes.push_back(std::move(rune));
}
void Champion::clearItems() { items.clear(); }
void Champion::clearRunes() { runes.clear(); }

void Champion::setLevel(int lvl) {
    level = std::clamp(lvl, 1, 18);
    currentHp = effectiveHp();
    currentMp = effectiveMp();
}
void Champion::fullHeal() {
    currentHp = effectiveHp();
    currentMp = effectiveMp();
}

double Champion::attackDamage() const {
    double dmg = effectiveAd();
    if (auto b = totalBonus(); b.flatCrit > 0) {
        // Expected damage with crit
        double critChance = effectiveCrit();
        double critMult = effectiveCritDmg();
        dmg = dmg * (1.0 - critChance + critChance * critMult);
    }
    return dmg;
}

double Champion::spellDamage(double baseDamage, double apRatio, double adRatio,
                               DamageType type) const {
    double dmg = baseDamage + apRatio * effectiveAp() + adRatio * effectiveAd();
    return dmg;
}

void Champion::takeDamage(double raw, DamageType type, const Champion& source) {
    double armor = effectiveArmor();
    double mr = effectiveMr();
    double dealt = Damage::compute(raw, type, armor, mr,
                                     source.effectiveArmorPenPct(), 0,
                                     source.effectiveMagicPenFlat(), source.effectiveMagicPenPct(),
                                     source.effectiveLethality());
    currentHp -= dealt;
    if (currentHp < 0) currentHp = 0;
}

void Champion::heal(double amount) {
    currentHp = std::min(currentHp + amount, effectiveHp());
}
void Champion::spendMana(double amount) {
    currentMp = std::max(0.0, currentMp - amount);
}
bool Champion::hasMana(double amount) const { return currentMp >= amount; }

void Champion::applyStatus(StatusEffect eff, double duration) {
    if (eff > status) {
        status = eff;
        statusDuration = duration;
    }
}
bool Champion::canAct() const {
    return status == StatusEffect::None || status == StatusEffect::Slowed;
}
void Champion::tickStatus(double dt) {
    if (statusDuration > 0) {
        statusDuration -= dt;
        if (statusDuration <= 0) {
            status = StatusEffect::None;
            statusDuration = 0;
        }
    }
}

} // namespace lol