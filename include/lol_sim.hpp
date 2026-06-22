#pragma once

#include <string>
#include <vector>
#include <unordered_map>
#include <memory>
#include <optional>
#include <functional>
#include <variant>

namespace lol {

// ---- Typy obrażeń ----
enum class DamageType { Physical, Magic, True };

// ---- Efekty statusu ----
enum class StatusEffect { None, Stunned, Rooted, Slowed, Silenced, Blinded, Asleep, KnockedUp };

// ---- Struktura obrażeń ----
struct Damage {
    DamageType type;
    double amount;

    // Oblicza obrażenia po penetracji i redukcji
    static double compute(double raw, DamageType type, double armor, double mr,
                          double armorPenFlat, double armorPenPct,
                          double magicPenFlat, double magicPenPct,
                          double lethality);
};

// ---- Typy run (drzewa) ----
enum class RuneTree { Precision, Domination, Sorcery, Resolve, Inspiration };

// ---- Slot runy ----
enum class RuneSlot { Keystone, Primary1, Primary2, Primary3, Secondary1, Secondary2 };

// ---- Struktura: bonus statystyk z przedmiotu/runy ----
struct StatBonus {
    // Flat bonuses
    double flatHp = 0, flatHpRegen = 0;
    double flatMp = 0, flatMpRegen = 0;
    double flatAd = 0, flatAp = 0;
    double flatArmor = 0, flatMr = 0;
    double flatAs = 0;        // bonus attack speed (additive)
    double flatCrit = 0;      // crit chance %
    double flatMoveSpeed = 0;
    double flatLethality = 0;
    double flatMagicPen = 0;
    double flatLifeSteal = 0; // %
    double flatOmnivamp = 0;  // %
    double flatTenacity = 0; // %

    // Percent bonuses
    double pctHp = 0, pctArmor = 0, pctMr = 0;
    double pctMoveSpeed = 0;
    double pctAs = 0;         // bonus AS multiplier
    double pctAp = 0, pctAd = 0;

    // Penetration percent
    double pctArmorPen = 0;
    double pctMagicPen = 0;

    StatBonus operator+(const StatBonus& o) const;
    StatBonus& operator+=(const StatBonus& o);
};

// ---- Forward declarations ----
class Item;
class Rune;
class CombatSimulator;

// ---- Champion ----
class Champion {
public:
    std::string name;
    std::string title;

    // Base stats (level 1)
    double baseHp, baseHpRegen;
    double baseMp, baseMpRegen;
    double baseAd;
    double baseArmor;
    double baseMr;
    double baseAs;          // attacks per second
    double baseMoveSpeed;
    double baseRange;
    double baseCrit = 0;    // crit chance base (usually 0)
    double critDmg = 1.75;  // crit damage multiplier (175% default)

    // Per-level growth
    double hpPerLevel, hpRegenPerLevel;
    double mpPerLevel, mpRegenPerLevel;
    double adPerLevel;
    double armorPerLevel, mrPerLevel;
    double asPerLevel;      // % AS growth per level
    double moveSpeedPerLevel = 0;

    // State
    int level = 1;
    double currentHp, currentMp;

    // Equipment
    std::vector<std::shared_ptr<Item>> items;
    std::vector<std::shared_ptr<Rune>> runes;

    // Status
    StatusEffect status = StatusEffect::None;
    double statusDuration = 0; // seconds remaining
    int kills = 0, deaths = 0, assists = 0;
    double gold = 0;

    Champion(std::string name, std::string title);

    // Statystyki efektywne (base + growth*level + bonusy z przedmiotów i run)
    double effectiveHp() const;
    double effectiveHpRegen() const;
    double effectiveMp() const;
    double effectiveMpRegen() const;
    double effectiveAd() const;
    double effectiveAp() const;
    double effectiveArmor() const;
    double effectiveMr() const;
    double effectiveAs() const;       // attacks/sec
    double effectiveMoveSpeed() const;
    double effectiveRange() const;
    double effectiveCrit() const;
    double effectiveCritDmg() const;
    double effectiveLethality() const;
    double effectiveMagicPenFlat() const;
    double effectiveArmorPenPct() const;
    double effectiveMagicPenPct() const;
    double effectiveLifeSteal() const;
    double effectiveOmnivamp() const;
    double effectiveTenacity() const;

    // Bonusy zbiorcze z items + runes
    StatBonus totalBonus() const;

    // Inventory
    void addItem(std::shared_ptr<Item> item);
    void removeItem(int index);
    void addRune(std::shared_ptr<Rune> rune);
    void clearItems();
    void clearRunes();

    // Level
    void setLevel(int lvl);
    void fullHeal();

    // Combat
    double attackDamage() const;  // raw AD damage on hit
    double spellDamage(double baseDamage, double apRatio, double adRatio,
                       DamageType type = DamageType::Magic) const;

    // Przyjmuje obrażenia
    void takeDamage(double raw, DamageType type, const Champion& source);
    bool isAlive() const { return currentHp > 0; }

    // Heal
    void heal(double amount);
    void spendMana(double amount);
    bool hasMana(double amount) const;

    // Status
    void applyStatus(StatusEffect eff, double duration);
    bool canAct() const;
    void tickStatus(double dt);
};

// ---- Item ----
enum class ItemPassive {
    None,
    // On-hit
    BotrkPassive,      // Blade of the Ruined King — % current HP physical on hit
    WitSEnd,           // Wit's End — magic on hit + shred
    SunderedSky,       // Sundered Sky — lifesteal
    TitanicHydra,      // Titanic Hydra — HP-scaling on-hit
    NashorsTooth,      // Nashor's Tooth — AP on-hit
    GuinsooRageblade,  // Guinsoo — double on-hit every 3 attacks
    LiandrysTorment,   // Liandry's — % HP burn per second
    DemonicEmbrace,     // Demonic Embrace — % HP burn
    // Actives
    EdgeOfNight,       // Edge of Night — spell shield
    Goredrinker,       // Goredrinker active — heal + AD
    // Utility
    SteraksGage,       // Sterak's — lifeline shield
    GuardianAngel,     // Guardian Angel — revive
    RanduinsOmen,      // Randuin's — reduce attacker AS
    Thornmail,         // Thornmail — grievous wounds + reflect
    ForceOfNature,    // FoN — magic dmg reduction
    Jaksho,            // Jak'Sho — bonus resists in combat
    HollowRadiance,    // Hollow Radiance — magic burn wave
    UnendingDespair,   // Unending Despair — heal/aoe
    KaenicRookern,     // Kaenic Rookern — magic shield
    CrimsonsAegis,     // Crimson Aegis — conduit
    Dawbringer,        // Dawbringer — heal allies
    Trailblazer,       // Trailblazer — MS bonus
    DeadMansPlate,     // Dead Man's Plate — MS stacking
    SpiritVisage,     // Spirit Visage — heal/shield amp
    // Mythic-like
    Bloodletters,     // Bloodletter's — enhanced lifesteal
    ProfaneHydra,     // Profane Hydra — AD waveclear
    Opportunity,      // Opportunity — lethality opener
    VoltaicCyclosword,// Voltaic Cyclosword — slow + damage
    Hubris,           // Hubris — lethality + execute
    Seryldas,         // Serylda's — slow + lethality
    AxiomArc,          // Axiom Arc — ult CD refund
    InfinityEdge,     // IE — crit dmg boost
    LastWhisper,      // Last Whisper — % armor pen
    LordDom,          // Lord Dominik's — % armor pen + bonus dmg
    MortalReminder,   // Mortal Reminder — grievous + % pen
    SeraphsEmbrace,   // Seraph's — AP shield
    Rabadons,         // Rabadon's — % AP boost
    VoidStaff,        // Void Staff — % magic pen
    Cryptbloom,        // Cryptbloom — % magic pen + heal
    Stormrazor,       // Stormrazor — energized
    RFC,              // Rapid Firecannon — range + energized
    StatikkShiv,      // Statikk Shiv — energized lightning
    Galeforce,        // Galeforce — active dash
    ImmortalShieldbow,// Immortal Shieldbow — lifeline
    Bloodthirster,    // Bloodthirster — overheal shield
    LichBane,         // Lich Bane — spellblade
    TrinityForce,     // Trinity Force — spellblade
    Sheen,            // Sheen — spellblade base
    RapidFirecannon,
    Zeal,
    BerserkersGreaves,// boots AS
    SorcerersShoes,   // boots magic pen
    PlatedSteelcaps,  // boots armor
    MercurysTreads,   // boots tenacity
    IonianBoots,      // boots CDR
    BootsOfSwiftness, // boots MS
    MobilityBoots,    // boots MS ooc
};

class Item {
public:
    std::string name;
    int id = 0;
    int goldCost = 0;
    StatBonus stats;
    ItemPassive passive = ItemPassive::None;

    // Specjalne parametry
    double passiveValue = 0;       // np. % HP dla BotRK
    double passiveValue2 = 0;      // druga wartość
    bool isLegendary = false;
    bool isMythic = false;         // (post-2024, nie ma mythic, ale oznaczamy legendarne)
    bool isBoots = false;
    std::string description;

    Item(std::string name, int gold, StatBonus stats, ItemPassive passive = ItemPassive::None,
         double pv1 = 0, double pv2 = 0, bool boots = false);

    // Tworzy gotowe przedmioty (fabryki)
    static std::shared_ptr<Item> createBotrk();
    static std::shared_ptr<Item> createInfinityEdge();
    static std::shared_ptr<Item> createRabadons();
    static std::shared_ptr<Item> createVoidStaff();
    static std::shared_ptr<Item> createBloodthirster();
    static std::shared_ptr<Item> createTrinityForce();
    static std::shared_ptr<Item> createLichBane();
    static std::shared_ptr<Item> createNashorsTooth();
    static std::shared_ptr<Item> createLiandrysTorment();
    static std::shared_ptr<Item> createLastWhisper();
    static std::shared_ptr<Item> createLordDominiks();
    static std::shared_ptr<Item> createSteraksGage();
    static std::shared_ptr<Item> createGuardianAngel();
    static std::shared_ptr<Item> createRanduinsOmen();
    static std::shared_ptr<Item> createThornmail();
    static std::shared_ptr<Item> createForceOfNature();
    static std::shared_ptr<Item> createJaksho();
    static std::shared_ptr<Item> createSpiritVisage();
    static std::shared_ptr<Item> createDeadMansPlate();
    static std::shared_ptr<Item> createSeryldas();
    static std::shared_ptr<Item> createBerserkersGreaves();
    static std::shared_ptr<Item> createSorcerersShoes();
    static std::shared_ptr<Item> createPlatedSteelcaps();
    static std::shared_ptr<Item> createMercurysTreads();
    static std::shared_ptr<Item> createWitsEnd();
    static std::shared_ptr<Item> createGuinsooRageblade();
    static std::shared_ptr<Item> createStatikkShiv();
    static std::shared_ptr<Item> createRFC();
    static std::shared_ptr<Item> createImmortalShieldbow();
    static std::shared_ptr<Item> createSunderedSky();
    static std::shared_ptr<Item> createTitanicHydra();
    static std::shared_ptr<Item> createDemonicEmbrace();
    static std::shared_ptr<Item> createUnendingDespair();
    static std::shared_ptr<Item> createHollowRadiance();
    static std::shared_ptr<Item> createKaenicRookern();
    static std::shared_ptr<Item> createCryptbloom();
    static std::shared_ptr<Item> createStormrazor();
    static std::shared_ptr<Item> createGaleforce();
    static std::shared_ptr<Item> createSheen();
    static std::shared_ptr<Item> createZeal();
    static std::shared_ptr<Item> createOpportunity();
    static std::shared_ptr<Item> createHubris();
    static std::shared_ptr<Item> createProfaneHydra();
    static std::shared_ptr<Item> createVoltaicCyclosword();
    static std::shared_ptr<Item> createAxiomArc();
    static std::shared_ptr<Item> createMortalReminder();
    static std::shared_ptr<Item> createSeraphsEmbrace();
    static std::shared_ptr<Item> createDawbringer();
    static std::shared_ptr<Item> createTrailblazer();
    static std::shared_ptr<Item> createCrimsonsAegis();
    static std::shared_ptr<Item> createBloodletters();
    static std::shared_ptr<Item> createIonianBoots();
    static std::shared_ptr<Item> createBootsOfSwiftness();
    static std::shared_ptr<Item> createMobilityBoots();

    // Wszystkie przedmioty
    static std::unordered_map<std::string, std::shared_ptr<Item>> allItems();
};

// ---- Rune ----
enum class RuneEffect {
    None,
    // Precision Keystones
    Conqueror,      // stacking AD/AP after spells/attacks
    LethalTempo,    // bonus AS beyond cap
    FleetFootwork,  // heal + MS on hit periodically
    PressTheAttack, // expose vulnerability — bonus dmg
    PhaseRush,      // (Sorcery) — actually Phase Rush
    // Domination
    Electrocute,    // burst on 3 hits
    DarkHarvest,    // execute scaling
    HailOfBlades,   // bonus AS for 3 attacks
    // Sorcery
    ArcaneComet,    // comet on spell hit
    SummonAery,     // Aery on spell/hit — dmg or shield
    // Resolve
    GraspOfUndying, // % HP dmg + heal on hit (melee)
    Aftershock,     // resists after CC
    // Inspiration
    FirstStrike,    // bonus dmg + gold for 3s
    UnsealedSpellbook,// summoner spell swaps
    // Minor runes
    Triumph,        // heal on kill + gold
    PresenceOfMind, // mana on kill
    LegendHaste,    // haste stacking
    LegendAlacrity, // AS stacking
    LegendBloodline, // lifesteal stacking
    CoupDeGrace,    // bonus dmg to low HP
    CutDown,        // bonus dmg to high HP
    LastStand,      // bonus dmg when low HP
    SuddenImpact,   // bonus lethality after dash
    ZombieWard,     // vision + AD/AP
    GhostPoro,      // vision + adaptive
    EyeballCollection,// AD/AP stacking
    TreasureHunter, // gold on unique takedowns
    RelentlessHunter,// OOC MS stacking
    IngeniousHunter,// item haste stacking
    UltimateHunter, // ult haste stacking
    NullifyingOrb,  // magic shield
    ManaflowBand,   // mana + regen
    Transcendence,  // haste at level milestones
    Scorch,         // burn on first spell
    Waterwalking,   // MS + adaptive in river
    AbsoluteFocus,  // bonus when high HP
    GatheringStorm, // scaling adaptive
    Demolish,       // tower dmg
    ShieldBash,      // shield → dmg
    Conditioning,   // resists after 10min
    Overgrowth,     // HP stacking from minions
    Revitalize,     // heal/shield amp
    BonePlating,    // flat dmg reduction
    SecondWind,     // regen after dmg
    Unflinching,    // tenacity after summoner
    MagicalFootwear,// free boots at 10min
    TripleTonic,    // stat choice
    FuturesMarket,  // debt
    BiscuitDelivery, // sustain
    CosmicInsight,  // bonus summoner haste
    ApproachVelocity,// MS toward CC'd
    TimeWarpTonic,   // potion boost
};

class Rune {
public:
    std::string name;
    RuneTree tree;
    RuneSlot slot;
    RuneEffect effect;
    double value = 0;        // parametr efekty (np. % bonus)
    double value2 = 0;
    std::string description;

    Rune(std::string name, RuneTree tree, RuneSlot slot, RuneEffect effect,
         double val = 0, double val2 = 0);

    // Fabryki popularnych run
    static std::shared_ptr<Rune> createConqueror();
    static std::shared_ptr<Rune> createLethalTempo();
    static std::shared_ptr<Rune> createFleetFootwork();
    static std::shared_ptr<Rune> createPressTheAttack();
    static std::shared_ptr<Rune> createElectrocute();
    static std::shared_ptr<Rune> createDarkHarvest();
    static std::shared_ptr<Rune> createHailOfBlades();
    static std::shared_ptr<Rune> createArcaneComet();
    static std::shared_ptr<Rune> createSummonAery();
    static std::shared_ptr<Rune> createPhaseRush();
    static std::shared_ptr<Rune> createGraspOfUndying();
    static std::shared_ptr<Rune> createAftershock();
    static std::shared_ptr<Rune> createFirstStrike();
    static std::shared_ptr<Rune> createTriumph();
    static std::shared_ptr<Rune> createPresenceOfMind();
    static std::shared_ptr<Rune> createLegendAlacrity();
    static std::shared_ptr<Rune> createLegendBloodline();
    static std::shared_ptr<Rune> createLegendHaste();
    static std::shared_ptr<Rune> createCoupDeGrace();
    static std::shared_ptr<Rune> createCutDown();
    static std::shared_ptr<Rune> createLastStand();
    static std::shared_ptr<Rune> createSuddenImpact();
    static std::shared_ptr<Rune> createEyeballCollection();
    static std::shared_ptr<Rune> createTreasureHunter();
    static std::shared_ptr<Rune> createRelentlessHunter();
    static std::shared_ptr<Rune> createIngeniousHunter();
    static std::shared_ptr<Rune> createUltimateHunter();
    static std::shared_ptr<Rune> createNullifyingOrb();
    static std::shared_ptr<Rune> createManaflowBand();
    static std::shared_ptr<Rune> createTranscendence();
    static std::shared_ptr<Rune> createScorch();
    static std::shared_ptr<Rune> createWaterwalking();
    static std::shared_ptr<Rune> createAbsoluteFocus();
    static std::shared_ptr<Rune> createGatheringStorm();
    static std::shared_ptr<Rune> createDemolish();
    static std::shared_ptr<Rune> createConditioning();
    static std::shared_ptr<Rune> createOvergrowth();
    static std::shared_ptr<Rune> createRevitalize();
    static std::shared_ptr<Rune> createBonePlating();
    static std::shared_ptr<Rune> createSecondWind();
    static std::shared_ptr<Rune> createUnflinching();
    static std::shared_ptr<Rune> createMagicalFootwear();
    static std::shared_ptr<Rune> createBiscuitDelivery();
    static std::shared_ptr<Rune> createCosmicInsight();
    static std::shared_ptr<Rune> createApproachVelocity();
    static std::shared_ptr<Rune> createTimeWarpTonic();
    static std::shared_ptr<Rune> createShieldBash();

    static std::unordered_map<std::string, std::shared_ptr<Rune>> allRunes();
};

// ---- Combat Simulator ----
struct DamageBreakdown {
    double physical = 0;
    double magic = 0;
    double trueDmg = 0;
    double total() const { return physical + magic + trueDmg; }
};

struct SimResult {
    bool attackerWon;
    double duration;            // seconds
    double attackerHpRemaining;
    double defenderHpRemaining;
    DamageBreakdown attackerDamage;
    DamageBreakdown defenderDamage;
    int attackerHits = 0;
    int defenderHits = 0;
    std::string log;
};

class CombatSimulator {
public:
    bool verbose = false;

    // Symulacja 1v1 auto-attack + proste ability
    SimResult simulate(Champion& attacker, Champion& defender, double maxDuration = 30.0);

    // Symulacja z custom ability callback (lambda zwraca Damage dla caster → target)
    SimResult simulateWithAbilities(
        Champion& attacker, Champion& defender,
        std::function<double(Champion& self, Champion& target, double time)> abilityFn,
        double abilityInterval, double maxDuration = 30.0);

    // DPS test: ile DPS osiąga champion vs target dummy o zadanych statystykach
    double dpsTest(Champion& champ, double targetArmor, double targetMr, double duration = 10.0);

    // Statystyki
    static double effectiveArmorAfterPen(double armor, double lethality,
                                          double pctArmorPen);
    static double effectiveMrAfterPen(double mr, double flatMagicPen,
                                      double pctMagicPen);
};

} // namespace lol