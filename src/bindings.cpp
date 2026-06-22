#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/functional.h>
#include "lol_sim.hpp"

namespace py = pybind11;
using namespace lol;

PYBIND11_MODULE(lol_sim_core, m) {
    m.doc() = "League of Legends Combat Simulator — C++ core with Python bindings";

    // ---- Enums ----
    py::enum_<DamageType>(m, "DamageType")
        .value("Physical", DamageType::Physical)
        .value("Magic", DamageType::Magic)
        .value("True", DamageType::True);

    py::enum_<StatusEffect>(m, "StatusEffect")
        .value("None", StatusEffect::None)
        .value("Stunned", StatusEffect::Stunned)
        .value("Rooted", StatusEffect::Rooted)
        .value("Slowed", StatusEffect::Slowed)
        .value("Silenced", StatusEffect::Silenced)
        .value("Blinded", StatusEffect::Blinded)
        .value("Asleep", StatusEffect::Asleep)
        .value("KnockedUp", StatusEffect::KnockedUp);

    py::enum_<RuneTree>(m, "RuneTree")
        .value("Precision", RuneTree::Precision)
        .value("Domination", RuneTree::Domination)
        .value("Sorcery", RuneTree::Sorcery)
        .value("Resolve", RuneTree::Resolve)
        .value("Inspiration", RuneTree::Inspiration);

    py::enum_<RuneSlot>(m, "RuneSlot")
        .value("Keystone", RuneSlot::Keystone)
        .value("Primary1", RuneSlot::Primary1)
        .value("Primary2", RuneSlot::Primary2)
        .value("Primary3", RuneSlot::Primary3)
        .value("Secondary1", RuneSlot::Secondary1)
        .value("Secondary2", RuneSlot::Secondary2);

    py::enum_<ItemPassive>(m, "ItemPassive")
        .value("None", ItemPassive::None)
        .value("BotrkPassive", ItemPassive::BotrkPassive)
        .value("WitSEnd", ItemPassive::WitSEnd)
        .value("SunderedSky", ItemPassive::SunderedSky)
        .value("TitanicHydra", ItemPassive::TitanicHydra)
        .value("NashorsTooth", ItemPassive::NashorsTooth)
        .value("GuinsooRageblade", ItemPassive::GuinsooRageblade)
        .value("LiandrysTorment", ItemPassive::LiandrysTorment)
        .value("DemonicEmbrace", ItemPassive::DemonicEmbrace)
        .value("EdgeOfNight", ItemPassive::EdgeOfNight)
        .value("Goredrinker", ItemPassive::Goredrinker)
        .value("SteraksGage", ItemPassive::SteraksGage)
        .value("GuardianAngel", ItemPassive::GuardianAngel)
        .value("RanduinsOmen", ItemPassive::RanduinsOmen)
        .value("Thornmail", ItemPassive::Thornmail)
        .value("ForceOfNature", ItemPassive::ForceOfNature)
        .value("Jaksho", ItemPassive::Jaksho)
        .value("HollowRadiance", ItemPassive::HollowRadiance)
        .value("UnendingDespair", ItemPassive::UnendingDespair)
        .value("KaenicRookern", ItemPassive::KaenicRookern)
        .value("CrimsonsAegis", ItemPassive::CrimsonsAegis)
        .value("Dawbringer", ItemPassive::Dawbringer)
        .value("Trailblazer", ItemPassive::Trailblazer)
        .value("DeadMansPlate", ItemPassive::DeadMansPlate)
        .value("SpiritVisage", ItemPassive::SpiritVisage)
        .value("Bloodletters", ItemPassive::Bloodletters)
        .value("ProfaneHydra", ItemPassive::ProfaneHydra)
        .value("Opportunity", ItemPassive::Opportunity)
        .value("VoltaicCyclosword", ItemPassive::VoltaicCyclosword)
        .value("Hubris", ItemPassive::Hubris)
        .value("Seryldas", ItemPassive::Seryldas)
        .value("AxiomArc", ItemPassive::AxiomArc)
        .value("InfinityEdge", ItemPassive::InfinityEdge)
        .value("LastWhisper", ItemPassive::LastWhisper)
        .value("LordDom", ItemPassive::LordDom)
        .value("MortalReminder", ItemPassive::MortalReminder)
        .value("SeraphsEmbrace", ItemPassive::SeraphsEmbrace)
        .value("Rabadons", ItemPassive::Rabadons)
        .value("VoidStaff", ItemPassive::VoidStaff)
        .value("Cryptbloom", ItemPassive::Cryptbloom)
        .value("Stormrazor", ItemPassive::Stormrazor)
        .value("RFC", ItemPassive::RFC)
        .value("StatikkShiv", ItemPassive::StatikkShiv)
        .value("Galeforce", ItemPassive::Galeforce)
        .value("ImmortalShieldbow", ItemPassive::ImmortalShieldbow)
        .value("Bloodthirster", ItemPassive::Bloodthirster)
        .value("LichBane", ItemPassive::LichBane)
        .value("TrinityForce", ItemPassive::TrinityForce)
        .value("Sheen", ItemPassive::Sheen)
        .value("RapidFirecannon", ItemPassive::RapidFirecannon)
        .value("Zeal", ItemPassive::Zeal)
        .value("BerserkersGreaves", ItemPassive::BerserkersGreaves)
        .value("SorcerersShoes", ItemPassive::SorcerersShoes)
        .value("PlatedSteelcaps", ItemPassive::PlatedSteelcaps)
        .value("MercurysTreads", ItemPassive::MercurysTreads)
        .value("IonianBoots", ItemPassive::IonianBoots)
        .value("BootsOfSwiftness", ItemPassive::BootsOfSwiftness)
        .value("MobilityBoots", ItemPassive::MobilityBoots);

    py::enum_<RuneEffect>(m, "RuneEffect")
        .value("None", RuneEffect::None)
        .value("Conqueror", RuneEffect::Conqueror)
        .value("LethalTempo", RuneEffect::LethalTempo)
        .value("FleetFootwork", RuneEffect::FleetFootwork)
        .value("PressTheAttack", RuneEffect::PressTheAttack)
        .value("PhaseRush", RuneEffect::PhaseRush)
        .value("Electrocute", RuneEffect::Electrocute)
        .value("DarkHarvest", RuneEffect::DarkHarvest)
        .value("HailOfBlades", RuneEffect::HailOfBlades)
        .value("ArcaneComet", RuneEffect::ArcaneComet)
        .value("SummonAery", RuneEffect::SummonAery)
        .value("GraspOfUndying", RuneEffect::GraspOfUndying)
        .value("Aftershock", RuneEffect::Aftershock)
        .value("FirstStrike", RuneEffect::FirstStrike)
        .value("UnsealedSpellbook", RuneEffect::UnsealedSpellbook)
        .value("Triumph", RuneEffect::Triumph)
        .value("PresenceOfMind", RuneEffect::PresenceOfMind)
        .value("LegendHaste", RuneEffect::LegendHaste)
        .value("LegendAlacrity", RuneEffect::LegendAlacrity)
        .value("LegendBloodline", RuneEffect::LegendBloodline)
        .value("CoupDeGrace", RuneEffect::CoupDeGrace)
        .value("CutDown", RuneEffect::CutDown)
        .value("LastStand", RuneEffect::LastStand)
        .value("SuddenImpact", RuneEffect::SuddenImpact)
        .value("ZombieWard", RuneEffect::ZombieWard)
        .value("GhostPoro", RuneEffect::GhostPoro)
        .value("EyeballCollection", RuneEffect::EyeballCollection)
        .value("TreasureHunter", RuneEffect::TreasureHunter)
        .value("RelentlessHunter", RuneEffect::RelentlessHunter)
        .value("IngeniousHunter", RuneEffect::IngeniousHunter)
        .value("UltimateHunter", RuneEffect::UltimateHunter)
        .value("NullifyingOrb", RuneEffect::NullifyingOrb)
        .value("ManaflowBand", RuneEffect::ManaflowBand)
        .value("Transcendence", RuneEffect::Transcendence)
        .value("Scorch", RuneEffect::Scorch)
        .value("Waterwalking", RuneEffect::Waterwalking)
        .value("AbsoluteFocus", RuneEffect::AbsoluteFocus)
        .value("GatheringStorm", RuneEffect::GatheringStorm)
        .value("Demolish", RuneEffect::Demolish)
        .value("ShieldBash", RuneEffect::ShieldBash)
        .value("Conditioning", RuneEffect::Conditioning)
        .value("Overgrowth", RuneEffect::Overgrowth)
        .value("Revitalize", RuneEffect::Revitalize)
        .value("BonePlating", RuneEffect::BonePlating)
        .value("SecondWind", RuneEffect::SecondWind)
        .value("Unflinching", RuneEffect::Unflinching)
        .value("MagicalFootwear", RuneEffect::MagicalFootwear)
        .value("TripleTonic", RuneEffect::TripleTonic)
        .value("FuturesMarket", RuneEffect::FuturesMarket)
        .value("BiscuitDelivery", RuneEffect::BiscuitDelivery)
        .value("CosmicInsight", RuneEffect::CosmicInsight)
        .value("ApproachVelocity", RuneEffect::ApproachVelocity)
        .value("TimeWarpTonic", RuneEffect::TimeWarpTonic);

    // ---- StatBonus ----
    py::class_<StatBonus>(m, "StatBonus")
        .def(py::init<>())
        .def_readwrite("flatHp", &StatBonus::flatHp)
        .def_readwrite("flatHpRegen", &StatBonus::flatHpRegen)
        .def_readwrite("flatMp", &StatBonus::flatMp)
        .def_readwrite("flatMpRegen", &StatBonus::flatMpRegen)
        .def_readwrite("flatAd", &StatBonus::flatAd)
        .def_readwrite("flatAp", &StatBonus::flatAp)
        .def_readwrite("flatArmor", &StatBonus::flatArmor)
        .def_readwrite("flatMr", &StatBonus::flatMr)
        .def_readwrite("flatAs", &StatBonus::flatAs)
        .def_readwrite("flatCrit", &StatBonus::flatCrit)
        .def_readwrite("flatMoveSpeed", &StatBonus::flatMoveSpeed)
        .def_readwrite("flatLethality", &StatBonus::flatLethality)
        .def_readwrite("flatMagicPen", &StatBonus::flatMagicPen)
        .def_readwrite("flatLifeSteal", &StatBonus::flatLifeSteal)
        .def_readwrite("flatOmnivamp", &StatBonus::flatOmnivamp)
        .def_readwrite("flatTenacity", &StatBonus::flatTenacity)
        .def_readwrite("pctHp", &StatBonus::pctHp)
        .def_readwrite("pctArmor", &StatBonus::pctArmor)
        .def_readwrite("pctMr", &StatBonus::pctMr)
        .def_readwrite("pctMoveSpeed", &StatBonus::pctMoveSpeed)
        .def_readwrite("pctAs", &StatBonus::pctAs)
        .def_readwrite("pctAp", &StatBonus::pctAp)
        .def_readwrite("pctAd", &StatBonus::pctAd)
        .def_readwrite("pctArmorPen", &StatBonus::pctArmorPen)
        .def_readwrite("pctMagicPen", &StatBonus::pctMagicPen)
        .def("__add__", &StatBonus::operator+)
        .def("__iadd__", &StatBonus::operator+=);

    // ---- DamageBreakdown ----
    py::class_<DamageBreakdown>(m, "DamageBreakdown")
        .def(py::init<>())
        .def_readwrite("physical", &DamageBreakdown::physical)
        .def_readwrite("magic", &DamageBreakdown::magic)
        .def_readwrite("trueDmg", &DamageBreakdown::trueDmg)
        .def("total", &DamageBreakdown::total);

    // ---- SimResult ----
    py::class_<SimResult>(m, "SimResult")
        .def(py::init<>())
        .def_readwrite("attackerWon", &SimResult::attackerWon)
        .def_readwrite("duration", &SimResult::duration)
        .def_readwrite("attackerHpRemaining", &SimResult::attackerHpRemaining)
        .def_readwrite("defenderHpRemaining", &SimResult::defenderHpRemaining)
        .def_readwrite("attackerDamage", &SimResult::attackerDamage)
        .def_readwrite("defenderDamage", &SimResult::defenderDamage)
        .def_readwrite("attackerHits", &SimResult::attackerHits)
        .def_readwrite("defenderHits", &SimResult::defenderHits)
        .def_readwrite("log", &SimResult::log)
        .def("__repr__", [](const SimResult& r) {
            return "<SimResult winner=" + std::string(r.attackerWon ? "attacker" : "defender") +
                   " duration=" + std::to_string(r.duration) + "s>";
        });

    // ---- Champion ----
    py::class_<Champion, std::shared_ptr<Champion>>(m, "Champion")
        .def(py::init<std::string, std::string>(), py::arg("name"), py::arg("title") = "")
        .def_readwrite("name", &Champion::name)
        .def_readwrite("title", &Champion::title)
        // Base stats
        .def_readwrite("baseHp", &Champion::baseHp)
        .def_readwrite("baseHpRegen", &Champion::baseHpRegen)
        .def_readwrite("baseMp", &Champion::baseMp)
        .def_readwrite("baseMpRegen", &Champion::baseMpRegen)
        .def_readwrite("baseAd", &Champion::baseAd)
        .def_readwrite("baseArmor", &Champion::baseArmor)
        .def_readwrite("baseMr", &Champion::baseMr)
        .def_readwrite("baseAs", &Champion::baseAs)
        .def_readwrite("baseMoveSpeed", &Champion::baseMoveSpeed)
        .def_readwrite("baseRange", &Champion::baseRange)
        .def_readwrite("baseCrit", &Champion::baseCrit)
        .def_readwrite("critDmg", &Champion::critDmg)
        // Growth
        .def_readwrite("hpPerLevel", &Champion::hpPerLevel)
        .def_readwrite("hpRegenPerLevel", &Champion::hpRegenPerLevel)
        .def_readwrite("mpPerLevel", &Champion::mpPerLevel)
        .def_readwrite("mpRegenPerLevel", &Champion::mpRegenPerLevel)
        .def_readwrite("adPerLevel", &Champion::adPerLevel)
        .def_readwrite("armorPerLevel", &Champion::armorPerLevel)
        .def_readwrite("mrPerLevel", &Champion::mrPerLevel)
        .def_readwrite("asPerLevel", &Champion::asPerLevel)
        .def_readwrite("moveSpeedPerLevel", &Champion::moveSpeedPerLevel)
        // State
        .def_readwrite("level", &Champion::level)
        .def_readwrite("currentHp", &Champion::currentHp)
        .def_readwrite("currentMp", &Champion::currentMp)
        .def_readwrite("kills", &Champion::kills)
        .def_readwrite("deaths", &Champion::deaths)
        .def_readwrite("assists", &Champion::assists)
        .def_readwrite("gold", &Champion::gold)
        // Equipment
        .def_readwrite("items", &Champion::items)
        .def_readwrite("runes", &Champion::runes)
        // Effective stats
        .def("effectiveHp", &Champion::effectiveHp)
        .def("effectiveHpRegen", &Champion::effectiveHpRegen)
        .def("effectiveMp", &Champion::effectiveMp)
        .def("effectiveMpRegen", &Champion::effectiveMpRegen)
        .def("effectiveAd", &Champion::effectiveAd)
        .def("effectiveAp", &Champion::effectiveAp)
        .def("effectiveArmor", &Champion::effectiveArmor)
        .def("effectiveMr", &Champion::effectiveMr)
        .def("effectiveAs", &Champion::effectiveAs)
        .def("effectiveMoveSpeed", &Champion::effectiveMoveSpeed)
        .def("effectiveRange", &Champion::effectiveRange)
        .def("effectiveCrit", &Champion::effectiveCrit)
        .def("effectiveCritDmg", &Champion::effectiveCritDmg)
        .def("effectiveLethality", &Champion::effectiveLethality)
        .def("effectiveMagicPenFlat", &Champion::effectiveMagicPenFlat)
        .def("effectiveArmorPenPct", &Champion::effectiveArmorPenPct)
        .def("effectiveMagicPenPct", &Champion::effectiveMagicPenPct)
        .def("effectiveLifeSteal", &Champion::effectiveLifeSteal)
        .def("effectiveOmnivamp", &Champion::effectiveOmnivamp)
        .def("effectiveTenacity", &Champion::effectiveTenacity)
        .def("totalBonus", &Champion::totalBonus)
        // Inventory
        .def("addItem", &Champion::addItem)
        .def("removeItem", &Champion::removeItem)
        .def("addRune", &Champion::addRune)
        .def("clearItems", &Champion::clearItems)
        .def("clearRunes", &Champion::clearRunes)
        // Level
        .def("setLevel", &Champion::setLevel)
        .def("fullHeal", &Champion::fullHeal)
        // Combat
        .def("attackDamage", &Champion::attackDamage)
        .def("spellDamage", &Champion::spellDamage,
             py::arg("baseDamage"), py::arg("apRatio") = 0, py::arg("adRatio") = 0,
             py::arg("type") = DamageType::Magic)
        .def("takeDamage", &Champion::takeDamage)
        .def("isAlive", &Champion::isAlive)
        .def("heal", &Champion::heal)
        .def("spendMana", &Champion::spendMana)
        .def("hasMana", &Champion::hasMana)
        // Status
        .def("applyStatus", &Champion::applyStatus)
        .def("canAct", &Champion::canAct)
        .def("tickStatus", &Champion::tickStatus)
        // Repr
        .def("__repr__", [](const Champion& c) {
            return "<Champion " + c.name + " lv" + std::to_string(c.level) +
                   " HP=" + std::to_string((int)c.currentHp) + ">";
        });

    // ---- Item ----
    py::class_<Item, std::shared_ptr<Item>>(m, "Item")
        .def(py::init<std::string, int, StatBonus, ItemPassive, double, double, bool>(),
             py::arg("name"), py::arg("gold"), py::arg("stats"),
             py::arg("passive") = ItemPassive::None,
             py::arg("pv1") = 0, py::arg("pv2") = 0, py::arg("boots") = false)
        .def_readwrite("name", &Item::name)
        .def_readwrite("id", &Item::id)
        .def_readwrite("goldCost", &Item::goldCost)
        .def_readwrite("stats", &Item::stats)
        .def_readwrite("passive", &Item::passive)
        .def_readwrite("passiveValue", &Item::passiveValue)
        .def_readwrite("passiveValue2", &Item::passiveValue2)
        .def_readwrite("isLegendary", &Item::isLegendary)
        .def_readwrite("isBoots", &Item::isBoots)
        .def_readwrite("description", &Item::description)
        .def("__repr__", [](const Item& i) {
            return "<Item " + i.name + " " + std::to_string(i.goldCost) + "g>";
        });

    // Item factories — expose as static methods
    #define EXPOSE_ITEM(name) m.def(#name, &Item::create##name, py::return_value_policy::reference);
    // Easier: use a module function map
    m.def("createBotrk", &Item::createBotrk);
    m.def("createInfinityEdge", &Item::createInfinityEdge);
    m.def("createRabadons", &Item::createRabadons);
    m.def("createVoidStaff", &Item::createVoidStaff);
    m.def("createBloodthirster", &Item::createBloodthirster);
    m.def("createTrinityForce", &Item::createTrinityForce);
    m.def("createLichBane", &Item::createLichBane);
    m.def("createNashorsTooth", &Item::createNashorsTooth);
    m.def("createLiandrysTorment", &Item::createLiandrysTorment);
    m.def("createLastWhisper", &Item::createLastWhisper);
    m.def("createLordDominiks", &Item::createLordDominiks);
    m.def("createSteraksGage", &Item::createSteraksGage);
    m.def("createGuardianAngel", &Item::createGuardianAngel);
    m.def("createRanduinsOmen", &Item::createRanduinsOmen);
    m.def("createThornmail", &Item::createThornmail);
    m.def("createForceOfNature", &Item::createForceOfNature);
    m.def("createJaksho", &Item::createJaksho);
    m.def("createSpiritVisage", &Item::createSpiritVisage);
    m.def("createDeadMansPlate", &Item::createDeadMansPlate);
    m.def("createSeryldas", &Item::createSeryldas);
    m.def("createBerserkersGreaves", &Item::createBerserkersGreaves);
    m.def("createSorcerersShoes", &Item::createSorcerersShoes);
    m.def("createPlatedSteelcaps", &Item::createPlatedSteelcaps);
    m.def("createMercurysTreads", &Item::createMercurysTreads);
    m.def("createWitsEnd", &Item::createWitsEnd);
    m.def("createGuinsooRageblade", &Item::createGuinsooRageblade);
    m.def("createStatikkShiv", &Item::createStatikkShiv);
    m.def("createRFC", &Item::createRFC);
    m.def("createImmortalShieldbow", &Item::createImmortalShieldbow);
    m.def("createSunderedSky", &Item::createSunderedSky);
    m.def("createTitanicHydra", &Item::createTitanicHydra);
    m.def("createDemonicEmbrace", &Item::createDemonicEmbrace);
    m.def("createUnendingDespair", &Item::createUnendingDespair);
    m.def("createHollowRadiance", &Item::createHollowRadiance);
    m.def("createKaenicRookern", &Item::createKaenicRookern);
    m.def("createCryptbloom", &Item::createCryptbloom);
    m.def("createStormrazor", &Item::createStormrazor);
    m.def("createGaleforce", &Item::createGaleforce);
    m.def("createSheen", &Item::createSheen);
    m.def("createZeal", &Item::createZeal);
    m.def("createOpportunity", &Item::createOpportunity);
    m.def("createHubris", &Item::createHubris);
    m.def("createProfaneHydra", &Item::createProfaneHydra);
    m.def("createVoltaicCyclosword", &Item::createVoltaicCyclosword);
    m.def("createAxiomArc", &Item::createAxiomArc);
    m.def("createMortalReminder", &Item::createMortalReminder);
    m.def("createSeraphsEmbrace", &Item::createSeraphsEmbrace);
    m.def("createDawbringer", &Item::createDawbringer);
    m.def("createTrailblazer", &Item::createTrailblazer);
    m.def("createCrimsonsAegis", &Item::createCrimsonsAegis);
    m.def("createBloodletters", &Item::createBloodletters);
    m.def("createIonianBoots", &Item::createIonianBoots);
    m.def("createBootsOfSwiftness", &Item::createBootsOfSwiftness);
    m.def("createMobilityBoots", &Item::createMobilityBoots);
    m.def("allItems", &Item::allItems);

    // ---- Rune ----
    py::class_<Rune, std::shared_ptr<Rune>>(m, "Rune")
        .def(py::init<std::string, RuneTree, RuneSlot, RuneEffect, double, double>(),
             py::arg("name"), py::arg("tree"), py::arg("slot"),
             py::arg("effect"), py::arg("value") = 0, py::arg("value2") = 0)
        .def_readwrite("name", &Rune::name)
        .def_readwrite("tree", &Rune::tree)
        .def_readwrite("slot", &Rune::slot)
        .def_readwrite("effect", &Rune::effect)
        .def_readwrite("value", &Rune::value)
        .def_readwrite("value2", &Rune::value2)
        .def_readwrite("description", &Rune::description)
        .def("__repr__", [](const Rune& r) {
            return "<Rune " + r.name + ">";
        });

    // Rune factories
    m.def("createConqueror", &Rune::createConqueror);
    m.def("createLethalTempo", &Rune::createLethalTempo);
    m.def("createFleetFootwork", &Rune::createFleetFootwork);
    m.def("createPressTheAttack", &Rune::createPressTheAttack);
    m.def("createElectrocute", &Rune::createElectrocute);
    m.def("createDarkHarvest", &Rune::createDarkHarvest);
    m.def("createHailOfBlades", &Rune::createHailOfBlades);
    m.def("createArcaneComet", &Rune::createArcaneComet);
    m.def("createSummonAery", &Rune::createSummonAery);
    m.def("createPhaseRush", &Rune::createPhaseRush);
    m.def("createGraspOfUndying", &Rune::createGraspOfUndying);
    m.def("createAftershock", &Rune::createAftershock);
    m.def("createFirstStrike", &Rune::createFirstStrike);
    m.def("createTriumph", &Rune::createTriumph);
    m.def("createPresenceOfMind", &Rune::createPresenceOfMind);
    m.def("createLegendAlacrity", &Rune::createLegendAlacrity);
    m.def("createLegendBloodline", &Rune::createLegendBloodline);
    m.def("createLegendHaste", &Rune::createLegendHaste);
    m.def("createCoupDeGrace", &Rune::createCoupDeGrace);
    m.def("createCutDown", &Rune::createCutDown);
    m.def("createLastStand", &Rune::createLastStand);
    m.def("createSuddenImpact", &Rune::createSuddenImpact);
    m.def("createEyeballCollection", &Rune::createEyeballCollection);
    m.def("createTreasureHunter", &Rune::createTreasureHunter);
    m.def("createRelentlessHunter", &Rune::createRelentlessHunter);
    m.def("createIngeniousHunter", &Rune::createIngeniousHunter);
    m.def("createUltimateHunter", &Rune::createUltimateHunter);
    m.def("createNullifyingOrb", &Rune::createNullifyingOrb);
    m.def("createManaflowBand", &Rune::createManaflowBand);
    m.def("createTranscendence", &Rune::createTranscendence);
    m.def("createScorch", &Rune::createScorch);
    m.def("createWaterwalking", &Rune::createWaterwalking);
    m.def("createAbsoluteFocus", &Rune::createAbsoluteFocus);
    m.def("createGatheringStorm", &Rune::createGatheringStorm);
    m.def("createDemolish", &Rune::createDemolish);
    m.def("createShieldBash", &Rune::createShieldBash);
    m.def("createConditioning", &Rune::createConditioning);
    m.def("createOvergrowth", &Rune::createOvergrowth);
    m.def("createRevitalize", &Rune::createRevitalize);
    m.def("createBonePlating", &Rune::createBonePlating);
    m.def("createSecondWind", &Rune::createSecondWind);
    m.def("createUnflinching", &Rune::createUnflinching);
    m.def("createMagicalFootwear", &Rune::createMagicalFootwear);
    m.def("createBiscuitDelivery", &Rune::createBiscuitDelivery);
    m.def("createCosmicInsight", &Rune::createCosmicInsight);
    m.def("createApproachVelocity", &Rune::createApproachVelocity);
    m.def("createTimeWarpTonic", &Rune::createTimeWarpTonic);
    m.def("allRunes", &Rune::allRunes);

    // ---- CombatSimulator ----
    py::class_<CombatSimulator>(m, "CombatSimulator")
        .def(py::init<>())
        .def_readwrite("verbose", &CombatSimulator::verbose)
        .def("simulate", &CombatSimulator::simulate,
             py::arg("attacker"), py::arg("defender"), py::arg("maxDuration") = 30.0)
        .def("simulateWithAbilities", &CombatSimulator::simulateWithAbilities,
             py::arg("attacker"), py::arg("defender"), py::arg("abilityFn"),
             py::arg("abilityInterval"), py::arg("maxDuration") = 30.0)
        .def("dpsTest", &CombatSimulator::dpsTest,
             py::arg("champ"), py::arg("targetArmor"), py::arg("targetMr"),
             py::arg("duration") = 10.0)
        .def_static("effectiveArmorAfterPen", &CombatSimulator::effectiveArmorAfterPen)
        .def_static("effectiveMrAfterPen", &CombatSimulator::effectiveMrAfterPen);
}