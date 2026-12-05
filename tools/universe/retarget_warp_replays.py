#!/usr/bin/env python3
"""tools/universe/retarget_warp_replays.py: renumber the debug menu's warps in the replays.

A replay warps with the debug menu (Utilities > Warp to map warp) by typing a map's group and
number. When the map folders change (tools/universe/map_folders.py), those numbers move; the map
a warp means does not: it is the map the replay waits for next (`wait-until map_name=MAP_...`).
This rewrites each warp's keys for that map's numbers now, from the generated
include/constants/map_groups.h (build first).

The keys for a number: the entry starts at the ones digit; each digit is UP pressed that many
times, then RIGHT moves to the next digit (lowest first, so no step exceeds the final number).

Usage: tools/universe/retarget_warp_replays.py [REPLAY...]   (default: tests/smoke/*.replay)
"""
import glob
import os
import re
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
HEADER = os.path.join(ROOT, 'include', 'constants', 'map_groups.h')


def map_numbers():
    numbers = {}
    with open(HEADER, encoding='utf-8') as f:
        text = f.read()
    for name, num, group in re.findall(r'^\s+(MAP_\w+)\s+= \((\d+) \| \((\d+) << 8\)\),', text, re.M):
        numbers[name] = (int(group), int(num))
    for alias, target in re.findall(r'^#define (MAP_\w+) (MAP_\w+)$', text, re.M):
        if target in numbers:
            numbers[alias] = numbers[target]
    return numbers


def keys_for(value):
    lines = []
    for i, digit in enumerate(reversed(str(value))):
        if i:
            lines.append('press RIGHT')
        if digit != '0':
            lines.append('press UP' if digit == '1' else f'press UP times {digit}')
    return lines


ENTRY = re.compile(r'^press (UP|RIGHT|LEFT|DOWN)\b')
STEP = re.compile(r'^wait-until debug_step=([01])\.0\b')
EXPECT = re.compile(r'^expect debug_input=(\d+)\s*$')
COMMENT = re.compile(r'^# (MAP_\w+) \(group \d+, map \d+\)$')


def retarget(lines, numbers, path):
    out = list(lines)
    i = 0
    changed = 0
    while i < len(out):
        if not out[i].startswith('press DOWN # Warp to map warp'):
            i += 1
            continue
        # The map: the next map_name the replay waits for.
        dest = None
        for j in range(i, len(out)):
            m = re.match(r'^wait-until map_name=(MAP_\w+)', out[j])
            if m:
                dest = m.group(1)
                break
        if dest is None or dest not in numbers:
            sys.exit(f'{path}:{i + 1}: a warp whose map ({dest}) is not in map_groups.h')
        group, num = numbers[dest]
        # Two entries follow: the group (debug_step 0) and the map (debug_step 1), each ending
        # with `expect debug_input=N`.
        j = i
        for value in (group, num):
            while j < len(out) and not STEP.match(out[j]):
                j += 1
            start = j + 1
            end = start
            while end < len(out) and ENTRY.match(out[end]):
                end += 1
            if end >= len(out) or not EXPECT.match(out[end]):
                sys.exit(f'{path}:{start + 1}: a warp entry without `expect debug_input=`')
            new = keys_for(value) + [f'expect debug_input={value}']
            if out[start:end + 1] != new:
                out[start:end + 1] = new
                changed += 1
            j = start + len(new)
        # The comment naming the map's numbers, where there is one just above the warp.
        for k in range(i - 1, max(i - 12, -1), -1):
            m = COMMENT.match(out[k])
            if m and m.group(1) == dest:
                out[k] = f'# {dest} (group {group}, map {num})'
                break
        i = j
    return out, changed


def main():
    numbers = map_numbers()
    paths = sys.argv[1:] or sorted(glob.glob(os.path.join(ROOT, 'tests', 'smoke', '*.replay')))
    for path in paths:
        with open(path, encoding='utf-8') as f:
            lines = f.read().split('\n')
        out, changed = retarget(lines, numbers, path)
        if out != lines:
            with open(path, 'w', encoding='utf-8') as f:
                f.write('\n'.join(out))
            print(f'{os.path.relpath(path, ROOT)}: {changed} entries renumbered')
    return 0


if __name__ == '__main__':
    sys.exit(main())
