# LoL Combat Simulator

Symulator walk League of Legends w C++ z interfejsem Python.

## Architektura

- C++ core (silnik statystyk i symulacji) z bindingami pybind11
- Python interfejs (CLI + API) do konfiguracji i uruchamiania symulacji

## Struktura

    lol_sim/
    ├── CMakeLists.txt          # Build CMake (opcjonalny)
    ├── build.sh                # Build script (bez cmake, g++ directly)
    ├── include/
    │   └── lol_sim.hpp         # Wszystkie deklaracje klas
    ├── src/
    │   ├── Champion.cpp        # Logika championów
    │   ├── Item.cpp            # Fabryki przedmiotów (54 itemy)
    │   ├── Rune.cpp            # Fabryki run (47 run)
    │   ├── CombatSimulator.cpp # Symulacja walki
    │   └── bindings.cpp        # Bindingi pybind11
    ├── lol_sim/                # Pakiet Python
    │   ├── __init__.py          # API: Simulator, builds, runes, helpers
    │   ├── champions.py         # Fabryki championów (Jinx, Garen, Ahri, ...)
    │   └── __main__.py           # CLI interface
    └── build/
        └── lol_sim_core.so     # Skompilowany moduł C++

## Budowanie

    ./build.sh

Lub ręcznie (na NixOS bez cmake):

    g++ -std=c++17 -shared -fPIC -O2 \
        -I<pybind11/include> \
        -I<python3.11/include> \
        -Iinclude \
        src/*.cpp \
        -o build/lol_sim_core.so

## Użycie CLI

    # Statystyki championa z buildem
    python -m lol_sim stats Jinx --level 18 --build "ADC Crit"

    # Symulacja walki 1v1
    python -m lol_sim fight Garen Jinx --level1 18 --level2 18 \
        --build1 Bruiser --build2 "ADC Crit"

    # Test DPS
    python -m lol_sim dps Jinx --level 18 --build "ADC Crit" --armor 80

    # Porównanie buildów
    python -m lol_sim compare-builds Jinx --level 18

    # Lista dostępnych danych
    python -m lol_sim list champions
    python -m lol_sim list items
    python -m lol_sim list runes
    python -m lol_sim list builds

## Użycie API

    import lol_sim
    from lol_sim import create_champion, Simulator

    # Stwórz championa
    jinx = create_champion("Jinx", level=18)

    # Dodaj przedmioty
    import lol_sim_core
    jinx.addItem(lol_sim_core.createInfinityEdge())
    jinx.addItem(lol_sim_core.createBerserkersGreaves())

    # Dodaj runy
    jinx.addRune(lol_sim_core.createConqueror())
    jinx.addRune(lol_sim_core.createTriumph())

    # Symuluj walkę
    garen = create_champion("Garen", level=18)
    garen.addItem(lol_sim_core.createSteraksGage())

    sim = Simulator()
    result = sim.fight(jinx, garen)
    print(f"Winner: {'Jinx' if result.attackerWon else 'Garen'}")

## Dostępne dane

- 6 championów: Jinx, Garen, Ahri, Yasuo, Caitlyn, Darius
- 54 przedmioty (z passive effects: BotRK, IE, Liandry's, Trinity Force, ...)
- 47 run (Conqueror, Electrocute, Aery, Grasp, ...)
- 6 predefiniowanych buildów: ADC Crit, ADC On-Hit, AP Burst, Bruiser, Lethality, Tank
- 4 strony run: Precision Conqueror, Domination Electrocute, Sorcery Aery, Resolve Grasp

## Model symulacji

- Tick-based (50ms = 20 ticks/sec)
- Auto-attack z crit (expected value)
- On-hit effects (BotRK %HP, Wit's End, Nashor's, Titanic, Statikk)
- Spellblade (Sheen/Trinity/Lich Bane z 1.5s CD)
- Burn effects (Liandry's, Demonic Embrace — % HP/sec)
- Lifesteal
- Penetration (lethality, % armor pen, flat/% magic pen)
- Status effects (stun, root, slow, silence)
- Rune effects (Conqueror stacks, Press the Attack, Dark Harvest)
- Regen HP/MP per tick
- Soft caps on move speed

## Dodawanie nowych championów

W `lol_sim/champions.py` dodaj funkcję fabrykującą:

    def create_my_champion(level=1):
        c = _Champion("Name", "Title")
        c.baseHp = 600; c.hpPerLevel = 90
        c.baseAd = 65; c.adPerLevel = 3.5
        # ... inne statystyki
        c.setLevel(level)
        return c

    CHAMPIONS["Name"] = create_my_champion