#include "lol_sim.hpp"

namespace lol {

Item::Item(std::string name, int gold, StatBonus stats, ItemPassive passive,
           double pv1, double pv2, bool boots)
    : name(std::move(name)), goldCost(gold), stats(stats), passive(passive),
      passiveValue(pv1), passiveValue2(pv2), isBoots(boots) {}

// ---- Fabryki przedmiotów (stats zgodne z LoL 2024) ----

std::shared_ptr<Item> Item::createBotrk() {
    StatBonus s; s.flatAd = 40; s.flatAs = 0.25; s.flatLifeSteal = 0.10;
    return std::make_shared<Item>("Blade of the Ruined King", 3200, s,
        ItemPassive::BotrkPassive, 0.06, 0.0); // 6% current HP on hit
}
std::shared_ptr<Item> Item::createInfinityEdge() {
    StatBonus s; s.flatAd = 70; s.flatCrit = 0.20;
    return std::make_shared<Item>("Infinity Edge", 3600, s,
        ItemPassive::InfinityEdge, 0.0, 0.0); // crit dmg +50% → total 225%
}
std::shared_ptr<Item> Item::createRabadons() {
    StatBonus s; s.flatAp = 130; s.pctAp = 0.35;
    return std::make_shared<Item>("Rabadon's Deathcap", 3600, s,
        ItemPassive::Rabadons, 0.35, 0.0);
}
std::shared_ptr<Item> Item::createVoidStaff() {
    StatBonus s; s.flatAp = 95; s.pctMagicPen = 0.40;
    return std::make_shared<Item>("Void Staff", 2800, s,
        ItemPassive::VoidStaff, 0.40, 0.0);
}
std::shared_ptr<Item> Item::createBloodthirster() {
    StatBonus s; s.flatAd = 65; s.flatLifeSteal = 0.18;
    return std::make_shared<Item>("Bloodthirster", 3400, s,
        ItemPassive::Bloodthirster, 0.0, 0.0); // overheal shield
}
std::shared_ptr<Item> Item::createTrinityForce() {
    StatBonus s; s.flatAd = 37; s.flatAs = 0.30; s.flatHp = 300; s.flatMoveSpeed = 5;
    return std::make_shared<Item>("Trinity Force", 3333, s,
        ItemPassive::TrinityForce, 2.0, 0.0); // 200% base AD spellblade
}
std::shared_ptr<Item> Item::createLichBane() {
    StatBonus s; s.flatAp = 95; s.flatAs = 0.20; s.flatMoveSpeed = 4;
    return std::make_shared<Item>("Lich Bane", 2900, s,
        ItemPassive::LichBane, 0.75, 0.0); // 75% base AD + 50% AP spellblade
}
std::shared_ptr<Item> Item::createNashorsTooth() {
    StatBonus s; s.flatAp = 95; s.flatAs = 0.50;
    return std::make_shared<Item>("Nashor's Tooth", 2600, s,
        ItemPassive::NashorsTooth, 15, 0.20); // 15 + 20% AP magic on hit
}
std::shared_ptr<Item> Item::createLiandrysTorment() {
    StatBonus s; s.flatAp = 90; s.flatHp = 300;
    return std::make_shared<Item>("Liandry's Torment", 2800, s,
        ItemPassive::LiandrysTorment, 0.02, 0.01); // 2% + 1% per second burn
}
std::shared_ptr<Item> Item::createLastWhisper() {
    StatBonus s; s.flatAd = 25; s.pctArmorPen = 0.18;
    return std::make_shared<Item>("Last Whisper", 1450, s,
        ItemPassive::LastWhisper, 0.18, 0.0);
}
std::shared_ptr<Item> Item::createLordDominiks() {
    StatBonus s; s.flatAd = 45; s.pctArmorPen = 0.35;
    return std::make_shared<Item>("Lord Dominik's Regards", 3000, s,
        ItemPassive::LordDom, 0.35, 0.15); // 35% pen + 15% bonus dmg vs high HP
}
std::shared_ptr<Item> Item::createSteraksGage() {
    StatBonus s; s.flatAd = 50; s.flatHp = 450;
    return std::make_shared<Item>("Sterak's Gage", 2900, s,
        ItemPassive::SteraksGage, 0.0, 0.0); // lifeline shield
}
std::shared_ptr<Item> Item::createGuardianAngel() {
    StatBonus s; s.flatAd = 45; s.flatArmor = 40;
    return std::make_shared<Item>("Guardian Angel", 2800, s,
        ItemPassive::GuardianAngel, 0.0, 0.0);
}
std::shared_ptr<Item> Item::createRanduinsOmen() {
    StatBonus s; s.flatArmor = 75; s.flatHp = 250;
    return std::make_shared<Item>("Randuin's Omen", 2900, s,
        ItemPassive::RanduinsOmen, 0.0, 0.0); // reduce attacker AS
}
std::shared_ptr<Item> Item::createThornmail() {
    StatBonus s; s.flatArmor = 80; s.flatHp = 350;
    return std::make_shared<Item>("Thornmail", 2700, s,
        ItemPassive::Thornmail, 0.0, 0.0);
}
std::shared_ptr<Item> Item::createForceOfNature() {
    StatBonus s; s.flatMr = 70; s.flatHp = 350; s.flatMoveSpeed = 5;
    return std::make_shared<Item>("Force of Nature", 2900, s,
        ItemPassive::ForceOfNature, 0.0, 0.0); // 12% magic dmg reduction
}
std::shared_ptr<Item> Item::createJaksho() {
    StatBonus s; s.flatArmor = 45; s.flatMr = 45; s.flatHp = 350;
    return std::make_shared<Item>("Jak'Sho, The Protean", 3000, s,
        ItemPassive::Jaksho, 0.0, 0.0);
}
std::shared_ptr<Item> Item::createSpiritVisage() {
    StatBonus s; s.flatMr = 60; s.flatHp = 450; s.flatHpRegen = 10;
    return std::make_shared<Item>("Spirit Visage", 2900, s,
        ItemPassive::SpiritVisage, 0.25, 0.0); // 25% heal/shield amp
}
std::shared_ptr<Item> Item::createDeadMansPlate() {
    StatBonus s; s.flatArmor = 45; s.flatHp = 300; s.flatMoveSpeed = 5;
    return std::make_shared<Item>("Dead Man's Plate", 2900, s,
        ItemPassive::DeadMansPlate, 0.0, 0.0);
}
std::shared_ptr<Item> Item::createSeryldas() {
    StatBonus s; s.flatAd = 55; s.flatLethality = 15; s.pctArmorPen = 0.30;
    return std::make_shared<Item>("Serylda's Grudge", 3200, s,
        ItemPassive::Seryldas, 0.30, 0.0); // slow + 30% pen
}
std::shared_ptr<Item> Item::createBerserkersGreaves() {
    StatBonus s; s.flatAs = 0.35;
    return std::make_shared<Item>("Berserker's Greaves", 1100, s,
        ItemPassive::BerserkersGreaves, 0.0, 0.0, true);
}
std::shared_ptr<Item> Item::createSorcerersShoes() {
    StatBonus s; s.flatMagicPen = 18;
    return std::make_shared<Item>("Sorcerer's Shoes", 1100, s,
        ItemPassive::SorcerersShoes, 0.0, 0.0, true);
}
std::shared_ptr<Item> Item::createPlatedSteelcaps() {
    StatBonus s; s.flatArmor = 20;
    return std::make_shared<Item>("Plated Steelcaps", 1100, s,
        ItemPassive::PlatedSteelcaps, 0.0, 0.0, true);
}
std::shared_ptr<Item> Item::createMercurysTreads() {
    StatBonus s; s.flatMr = 25; s.flatTenacity = 0.30;
    return std::make_shared<Item>("Mercury's Treads", 1100, s,
        ItemPassive::MercurysTreads, 0.0, 0.0, true);
}
std::shared_ptr<Item> Item::createWitsEnd() {
    StatBonus s; s.flatAs = 0.50; s.flatMr = 40; s.flatMoveSpeed = 5;
    return std::make_shared<Item>("Wit's End", 2800, s,
        ItemPassive::WitSEnd, 15, 0.0); // 15-80 magic on hit + shred
}
std::shared_ptr<Item> Item::createGuinsooRageblade() {
    StatBonus s; s.flatAs = 0.50; s.flatAp = 30; s.flatAd = 30;
    return std::make_shared<Item>("Guinsoo's Rageblade", 3000, s,
        ItemPassive::GuinsooRageblade, 0.0, 0.0); // double on-hit every 3
}
std::shared_ptr<Item> Item::createStatikkShiv() {
    StatBonus s; s.flatAs = 0.50; s.flatCrit = 0.20; s.flatMoveSpeed = 5;
    return std::make_shared<Item>("Statikk Shiv", 2900, s,
        ItemPassive::StatikkShiv, 80, 0.0); // 80 magic lightning
}
std::shared_ptr<Item> Item::createRFC() {
    StatBonus s; s.flatAs = 0.35; s.flatCrit = 0.20; s.flatMoveSpeed = 5;
    return std::make_shared<Item>("Rapid Firecannon", 2600, s,
        ItemPassive::RFC, 0.0, 0.0);
}
std::shared_ptr<Item> Item::createImmortalShieldbow() {
    StatBonus s; s.flatAd = 50; s.flatCrit = 0.20; s.flatLifeSteal = 0.10;
    return std::make_shared<Item>("Immortal Shieldbow", 2900, s,
        ItemPassive::ImmortalShieldbow, 0.0, 0.0);
}
std::shared_ptr<Item> Item::createSunderedSky() {
    StatBonus s; s.flatAd = 40; s.flatHp = 300;
    return std::make_shared<Item>("Sundered Sky", 3100, s,
        ItemPassive::SunderedSky, 0.0, 0.0);
}
std::shared_ptr<Item> Item::createTitanicHydra() {
    StatBonus s; s.flatHp = 500; s.flatAd = 35;
    return std::make_shared<Item>("Titanic Hydra", 3300, s,
        ItemPassive::TitanicHydra, 1.0, 0.0); // 1% max HP physical on hit
}
std::shared_ptr<Item> Item::createDemonicEmbrace() {
    StatBonus s; s.flatAp = 75; s.flatHp = 350;
    return std::make_shared<Item>("Demonic Embrace", 2800, s,
        ItemPassive::DemonicEmbrace, 0.02, 0.0); // 2% max HP burn
}
std::shared_ptr<Item> Item::createUnendingDespair() {
    StatBonus s; s.flatArmor = 45; s.flatHp = 450; s.flatMr = 45;
    return std::make_shared<Item>("Unending Despair", 2800, s,
        ItemPassive::UnendingDespair, 0.0, 0.0);
}
std::shared_ptr<Item> Item::createHollowRadiance() {
    StatBonus s; s.flatMr = 60; s.flatHp = 400;
    return std::make_shared<Item>("Hollow Radiance", 2800, s,
        ItemPassive::HollowRadiance, 0.0, 0.0);
}
std::shared_ptr<Item> Item::createKaenicRookern() {
    StatBonus s; s.flatMr = 80; s.flatHp = 450;
    return std::make_shared<Item>("Kaenic Rookern", 2800, s,
        ItemPassive::KaenicRookern, 0.0, 0.0);
}
std::shared_ptr<Item> Item::createCryptbloom() {
    StatBonus s; s.flatAp = 95; s.pctMagicPen = 0.30;
    return std::make_shared<Item>("Cryptbloom", 2850, s,
        ItemPassive::Cryptbloom, 0.30, 0.0);
}
std::shared_ptr<Item> Item::createStormrazor() {
    StatBonus s; s.flatAd = 55; s.flatAs = 0.15; s.flatCrit = 0.20;
    return std::make_shared<Item>("Stormrazor", 2900, s,
        ItemPassive::Stormrazor, 0.0, 0.0);
}
std::shared_ptr<Item> Item::createGaleforce() {
    StatBonus s; s.flatAd = 60; s.flatAs = 0.20; s.flatCrit = 0.20;
    return std::make_shared<Item>("Galeforce", 3400, s,
        ItemPassive::Galeforce, 0.0, 0.0);
}
std::shared_ptr<Item> Item::createSheen() {
    StatBonus s; s.flatHp = 200; s.flatMp = 300;
    return std::make_shared<Item>("Sheen", 700, s,
        ItemPassive::Sheen, 1.0, 0.0); // 100% base AD spellblade
}
std::shared_ptr<Item> Item::createZeal() {
    StatBonus s; s.flatAs = 0.18; s.flatCrit = 0.15; s.flatMoveSpeed = 5;
    return std::make_shared<Item>("Zeal", 1050, s,
        ItemPassive::Zeal, 0.0, 0.0);
}
std::shared_ptr<Item> Item::createOpportunity() {
    StatBonus s; s.flatAd = 55; s.flatLethality = 20;
    return std::make_shared<Item>("Opportunity", 2700, s,
        ItemPassive::Opportunity, 0.0, 0.0);
}
std::shared_ptr<Item> Item::createHubris() {
    StatBonus s; s.flatAd = 60; s.flatLethality = 18;
    return std::make_shared<Item>("Hubris", 3000, s,
        ItemPassive::Hubris, 0.0, 0.0);
}
std::shared_ptr<Item> Item::createProfaneHydra() {
    StatBonus s; s.flatAd = 60; s.flatLethality = 15; s.flatHp = 300;
    return std::make_shared<Item>("Profane Hydra", 3000, s,
        ItemPassive::ProfaneHydra, 0.0, 0.0);
}
std::shared_ptr<Item> Item::createVoltaicCyclosword() {
    StatBonus s; s.flatAd = 60; s.flatHp = 300;
    return std::make_shared<Item>("Voltaic Cyclosword", 2900, s,
        ItemPassive::VoltaicCyclosword, 0.0, 0.18);
}
std::shared_ptr<Item> Item::createAxiomArc() {
    StatBonus s; s.flatAd = 50; s.flatLethality = 15;
    return std::make_shared<Item>("Axiom Arc", 3000, s,
        ItemPassive::AxiomArc, 0.0, 0.0);
}
std::shared_ptr<Item> Item::createMortalReminder() {
    StatBonus s; s.flatAd = 50; s.pctArmorPen = 0.35; s.flatCrit = 0.20;
    return std::make_shared<Item>("Mortal Reminder", 3000, s,
        ItemPassive::MortalReminder, 0.0, 0.0);
}
std::shared_ptr<Item> Item::createSeraphsEmbrace() {
    StatBonus s; s.flatAp = 80; s.flatMp = 600; s.pctAp = 0.0;
    return std::make_shared<Item>("Seraph's Embrace", 2900, s,
        ItemPassive::SeraphsEmbrace, 0.0, 0.0);
}
std::shared_ptr<Item> Item::createDawbringer() {
    StatBonus s; s.flatAd = 50; s.flatHp = 300; s.flatMoveSpeed = 4;
    return std::make_shared<Item>("Dawbringer", 2900, s,
        ItemPassive::Dawbringer, 0.0, 0.0);
}
std::shared_ptr<Item> Item::createTrailblazer() {
    StatBonus s; s.flatArmor = 40; s.flatHp = 400; s.flatMoveSpeed = 5;
    return std::make_shared<Item>("Trailblazer", 2800, s,
        ItemPassive::Trailblazer, 0.0, 0.0);
}
std::shared_ptr<Item> Item::createCrimsonsAegis() {
    StatBonus s; s.flatArmor = 30; s.flatMr = 30; s.flatHp = 250;
    return std::make_shared<Item>("Crimson Aegis", 2700, s,
        ItemPassive::CrimsonsAegis, 0.0, 0.0);
}
std::shared_ptr<Item> Item::createBloodletters() {
    StatBonus s; s.flatAd = 50; s.flatLifeSteal = 0.12;
    return std::make_shared<Item>("Bloodletter's Curse", 2900, s,
        ItemPassive::Bloodletters, 0.0, 0.0);
}
std::shared_ptr<Item> Item::createIonianBoots() {
    StatBonus s; s.flatMoveSpeed = 45;
    return std::make_shared<Item>("Ionian Boots of Lucidity", 1000, s,
        ItemPassive::None, 0.0, 0.0, true);
}
std::shared_ptr<Item> Item::createBootsOfSwiftness() {
    StatBonus s; s.flatMoveSpeed = 60;
    return std::make_shared<Item>("Boots of Swiftness", 1000, s,
        ItemPassive::None, 0.0, 0.0, true);
}
std::shared_ptr<Item> Item::createMobilityBoots() {
    StatBonus s; s.flatMoveSpeed = 25; // +115 OOC handled in sim
    return std::make_shared<Item>("Boots of Mobility", 900, s,
        ItemPassive::None, 0.0, 0.0, true);
}

std::unordered_map<std::string, std::shared_ptr<Item>> Item::allItems() {
    std::unordered_map<std::string, std::shared_ptr<Item>> m;
    auto add = [&](std::shared_ptr<Item> it) { m[it->name] = it; };
    add(createBotrk()); add(createInfinityEdge()); add(createRabadons());
    add(createVoidStaff()); add(createBloodthirster()); add(createTrinityForce());
    add(createLichBane()); add(createNashorsTooth()); add(createLiandrysTorment());
    add(createLastWhisper()); add(createLordDominiks()); add(createSteraksGage());
    add(createGuardianAngel()); add(createRanduinsOmen()); add(createThornmail());
    add(createForceOfNature()); add(createJaksho()); add(createSpiritVisage());
    add(createDeadMansPlate()); add(createSeryldas()); add(createBerserkersGreaves());
    add(createSorcerersShoes()); add(createPlatedSteelcaps()); add(createMercurysTreads());
    add(createWitsEnd()); add(createGuinsooRageblade()); add(createStatikkShiv());
    add(createRFC()); add(createImmortalShieldbow()); add(createSunderedSky());
    add(createTitanicHydra()); add(createDemonicEmbrace()); add(createUnendingDespair());
    add(createHollowRadiance()); add(createKaenicRookern()); add(createCryptbloom());
    add(createStormrazor()); add(createGaleforce()); add(createSheen()); add(createZeal());
    add(createOpportunity()); add(createHubris()); add(createProfaneHydra());
    add(createVoltaicCyclosword()); add(createAxiomArc()); add(createMortalReminder());
    add(createSeraphsEmbrace()); add(createDawbringer()); add(createTrailblazer());
    add(createCrimsonsAegis()); add(createBloodletters()); add(createIonianBoots());
    add(createBootsOfSwiftness()); add(createMobilityBoots());
    return m;
}

} // namespace lol