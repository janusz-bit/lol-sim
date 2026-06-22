#include "lol_sim.hpp"

namespace lol {

Rune::Rune(std::string name, RuneTree tree, RuneSlot slot, RuneEffect effect,
           double val, double val2)
    : name(std::move(name)), tree(tree), slot(slot), effect(effect),
      value(val), value2(val2) {}

// ---- Keystones ----
std::shared_ptr<Rune> Rune::createConqueror() {
    return std::make_shared<Rune>("Conqueror", RuneTree::Precision, RuneSlot::Keystone,
        RuneEffect::Conqueror, 2.0, 6.0); // 2-6 AD/AP per stack, max 12
}
std::shared_ptr<Rune> Rune::createLethalTempo() {
    return std::make_shared<Rune>("Lethal Tempo", RuneTree::Precision, RuneSlot::Keystone,
        RuneEffect::LethalTempo, 0.30, 1.5); // 30% bonus AS, overcap by 1.5%/stack
}
std::shared_ptr<Rune> Rune::createFleetFootwork() {
    return std::make_shared<Rune>("Fleet Footwork", RuneTree::Precision, RuneSlot::Keystone,
        RuneEffect::FleetFootwork, 3.0, 0.30); // heal ~3-60 + 30% MS
}
std::shared_ptr<Rune> Rune::createPressTheAttack() {
    return std::make_shared<Rune>("Press the Attack", RuneTree::Precision, RuneSlot::Keystone,
        RuneEffect::PressTheAttack, 0.03, 0.08); // 3 hits → 8% bonus dmg taken
}
std::shared_ptr<Rune> Rune::createElectrocute() {
    return std::make_shared<Rune>("Electrocute", RuneTree::Domination, RuneSlot::Keystone,
        RuneEffect::Electrocute, 50, 0.40); // 50-229 + 40% bonus AD + 25% AP
}
std::shared_ptr<Rune> Rune::createDarkHarvest() {
    return std::make_shared<Rune>("Dark Harvest", RuneTree::Domination, RuneSlot::Keystone,
        RuneEffect::DarkHarvest, 20, 0.80); // 20 + 5/stack + 80% bonus AD + 15% AP
}
std::shared_ptr<Rune> Rune::createHailOfBlades() {
    return std::make_shared<Rune>("Hail of Blades", RuneTree::Domination, RuneSlot::Keystone,
        RuneEffect::HailOfBlades, 1.10, 3.0); // 110% AS for 3 attacks
}
std::shared_ptr<Rune> Rune::createArcaneComet() {
    return std::make_shared<Rune>("Arcane Comet", RuneTree::Sorcery, RuneSlot::Keystone,
        RuneEffect::ArcaneComet, 30, 0.35); // 30-100 + 35% AP
}
std::shared_ptr<Rune> Rune::createSummonAery() {
    return std::make_shared<Rune>("Summon Aery", RuneTree::Sorcery, RuneSlot::Keystone,
        RuneEffect::SummonAery, 20, 0.20); // dmg 20-60 + 20% AP or shield
}
std::shared_ptr<Rune> Rune::createPhaseRush() {
    return std::make_shared<Rune>("Phase Rush", RuneTree::Sorcery, RuneSlot::Keystone,
        RuneEffect::PhaseRush, 0.0, 0.40); // 40% MS + slow immune
}
std::shared_ptr<Rune> Rune::createGraspOfUndying() {
    return std::make_shared<Rune>("Grasp of the Undying", RuneTree::Resolve, RuneSlot::Keystone,
        RuneEffect::GraspOfUndying, 0.025, 0.045); // 2.5% max HP dmg + 4.5% heal
}
std::shared_ptr<Rune> Rune::createAftershock() {
    return std::make_shared<Rune>("Aftershock", RuneTree::Resolve, RuneSlot::Keystone,
        RuneEffect::Aftershock, 35, 0.10); // 35-80 + 10% max HP
}
std::shared_ptr<Rune> Rune::createFirstStrike() {
    return std::make_shared<Rune>("First Strike", RuneTree::Inspiration, RuneSlot::Keystone,
        RuneEffect::FirstStrike, 0.09, 0.0); // 9% bonus dmg for 3s
}

// ---- Precision minor ----
std::shared_ptr<Rune> Rune::createTriumph() {
    return std::make_shared<Rune>("Triumph", RuneTree::Precision, RuneSlot::Primary1,
        RuneEffect::Triumph, 12, 20); // 12% missing HP heal + 20 gold
}
std::shared_ptr<Rune> Rune::createPresenceOfMind() {
    return std::make_shared<Rune>("Presence of Mind", RuneTree::Precision, RuneSlot::Primary1,
        RuneEffect::PresenceOfMind, 20, 0.0); // 20% max mana on kill
}
std::shared_ptr<Rune> Rune::createLegendAlacrity() {
    return std::make_shared<Rune>("Legend: Alacrity", RuneTree::Precision, RuneSlot::Primary2,
        RuneEffect::LegendAlacrity, 0.06, 5.0); // 6% AS per stack, max 5
}
std::shared_ptr<Rune> Rune::createLegendBloodline() {
    return std::make_shared<Rune>("Legend: Bloodline", RuneTree::Precision, RuneSlot::Primary2,
        RuneEffect::LegendBloodline, 0.02, 5.0); // 2% lifesteal per stack
}
std::shared_ptr<Rune> Rune::createLegendHaste() {
    return std::make_shared<Rune>("Legend: Haste", RuneTree::Precision, RuneSlot::Primary2,
        RuneEffect::LegendHaste, 5.0, 5.0); // 5 haste per stack
}
std::shared_ptr<Rune> Rune::createCoupDeGrace() {
    return std::make_shared<Rune>("Coup de Grace", RuneTree::Precision, RuneSlot::Primary3,
        RuneEffect::CoupDeGrace, 0.08, 0.0); // 8% bonus dmg to <40% HP
}
std::shared_ptr<Rune> Rune::createCutDown() {
    return std::make_shared<Rune>("Cut Down", RuneTree::Precision, RuneSlot::Primary3,
        RuneEffect::CutDown, 0.05, 0.12); // 5-12% bonus dmg vs high max HP
}
std::shared_ptr<Rune> Rune::createLastStand() {
    return std::make_shared<Rune>("Last Stand", RuneTree::Precision, RuneSlot::Primary3,
        RuneEffect::LastStand, 0.05, 0.11); // 5-11% bonus dmg when <60% HP
}

// ---- Domination minor ----
std::shared_ptr<Rune> Rune::createSuddenImpact() {
    return std::make_shared<Rune>("Sudden Impact", RuneTree::Domination, RuneSlot::Primary1,
        RuneEffect::SuddenImpact, 7, 0.0); // 7 lethality / 6 magic pen
}
std::shared_ptr<Rune> Rune::createEyeballCollection() {
    return std::make_shared<Rune>("Eyeball Collection", RuneTree::Domination, RuneSlot::Primary2,
        RuneEffect::EyeballCollection, 1.2, 5.0); // 1.2 AD / 2 AP per stack
}
std::shared_ptr<Rune> Rune::createTreasureHunter() {
    return std::make_shared<Rune>("Treasure Hunter", RuneTree::Domination, RuneSlot::Primary2,
        RuneEffect::TreasureHunter, 50, 0.0); // 50 gold per unique takedown
}
std::shared_ptr<Rune> Rune::createRelentlessHunter() {
    return std::make_shared<Rune>("Relentless Hunter", RuneTree::Domination, RuneSlot::Primary2,
        RuneEffect::RelentlessHunter, 5.0, 5.0); // 5 MS per stack
}
std::shared_ptr<Rune> Rune::createIngeniousHunter() {
    return std::make_shared<Rune>("Ingenious Hunter", RuneTree::Domination, RuneSlot::Primary2,
        RuneEffect::IngeniousHunter, 10.0, 5.0); // 10 item haste per stack
}
std::shared_ptr<Rune> Rune::createUltimateHunter() {
    return std::make_shared<Rune>("Ultimate Hunter", RuneTree::Domination, RuneSlot::Primary3,
        RuneEffect::UltimateHunter, 6.0, 5.0); // 6 ult haste per stack
}

// ---- Sorcery minor ----
std::shared_ptr<Rune> Rune::createNullifyingOrb() {
    return std::make_shared<Rune>("Nullifying Orb", RuneTree::Sorcery, RuneSlot::Primary1,
        RuneEffect::NullifyingOrb, 100, 0.0); // magic shield 100-400
}
std::shared_ptr<Rune> Rune::createManaflowBand() {
    return std::make_shared<Rune>("Manaflow Band", RuneTree::Sorcery, RuneSlot::Primary1,
        RuneEffect::ManaflowBand, 25, 5.0); // 25 mana per stack, +5% regen
}
std::shared_ptr<Rune> Rune::createTranscendence() {
    return std::make_shared<Rune>("Transcendence", RuneTree::Sorcery, RuneSlot::Primary2,
        RuneEffect::Transcendence, 5.0, 0.0); // 5 haste at lvl 5/8/11
}
std::shared_ptr<Rune> Rune::createScorch() {
    return std::make_shared<Rune>("Scorch", RuneTree::Sorcery, RuneSlot::Primary3,
        RuneEffect::Scorch, 20, 0.10); // 20-40 burn on first spell
}
std::shared_ptr<Rune> Rune::createWaterwalking() {
    return std::make_shared<Rune>("Waterwalking", RuneTree::Sorcery, RuneSlot::Primary3,
        RuneEffect::Waterwalking, 10, 0.0); // +10 MS + adaptive in river
}
std::shared_ptr<Rune> Rune::createAbsoluteFocus() {
    return std::make_shared<Rune>("Absolute Focus", RuneTree::Sorcery, RuneSlot::Primary3,
        RuneEffect::AbsoluteFocus, 0.0, 0.0); // +1.5 AD / 2.4% AP above 70% HP
}
std::shared_ptr<Rune> Rune::createGatheringStorm() {
    return std::make_shared<Rune>("Gathering Storm", RuneTree::Sorcery, RuneSlot::Primary3,
        RuneEffect::GatheringStorm, 2.0, 0.0); // scaling AD/AP over time
}

// ---- Resolve minor ----
std::shared_ptr<Rune> Rune::createDemolish() {
    return std::make_shared<Rune>("Demolish", RuneTree::Resolve, RuneSlot::Primary1,
        RuneEffect::Demolish, 125, 0.30); // 125 + 30% max HP structure dmg
}
std::shared_ptr<Rune> Rune::createShieldBash() {
    return std::make_shared<Rune>("Shield Bash", RuneTree::Resolve, RuneSlot::Primary1,
        RuneEffect::ShieldBash, 1.75, 0.0); // shield → adaptive dmg
}
std::shared_ptr<Rune> Rune::createConditioning() {
    return std::make_shared<Rune>("Conditioning", RuneTree::Resolve, RuneSlot::Primary2,
        RuneEffect::Conditioning, 9, 0.0); // +9 armor + mr after 12 min
}
std::shared_ptr<Rune> Rune::createOvergrowth() {
    return std::make_shared<Rune>("Overgrowth", RuneTree::Resolve, RuneSlot::Primary2,
        RuneEffect::Overgrowth, 0.2, 3.5); // 0.2% max HP per minion, +3.5% at 8 stacks
}
std::shared_ptr<Rune> Rune::createRevitalize() {
    return std::make_shared<Rune>("Revitalize", RuneTree::Resolve, RuneSlot::Primary3,
        RuneEffect::Revitalize, 0.05, 0.10); // 5-10% heal/shield amp
}
std::shared_ptr<Rune> Rune::createBonePlating() {
    return std::make_shared<Rune>("Bone Plating", RuneTree::Resolve, RuneSlot::Primary3,
        RuneEffect::BonePlating, 30, 0.0); // 30-60 flat dmg reduction
}
std::shared_ptr<Rune> Rune::createSecondWind() {
    return std::make_shared<Rune>("Second Wind", RuneTree::Resolve, RuneSlot::Primary3,
        RuneEffect::SecondWind, 0.06, 0.0); // 6% missing HP regen after dmg
}
std::shared_ptr<Rune> Rune::createUnflinching() {
    return std::make_shared<Rune>("Unflinching", RuneTree::Resolve, RuneSlot::Primary3,
        RuneEffect::Unflinching, 10, 0.0); // +10-45 tenacity
}

// ---- Inspiration minor ----
std::shared_ptr<Rune> Rune::createMagicalFootwear() {
    return std::make_shared<Rune>("Magical Footwear", RuneTree::Inspiration, RuneSlot::Primary1,
        RuneEffect::MagicalFootwear, 10, 0.0); // free boots at 10 min
}
std::shared_ptr<Rune> Rune::createBiscuitDelivery() {
    return std::make_shared<Rune>("Biscuit Delivery", RuneTree::Inspiration, RuneSlot::Primary1,
        RuneEffect::BiscuitDelivery, 0.0, 0.0);
}
std::shared_ptr<Rune> Rune::createCosmicInsight() {
    return std::make_shared<Rune>("Cosmic Insight", RuneTree::Inspiration, RuneSlot::Primary2,
        RuneEffect::CosmicInsight, 18, 0.0); // +18 summoner spell haste
}
std::shared_ptr<Rune> Rune::createApproachVelocity() {
    return std::make_shared<Rune>("Approach Velocity", RuneTree::Inspiration, RuneSlot::Primary2,
        RuneEffect::ApproachVelocity, 0.0, 0.0); // +15% MS toward CC'd enemies
}
std::shared_ptr<Rune> Rune::createTimeWarpTonic() {
    return std::make_shared<Rune>("Time Warp Tonic", RuneTree::Inspiration, RuneSlot::Primary3,
        RuneEffect::TimeWarpTonic, 0.0, 0.0);
}

std::unordered_map<std::string, std::shared_ptr<Rune>> Rune::allRunes() {
    std::unordered_map<std::string, std::shared_ptr<Rune>> m;
    auto add = [&](std::shared_ptr<Rune> r) { m[r->name] = r; };
    add(createConqueror()); add(createLethalTempo()); add(createFleetFootwork());
    add(createPressTheAttack()); add(createElectrocute()); add(createDarkHarvest());
    add(createHailOfBlades()); add(createArcaneComet()); add(createSummonAery());
    add(createPhaseRush()); add(createGraspOfUndying()); add(createAftershock());
    add(createFirstStrike()); add(createTriumph()); add(createPresenceOfMind());
    add(createLegendAlacrity()); add(createLegendBloodline()); add(createLegendHaste());
    add(createCoupDeGrace()); add(createCutDown()); add(createLastStand());
    add(createSuddenImpact()); add(createEyeballCollection()); add(createTreasureHunter());
    add(createRelentlessHunter()); add(createIngeniousHunter()); add(createUltimateHunter());
    add(createNullifyingOrb()); add(createManaflowBand()); add(createTranscendence());
    add(createScorch()); add(createWaterwalking()); add(createAbsoluteFocus());
    add(createGatheringStorm()); add(createDemolish()); add(createShieldBash());
    add(createConditioning()); add(createOvergrowth()); add(createRevitalize());
    add(createBonePlating()); add(createSecondWind()); add(createUnflinching());
    add(createMagicalFootwear()); add(createBiscuitDelivery()); add(createCosmicInsight());
    add(createApproachVelocity()); add(createTimeWarpTonic());
    return m;
}

} // namespace lol