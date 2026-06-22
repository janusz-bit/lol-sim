"""
lol_sim — Python interface for League of Legends combat simulator.
Wymaga skompilowanego modułu lol_sim_core (.so/.pyd) w ścieżce.
"""
import sys
import os
import json

# Znajdź moduł C++ — sprawdź build/ lub ten sam katalog
_module_paths = [
    os.path.join(os.path.dirname(__file__), "..", "build"),
    os.path.join(os.path.dirname(__file__), "..", "build", "Release"),
    os.path.join(os.path.dirname(__file__)),
    os.path.dirname(__file__),
]

for p in _module_paths:
    p = os.path.abspath(p)
    if os.path.isdir(p) and p not in sys.path:
        sys.path.insert(0, p)

try:
    import lol_sim_core
except ImportError:
    raise ImportError(
        "Nie znaleziono modułu lol_sim_core. Zbuduj projekt:\n"
        "  cd lol_sim && mkdir build && cd build\n"
        "  cmake .. && make\n"
        "Moduł .so powinien być w build/"
    )

from lol_sim_core import (
    Champion, Item, Rune, CombatSimulator, StatBonus, DamageType,
    StatusEffect, RuneTree, RuneSlot, ItemPassive, RuneEffect,
    DamageBreakdown, SimResult,
)

# Importuj fabryki items i runes
from lol_sim_core import allItems, allRunes

# Importuj fabryki championów
from .champions import create_champion, CHAMPIONS


class Simulator:
    """Główna klasa interfejsu — wysokiego poziomu."""

    def __init__(self, verbose=False):
        self.engine = CombatSimulator()
        self.engine.verbose = verbose

    def fight(self, champ1, champ2, max_duration=30.0):
        """Symulacja walki 1v1. Zwraca SimResult."""
        return self.engine.simulate(champ1, champ2, max_duration)

    def fight_with_abilities(self, champ1, champ2, ability_fn,
                              ability_interval=5.0, max_duration=30.0):
        """Walka z custom ability (Python lambda)."""
        return self.engine.simulateWithAbilities(
            champ1, champ2, ability_fn, ability_interval, max_duration)

    def dps(self, champ, target_armor=60, target_mr=32, duration=10.0):
        """Test DPS vs target dummy."""
        return self.engine.dpsTest(champ, target_armor, target_mr, duration)

    def compare_builds(self, champion_factory, builds, target_armor=80, target_mr=42):
        """Porównaj DPS różnych buildów itemów na tym samym championie."""
        results = []
        for name, items in builds:
            c = champion_factory()
            for item in items:
                c.addItem(item)
            dps = self.dps(c, target_armor, target_mr)
            results.append({"build": name, "dps": dps, "items": [i.name for i in items]})
        return results


# ---- Buildy predefiniowane ----
def adc_crit_build():
    """Standardowy ADC crit build."""
    return [
        lol_sim_core.createBerserkersGreaves(),
        lol_sim_core.createInfinityEdge(),
        lol_sim_core.createStatikkShiv(),
        lol_sim_core.createRFC(),
        lol_sim_core.createBloodthirster(),
        lol_sim_core.createLordDominiks(),
    ]

def adc_onhit_build():
    """ADC on-hit (Jinx/Guinsoo)."""
    return [
        lol_sim_core.createBerserkersGreaves(),
        lol_sim_core.createGuinsooRageblade(),
        lol_sim_core.createBotrk(),
        lol_sim_core.createWitsEnd(),
        lol_sim_core.createNashorsTooth(),
        lol_sim_core.createLordDominiks(),
    ]

def ap_burst_build():
    """AP burst (Ahri)."""
    return [
        lol_sim_core.createSorcerersShoes(),
        lol_sim_core.createRabadons(),
        lol_sim_core.createVoidStaff(),
        lol_sim_core.createLichBane(),
        lol_sim_core.createCryptbloom(),
        lol_sim_core.createSeraphsEmbrace(),
    ]

def bruiser_build():
    """Bruiser (Garen/Darius)."""
    return [
        lol_sim_core.createPlatedSteelcaps(),
        lol_sim_core.createSteraksGage(),
        lol_sim_core.createSunderedSky(),
        lol_sim_core.createDeadMansPlate(),
        lol_sim_core.createForceOfNature(),
        lol_sim_core.createGuardianAngel(),
    ]

def lethality_build():
    """Lethality ADC (Yasuo/jakikolwiek AD caster)."""
    return [
        lol_sim_core.createIonianBoots(),
        lol_sim_core.createOpportunity(),
        lol_sim_core.createHubris(),
        lol_sim_core.createSeryldas(),
        lol_sim_core.createAxiomArc(),
        lol_sim_core.createProfaneHydra(),
    ]

def tank_build():
    """Tank (Garen tank)."""
    return [
        lol_sim_core.createPlatedSteelcaps(),
        lol_sim_core.createJaksho(),
        lol_sim_core.createRanduinsOmen(),
        lol_sim_core.createForceOfNature(),
        lol_sim_core.createThornmail(),
        lol_sim_core.createSpiritVisage(),
    ]

BUILDS = {
    "ADC Crit": adc_crit_build,
    "ADC On-Hit": adc_onhit_build,
    "AP Burst": ap_burst_build,
    "Bruiser": bruiser_build,
    "Lethality": lethality_build,
    "Tank": tank_build,
}


# ---- Runy predefiniowane ----
def precision_conqueror_runes():
    """Standard precision Conqueror page."""
    return [
        lol_sim_core.createConqueror(),
        lol_sim_core.createTriumph(),
        lol_sim_core.createLegendAlacrity(),
        lol_sim_core.createCoupDeGrace(),
    ]

def domination_electrocute_runes():
    """Domination Electrocute page."""
    return [
        lol_sim_core.createElectrocute(),
        lol_sim_core.createSuddenImpact(),
        lol_sim_core.createEyeballCollection(),
        lol_sim_core.createUltimateHunter(),
    ]

def sorcery_aery_runes():
    """Sorcery Summon Aery page."""
    return [
        lol_sim_core.createSummonAery(),
        lol_sim_core.createManaflowBand(),
        lol_sim_core.createTranscendence(),
        lol_sim_core.createScorch(),
    ]

def resolve_grasp_runes():
    """Resolve Grasp of the Undying page."""
    return [
        lol_sim_core.createGraspOfUndying(),
        lol_sim_core.createDemolish(),
        lol_sim_core.createConditioning(),
        lol_sim_core.createOvergrowth(),
    ]

RUNES = {
    "Precision Conqueror": precision_conqueror_runes,
    "Domination Electrocute": domination_electrocute_runes,
    "Sorcery Aery": sorcery_aery_runes,
    "Resolve Grasp": resolve_grasp_runes,
}


def print_champion_stats(c):
    """Wypisz statystyki championa."""
    print(f"=== {c.name} ({c.title}) — Level {c.level} ===")
    print(f"  HP:      {c.effectiveHp():.0f} (current: {c.currentHp:.0f})")
    print(f"  MP:      {c.effectiveMp():.0f} (current: {c.currentMp:.0f})")
    print(f"  AD:      {c.effectiveAd():.1f}")
    print(f"  AP:      {c.effectiveAp():.1f}")
    print(f"  Armor:   {c.effectiveArmor():.1f}")
    print(f"  MR:      {c.effectiveMr():.1f}")
    print(f"  AS:      {c.effectiveAs():.3f} atk/sec")
    print(f"  Range:   {c.effectiveRange():.0f}")
    print(f"  MS:      {c.effectiveMoveSpeed():.0f}")
    print(f"  Crit:    {c.effectiveCrit()*100:.1f}%  (dmg x{c.effectiveCritDmg():.2f})")
    print(f"  LS:      {c.effectiveLifeSteal()*100:.1f}%")
    if c.items:
        print(f"  Items:   {', '.join(i.name for i in c.items)}")
    if c.runes:
        print(f"  Runes:   {', '.join(r.name for r in c.runes)}")


def print_sim_result(result, name1, name2):
    """Wypisz wynik symulacji walki."""
    winner = name1 if result.attackerWon else name2
    loser = name2 if result.attackerWon else name1
    print(f"\n=== WYNIK WALKI ===")
    print(f"  Zwycięzca: {winner}")
    print(f"  Czas:      {result.duration:.1f}s")
    print(f"  HP {name1}: {result.attackerHpRemaining:.0f}")
    print(f"  HP {name2}: {result.defenderHpRemaining:.0f}")
    print(f"  Hits:      {name1}={result.attackerHits}  {name2}={result.defenderHits}")
    print(f"  Obrażenia {name1}:")
    print(f"    Physical: {result.attackerDamage.physical:.0f}")
    print(f"    Magic:    {result.attackerDamage.magic:.0f}")
    print(f"    True:     {result.attackerDamage.trueDmg:.0f}")
    print(f"    Total:    {result.attackerDamage.total():.0f}")
    print(f"  Obrażenia {name2}:")
    print(f"    Physical: {result.defenderDamage.physical:.0f}")
    print(f"    Magic:    {result.defenderDamage.magic:.0f}")
    print(f"    True:     {result.defenderDamage.trueDmg:.0f}")
    print(f"    Total:    {result.defenderDamage.total():.0f}")


def champion_to_dict(c):
    """Eksportuj statystyki championa do dict (np. do JSON/API)."""
    return {
        "name": c.name,
        "title": c.title,
        "level": c.level,
        "hp": round(c.effectiveHp(), 1),
        "mp": round(c.effectiveMp(), 1),
        "ad": round(c.effectiveAd(), 1),
        "ap": round(c.effectiveAp(), 1),
        "armor": round(c.effectiveArmor(), 1),
        "mr": round(c.effectiveMr(), 1),
        "as": round(c.effectiveAs(), 3),
        "range": c.effectiveRange(),
        "moveSpeed": round(c.effectiveMoveSpeed(), 1),
        "crit": round(c.effectiveCrit() * 100, 1),
        "critDmg": round(c.effectiveCritDmg(), 2),
        "lifeSteal": round(c.effectiveLifeSteal() * 100, 1),
        "lethality": c.effectiveLethality(),
        "magicPen": c.effectiveMagicPenFlat(),
        "armorPenPct": round(c.effectiveArmorPenPct() * 100, 1),
        "magicPenPct": round(c.effectiveMagicPenPct() * 100, 1),
        "items": [i.name for i in c.items],
        "runes": [r.name for r in c.runes],
    }


def sim_result_to_dict(r, name1, name2):
    """Eksportuj wynik walki do dict."""
    return {
        "winner": name1 if r.attackerWon else name2,
        "duration": round(r.duration, 2),
        "attackerHpLeft": round(r.attackerHpRemaining, 1),
        "defenderHpLeft": round(r.defenderHpRemaining, 1),
        "attackerHits": r.attackerHits,
        "defenderHits": r.defenderHits,
        "attackerDamage": {
            "physical": round(r.attackerDamage.physical, 1),
            "magic": round(r.attackerDamage.magic, 1),
            "true": round(r.attackerDamage.trueDmg, 1),
            "total": round(r.attackerDamage.total(), 1),
        },
        "defenderDamage": {
            "physical": round(r.defenderDamage.physical, 1),
            "magic": round(r.defenderDamage.magic, 1),
            "true": round(r.defenderDamage.trueDmg, 1),
            "total": round(r.defenderDamage.total(), 1),
        },
    }