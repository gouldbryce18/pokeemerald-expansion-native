#!/bin/sh
# PokemonUniverse.sh: starts the game on a Linux handheld (first target:
# Anbernic RG35XXSP, stock firmware), from the firmware's Ports menu.
#
# Lives in Roms/PORTS/ beside the folder pokemonuniverse/, which holds the
# game (pokeemerald-native), settings.ini, the save, and log.txt: everything
# this run printed, so that a failed start can be read on a PC afterwards.
# Paths are relative to this script (CLAUDE.md, H7). Arguments are passed to
# the game (the qemu check in docs/BUILDING.md uses that).
#
# SDL2 is the device's own: the game looks for libSDL2-2.0.so.0 beside itself
# first ($ORIGIN), and none is shipped, so the system's is used, with the
# device's screen, sound and input drivers.

here=$(cd "$(dirname "$0")" && pwd)
game="$here/pokemonuniverse"
log="$game/log.txt"

cd "$game" || exit 1
chmod +x ./pokeemerald-native 2>/dev/null

# A gamepad mapping for the built-in buttons, if one has been written for
# this device (SDL's gamecontrollerdb format, one line per pad): without one
# SDL may not see the buttons as a game controller, and the game reads only
# game controllers and the keyboard.
if [ -f "$game/gamecontrollerdb.txt" ]; then
    SDL_GAMECONTROLLERCONFIG=$(grep -v '^#' "$game/gamecontrollerdb.txt")
    export SDL_GAMECONTROLLERCONFIG
fi

{
    echo "=== started $(date)"
    uname -a
    echo "=== game output"
    ./pokeemerald-native --data-dir "$game" "$@"
    echo "=== exit status $?"
} > "$log" 2>&1

sync
