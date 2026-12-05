#!/usr/bin/env python3
"""Pokémon Universe: refuse a region's map that names another region's flag, var or trainer.

Every region's flags, vars and trainers use the same numbers (docs/UNIVERSE_DECISIONS.md, "The
same numbers in every region"), and a number means the region of the map the player is on. So a
Johto map that names Kanto's FLAG_HIDE_MEWTWO reads Johto's flag of that number, whatever it is.
A map names its own region's names, Emerald's (the same everywhere) or the universe's
(include/constants/universe.h); to touch another region's, a script says so (`useregion`).

Usage: tools/universe/check_region_names.py [REPO]   (exit 1 and a list when a map breaks the rule)
"""
import glob
import json
import os
import re
import sys

# Each region's generated or frozen headers: names defined there are that region's.
REGION_HEADERS = {
    'REGION_KANTO': ['flags_kanto.h', 'vars_kanto.h', 'opponents_kanto.h', 'flags_kanto_obstacles.h'],
    'REGION_JOHTO': ['flags_johto.h', 'vars_johto.h', 'opponents_johto.h', 'flags_johto_obstacles.h'],
}
NAME = re.compile(r'\b(?:FLAG|VAR|TRAINER)_[A-Z0-9_]+\b')
DEFINE = re.compile(r'#define\s+((?:FLAG|VAR|TRAINER)_\w+)\s+(0x[0-9a-fA-F]+|\d+)')
# A line that says which region it means: `useregion` before it in the same script is not
# tracked; a line may instead carry this marker.
ALLOWED = '@ other region:'


def region_names(repo):
    names = {}
    for region, headers in REGION_HEADERS.items():
        found = set()
        for h in headers:
            for m in DEFINE.finditer(open(os.path.join(repo, 'include/constants', h)).read()):
                if int(m.group(2), 0) != 0:  # names a region leaves at 0 are stubs, not its own
                    found.add(m.group(1))
        names[region] = found
    return names


def main():
    repo = sys.argv[1] if len(sys.argv) > 1 else '.'
    names = region_names(repo)
    problems = []
    for map_json in sorted(glob.glob(os.path.join(repo, 'data/maps/*/map.json'))):
        region = json.load(open(map_json)).get('region', 'REGION_HOENN')
        if region not in names:
            continue  # Hoenn's maps use Emerald's numbers, which are the same everywhere
        own = names[region]
        others = set().union(*(n for r, n in names.items() if r != region)) - own
        for path in sorted(glob.glob(os.path.join(os.path.dirname(map_json), '*'))):
            if not path.endswith(('.inc', '.json', '.pory')):
                continue
            for number, line in enumerate(open(path, errors='replace'), 1):
                if ALLOWED in line:
                    continue
                for name in sorted(set(NAME.findall(line)) & others):
                    problems.append(f'{os.path.relpath(path, repo)}:{number}: {name} is another region\'s '
                                    f'({region} map); use its own name, or `useregion` and mark the line "{ALLOWED}"')
    for p in problems:
        print(p)
    if problems:
        print(f'check_region_names: {len(problems)} use(s) of another region\'s names')
        return 1
    print('check_region_names: every region map names only its own flags, vars and trainers')
    return 0


if __name__ == '__main__':
    sys.exit(main())
