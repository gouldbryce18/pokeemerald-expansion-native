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

# A gamepad mapping for the built-in buttons (SDL's gamecontrollerdb format,
# one line per pad): without one SDL may not see the buttons as a game
# controller, and the game reads only game controllers and the keyboard. Ours
# first (written for this device), else PortMaster's, if the firmware has it
# (the RG35XXSP's stock firmware ships it at /roms/ports/PortMaster).
mapping_file=""
for f in "$game/gamecontrollerdb.txt" /mnt/mod/ctrl/gamecontrollerdb.txt \
         /roms/ports/PortMaster/gamecontrollerdb.txt /mnt/mmc/Roms/PORTS/PortMaster/gamecontrollerdb.txt; do
    if [ -f "$f" ]; then
        mapping_file=$f
        break
    fi
done
if [ -n "$mapping_file" ]; then
    SDL_GAMECONTROLLERCONFIG=$(grep -v '^#' "$mapping_file")
    export SDL_GAMECONTROLLERCONFIG
fi

{
    echo "=== started $(date)"
    uname -a
    # Whether the firmware could give a remote shell over Wi-Fi (to copy and run
    # builds without moving the card): an SSH server, and the network.
    echo "=== remote shell: SSH servers, running ones, network"
    ls /usr/sbin/sshd /usr/sbin/dropbear /usr/bin/dropbear /sbin/dropbear 2>&1
    ps -e 2>/dev/null | grep -E "sshd|dropbear|ftp|smbd" | grep -v grep
    ip -4 addr 2>&1 | grep -E "^[0-9]|inet "
    echo "=== the firmware's port controls (/mnt/mod/ctrl)"; ls /mnt/mod/ctrl 2>&1 | head -n 40
    echo "=== controller mappings: ${mapping_file:-none found}"
    [ -n "$mapping_file" ] && grep -i "anbernic" "$mapping_file"
    echo "=== game output"
    # --perf: a line every ~10 s with frame time and peak memory (the handheld's limits);
    # --device-report: SDL, its drivers, the joysticks, and the first presses
    ./pokeemerald-native --data-dir "$game" --perf --device-report "$@"
    echo "=== exit status $?"
} > "$log" 2>&1

sync
