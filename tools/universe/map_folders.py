#!/usr/bin/env python3
"""tools/universe/map_folders.py: put every map into the same folders (map groups), region by region.

Every region gets the same four folders, in this order, plus one Shared folder for the maps
no region owns (docs/UNIVERSE_DECISIONS.md, "Map folders: the same for every region"):

    gMapGroup_<Region>_Outdoor    towns and routes
    gMapGroup_<Region>_Indoor     buildings
    gMapGroup_<Region>_Dungeons   caves, forests, towers
    gMapGroup_<Region>_Special    the region's special areas (frontier, safari, ships, islands)
    gMapGroup_Shared              the link rooms (reached from a menu) and our test room

A folder holds at most MAX_MAPS maps; past that it carries on in <name>_2, <name>_3, ...

Append-only (docs/REGION_TEMPLATE.md): saves and replays hold folder and map numbers, so a
folder that already exists keeps its place and its maps keep theirs. New maps go at the end of
their folder, new folders (a new region's, or an overflow _2) at the end of the list. Within a
folder maps come in the order of the folders they came from, so the ranges some code checks
(secret bases, the Battle Frontier, the Battle Pyramid's squares) stay in one piece.
tools/mapjson checks the names and the limits when it builds.

Usage: tools/universe/map_folders.py [--check]   (--check: change nothing; exit 1 if the
folders are not already as this script would make them)
"""
import json
import os
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
GROUPS = os.path.join(ROOT, 'data', 'maps', 'map_groups.json')

# 254 maps a folder: map numbers are bytes (0-254; 255 is MAP_UNDEFINED's).
MAX_MAPS = 254
# The regions in the order of enum Region (include/constants/regions.h). A map's region is its
# map.json "region"; a map without one is Hoenn's (tools/mapjson/mapjson.cpp, region_number).
REGIONS = ['Kanto', 'Johto', 'Hoenn', 'Sinnoh', 'Unova', 'Kalos', 'Alola', 'Galar', 'Hisui', 'Paldea']
KINDS = ['Outdoor', 'Indoor', 'Dungeons', 'Special']
# Maps no region owns: Emerald's link rooms (FRLG's copies are left out of the build,
# mapjson.cpp kantoExcludedMaps) and our test room.
SHARED = {
    'BattleColosseum_2P', 'BattleColosseum_4P', 'TradeCenter', 'RecordCorner', 'UnionRoom',
    'BattleColosseum_2P_Frlg', 'BattleColosseum_4P_Frlg', 'TradeCenter_Frlg', 'RecordCorner_Frlg',
    'UnionRoom_Frlg', 'StartRoom',
}


def kind_of_old_folder(name):
    """The kind of map an old folder held, from its name (gMapGroup_..., before this tool)."""
    n = name[len('gMapGroup_'):]
    for prefix in ('Gs_Kanto', 'Gs_'):
        if n.startswith(prefix):
            n = n[len(prefix):]
            break
    n = n.removesuffix('_Frlg')
    if n.startswith('TownsAndRoutes'):
        return 'Outdoor'
    if n == 'IndoorDynamic' or n in ('SpecialArea', 'IndigoPlateau', 'SafariZone', 'SSAqua', 'Link', 'UniverseTest'):
        return 'Special'
    if n.startswith('Indoor'):
        return 'Indoor'
    if n == 'Dungeons':
        return 'Dungeons'
    sys.exit(f'map_folders.py: no kind for the old folder {name}')


def region_of(map_name):
    with open(os.path.join(ROOT, 'data', 'maps', map_name, 'map.json'), encoding='utf-8') as f:
        region = json.load(f).get('region', 'REGION_HOENN')
    name = region.removeprefix('REGION_').capitalize()
    if name not in REGIONS:
        sys.exit(f'map_folders.py: map {map_name}: unknown region {region}')
    return name


def regroup(groups):
    """The new folders from the current ones. Already-made folders keep their kind and order."""
    buckets = {}  # (region, kind) -> maps, in order
    shared = []
    for old in groups['group_order']:
        new_style = old[len('gMapGroup_'):].split('_')
        for m in groups[old]:
            if m in SHARED:
                shared.append(m)
                continue
            if new_style[0] in REGIONS and len(new_style) >= 2 and new_style[1] in KINDS:
                kind = new_style[1]
            else:
                kind = kind_of_old_folder(old)
            buckets.setdefault((region_of(m), kind), []).append(m)
    folders = {}  # name -> maps, in the canonical order (a first run's order)

    def add(name, maps):
        for i in range(0, len(maps), MAX_MAPS):
            folders[name if i == 0 else f'{name}_{i // MAX_MAPS + 1}'] = maps[i:i + MAX_MAPS]

    add('gMapGroup_Shared', shared)
    for region in REGIONS:
        for kind in KINDS:
            if (region, kind) in buckets:
                add(f'gMapGroup_{region}_{kind}', buckets[(region, kind)])
    # Folders that exist keep their place; new ones follow.
    order = [g for g in groups['group_order'] if g in folders]
    order += [g for g in folders if g not in order]
    out = {'group_order': order}
    out.update({g: folders[g] for g in order})
    return out


def main():
    with open(GROUPS, encoding='utf-8') as f:
        groups = json.load(f)
    new = regroup(groups)
    before = sorted(m for g in groups['group_order'] for m in groups[g])
    after = sorted(m for g in new['group_order'] for m in new[g])
    if before != after:
        sys.exit('map_folders.py: maps were lost or doubled')
    if '--check' in sys.argv[1:]:
        if new != groups:
            print('map_folders.py: data/maps/map_groups.json is not in the region folders; run tools/universe/map_folders.py')
            return 1
        return 0
    with open(GROUPS, 'w', encoding='utf-8') as f:
        json.dump(new, f, indent=2)
        f.write('\n')
    for g in new['group_order']:
        print(f'{len(new[g]):4d}  {g}')
    print(f'{len(new["group_order"])} folders, {len(after)} maps')
    return 0


if __name__ == '__main__':
    sys.exit(main())
