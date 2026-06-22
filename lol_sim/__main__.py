"""
CLI interface dla LoL Simulator.
Użycie:
    python -m lol_sim stats <champion> [--level N] [--build NAME] [--runes NAME]
    python -m lol_sim fight <champ1> <champ2> [--level1 N] [--level2 N]
                              [--build1 NAME] [--build2 NAME]
                              [--runes1 NAME] [--runes2 NAME]
                              [--verbose] [--max-duration N]
    python -m lol_sim dps <champion> [--level N] [--build NAME] [--runes NAME]
                             [--armor N] [--mr N]
    python -m lol_sim compare-builds <champion> [--level N]
    python -m lol_sim list [champions|items|runes|builds]
"""
import sys
import argparse
import json

# Importuj pakiet
from . import (
    Simulator, create_champion, CHAMPIONS, BUILDS, RUNES,
    print_champion_stats, print_sim_result, champion_to_dict,
    sim_result_to_dict,
)
import lol_sim_core


def cmd_stats(args):
    c = create_champion(args.champion, args.level)
    if args.build:
        for item in BUILDS[args.build]():
            c.addItem(item)
    if args.runes:
        for rune in RUNES[args.runes]():
            c.addRune(rune)
    if args.json:
        print(json.dumps(champion_to_dict(c), indent=2))
    else:
        print_champion_stats(c)


def cmd_fight(args):
    c1 = create_champion(args.champ1, args.level1)
    c2 = create_champion(args.champ2, args.level2)
    if args.build1:
        for item in BUILDS[args.build1]():
            c1.addItem(item)
    if args.build2:
        for item in BUILDS[args.build2]():
            c2.addItem(item)
    if args.runes1:
        for rune in RUNES[args.runes1]():
            c1.addRune(rune)
    if args.runes2:
        for rune in RUNES[args.runes2]():
            c2.addRune(rune)

    sim = Simulator(verbose=args.verbose)
    result = sim.fight(c1, c2, args.max_duration)

    if args.json:
        d = sim_result_to_dict(result, c1.name, c2.name)
        print(json.dumps(d, indent=2))
    else:
        print_champion_stats(c1)
        print()
        print_champion_stats(c2)
        print_sim_result(result, c1.name, c2.name)
        if args.verbose and result.log:
            print("\n--- LOG ---")
            print(result.log[:5000])  # limit output


def cmd_dps(args):
    c = create_champion(args.champion, args.level)
    if args.build:
        for item in BUILDS[args.build]():
            c.addItem(item)
    if args.runes:
        for rune in RUNES[args.runes]():
            c.addRune(rune)

    sim = Simulator()
    dps = sim.dps(c, args.armor, args.mr)
    print(f"DPS: {dps:.1f} (armor={args.armor}, mr={args.mr})")
    if args.json:
        d = champion_to_dict(c)
        d["dps"] = round(dps, 1)
        d["targetArmor"] = args.armor
        d["targetMr"] = args.mr
        print(json.dumps(d, indent=2))


def cmd_compare_builds(args):
    c_factory = lambda: create_champion(args.champion, args.level)
    sim = Simulator()
    results = sim.compare_builds(c_factory, [
        (name, build()) for name, build in BUILDS.items()
    ], target_armor=args.armor, target_mr=args.mr)

    results.sort(key=lambda x: x["dps"], reverse=True)
    print(f"=== DPS porównanie buildów dla {args.champion} (lv {args.level}) ===")
    print(f"{'Build':<15} {'DPS':>8}  Items")
    print("-" * 60)
    for r in results:
        print(f"{r['build']:<15} {r['dps']:>8.1f}  {', '.join(r['items'])}")
    if args.json:
        print(json.dumps(results, indent=2))


def cmd_list(args):
    if args.what == "champions":
        print("Dostępni championi:")
        for name in sorted(CHAMPIONS.keys()):
            print(f"  {name}")
    elif args.what == "items":
        items = lol_sim_core.allItems()
        print(f"Dostępne przedmioty ({len(items)}):")
        for name in sorted(items.keys()):
            it = items[name]
            print(f"  {name:<35} {it.goldCost:>5}g")
    elif args.what == "runes":
        runes = lol_sim_core.allRunes()
        print(f"Dostępne runy ({len(runes)}):")
        for name in sorted(runes.keys()):
            print(f"  {name}")
    elif args.what == "builds":
        print("Dostępne buildy:")
        for name in sorted(BUILDS.keys()):
            print(f"  {name}")
    else:
        print("Dostępne: champions, items, runes, builds")


def main():
    parser = argparse.ArgumentParser(description="LoL Combat Simulator")
    sub = parser.add_subparsers(dest="command", required=True)

    # stats
    p = sub.add_parser("stats", help="Pokaż statystyki championa")
    p.add_argument("champion")
    p.add_argument("--level", type=int, default=1)
    p.add_argument("--build", choices=list(BUILDS.keys()))
    p.add_argument("--runes", choices=list(RUNES.keys()))
    p.add_argument("--json", action="store_true")
    p.set_defaults(func=cmd_stats)

    # fight
    p = sub.add_parser("fight", help="Symuluj walkę 1v1")
    p.add_argument("champ1")
    p.add_argument("champ2")
    p.add_argument("--level1", type=int, default=1)
    p.add_argument("--level2", type=int, default=1)
    p.add_argument("--build1", choices=list(BUILDS.keys()))
    p.add_argument("--build2", choices=list(BUILDS.keys()))
    p.add_argument("--runes1", choices=list(RUNES.keys()))
    p.add_argument("--runes2", choices=list(RUNES.keys()))
    p.add_argument("--verbose", action="store_true")
    p.add_argument("--max-duration", type=float, default=30.0)
    p.add_argument("--json", action="store_true")
    p.set_defaults(func=cmd_fight)

    # dps
    p = sub.add_parser("dps", help="Test DPS championa")
    p.add_argument("champion")
    p.add_argument("--level", type=int, default=1)
    p.add_argument("--build", choices=list(BUILDS.keys()))
    p.add_argument("--runes", choices=list(RUNES.keys()))
    p.add_argument("--armor", type=float, default=60)
    p.add_argument("--mr", type=float, default=32)
    p.add_argument("--json", action="store_true")
    p.set_defaults(func=cmd_dps)

    # compare-builds
    p = sub.add_parser("compare-builds", help="Porównaj DPS różnych buildów")
    p.add_argument("champion")
    p.add_argument("--level", type=int, default=18)
    p.add_argument("--armor", type=float, default=80)
    p.add_argument("--mr", type=float, default=42)
    p.add_argument("--json", action="store_true")
    p.set_defaults(func=cmd_compare_builds)

    # list
    p = sub.add_parser("list", help="Lista dostępnych danych")
    p.add_argument("what", nargs="?", default="champions",
                    choices=["champions", "items", "runes", "builds"])
    p.set_defaults(func=cmd_list)

    args = parser.parse_args()
    args.func(args)


if __name__ == "__main__":
    main()