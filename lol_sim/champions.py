"""
Fabryka championów LoL — dane bazowe zgodne z patch 14.x.
Upraszczamy: tylko najważniejsze statystyki.
"""
from lol_sim_core import Champion as _Champion

def create_jinx(level=1):
    c = _Champion("Jinx", "the Loose Cannon")
    c.baseHp = 610; c.hpPerLevel = 86
    c.baseHpRegen = 3.4; c.hpRegenPerLevel = 0.5
    c.baseMp = 245; c.mpPerLevel = 32
    c.baseMpRegen = 8; c.mpRegenPerLevel = 0.4
    c.baseAd = 57; c.adPerLevel = 3.7
    c.baseArmor = 22; c.armorPerLevel = 4.4
    c.baseMr = 30; c.mrPerLevel = 1.3
    c.baseAs = 0.625; c.asPerLevel = 1.0  # Jinx ma niski AS growth
    c.baseMoveSpeed = 325
    c.baseRange = 525  # rockets 600+, uproszczenie
    c.critDmg = 1.75
    c.setLevel(level)
    return c

def create_garen(level=1):
    c = _Champion("Garen", "the Might of Demacia")
    c.baseHp = 690; c.hpPerLevel = 96
    c.baseHpRegen = 8; c.hpRegenPerLevel = 0.5
    c.baseMp = 0; c.mpPerLevel = 0
    c.baseMpRegen = 0; c.mpRegenPerLevel = 0
    c.baseAd = 66; c.adPerLevel = 4.5
    c.baseArmor = 36; c.armorPerLevel = 5.0
    c.baseMr = 32; c.mrPerLevel = 1.25
    c.baseAs = 0.685; c.asPerLevel = 2.9
    c.baseMoveSpeed = 340
    c.baseRange = 175  # melee
    c.critDmg = 1.75
    c.setLevel(level)
    return c

def create_ahri(level=1):
    c = _Champion("Ahri", "the Nine-Tailed Fox")
    c.baseHp = 590; c.hpPerLevel = 90
    c.baseHpRegen = 5.5; c.hpRegenPerLevel = 0.5
    c.baseMp = 418; c.mpPerLevel = 50
    c.baseMpRegen = 8; c.mpRegenPerLevel = 0.8
    c.baseAd = 53; c.adPerLevel = 3.0
    c.baseArmor = 21; c.armorPerLevel = 4.3
    c.baseMr = 30; c.mrPerLevel = 1.3
    c.baseAs = 0.668; c.asPerLevel = 2.0
    c.baseMoveSpeed = 330
    c.baseRange = 550
    c.critDmg = 1.75
    c.setLevel(level)
    return c

def create_yasuo(level=1):
    c = _Champion("Yasuo", "the Unforgiven")
    c.baseHp = 590; c.hpPerLevel = 95
    c.baseHpRegen = 6; c.hpRegenPerLevel = 0.5
    c.baseMp = 0; c.mpPerLevel = 0
    c.baseMpRegen = 0; c.mpRegenPerLevel = 0
    c.baseAd = 60; c.adPerLevel = 3.7
    c.baseArmor = 30; c.armorPerLevel = 4.4
    c.baseMr = 32; c.mrPerLevel = 1.25
    c.baseAs = 0.697; c.asPerLevel = 3.0
    c.baseMoveSpeed = 345
    c.baseRange = 175  # melee
    c.critDmg = 1.75
    c.setLevel(level)
    return c

def create_caitlyn(level=1):
    c = _Champion("Caitlyn", "the Sheriff of Piltover")
    c.baseHp = 540; c.hpPerLevel = 90
    c.baseHpRegen = 3.5; c.hpRegenPerLevel = 0.5
    c.baseMp = 314; c.mpPerLevel = 50
    c.baseMpRegen = 7; c.mpRegenPerLevel = 0.7
    c.baseAd = 62; c.adPerLevel = 3.8
    c.baseArmor = 22; c.armorPerLevel = 4.7
    c.baseMr = 30; c.mrPerLevel = 1.3
    c.baseAs = 0.681; c.asPerLevel = 4.0
    c.baseMoveSpeed = 325
    c.baseRange = 650  # najdłuższy zasięg ADC
    c.critDmg = 1.75
    c.setLevel(level)
    return c

def create_darius(level=1):
    c = _Champion("Darius", "the Hand of Noxus")
    c.baseHp = 652; c.hpPerLevel = 100
    c.baseHpRegen = 10; c.hpRegenPerLevel = 1.0
    c.baseMp = 0; c.mpPerLevel = 0
    c.baseMpRegen = 0; c.mpRegenPerLevel = 0
    c.baseAd = 64; c.adPerLevel = 5.0
    c.baseArmor = 39; c.armorPerLevel = 5.2
    c.baseMr = 32; c.mrPerLevel = 1.25
    c.baseAs = 0.625; c.asPerLevel = 2.0
    c.baseMoveSpeed = 340
    c.baseRange = 175  # melee
    c.critDmg = 1.75
    c.setLevel(level)
    return c

# Rejestr wszystkich championów
CHAMPIONS = {
    "Jinx": create_jinx,
    "Garen": create_garen,
    "Ahri": create_ahri,
    "Yasuo": create_yasuo,
    "Caitlyn": create_caitlyn,
    "Darius": create_darius,
}

def create_champion(name, level=1):
    if name not in CHAMPIONS:
        raise ValueError(f"Nieznany champion: {name}. Dostępni: {list(CHAMPIONS.keys())}")
    return CHAMPIONS[name](level)