#!/bin/sh
# device_probe.sh: writes what the handheld's firmware offers a native port
# to device_info.txt beside this script, and changes nothing else.
#
# Copy it to the SD card's Roms/PORTS/ folder (Anbernic stock firmware) and
# launch it from the Ports (or Apps) menu; the screen may stay black for a
# second. Then read Roms/PORTS/device_info.txt on the PC.

here=$(cd "$(dirname "$0")" && pwd)
out="$here/device_info.txt"

section() { printf '\n=== %s\n' "$1"; }

{
    section "date"; date
    section "script folder"; echo "$here"
    section "uname"; uname -a
    section "os-release"; cat /etc/os-release 2>&1
    section "glibc"; ldd --version 2>&1 | head -n 1
    ls /lib/aarch64-linux-gnu/libc.so.6 /lib/libc.so.6 /usr/lib/libc.so.6 2>/dev/null
    section "SDL2 libraries"
    find / -xdev \( -name 'libSDL2-2.0.so*' -o -name 'libSDL2.so*' \) 2>/dev/null
    section "memory"; free -m 2>&1
    section "screen (framebuffer)"
    cat /sys/class/graphics/fb0/virtual_size /sys/class/graphics/fb0/bits_per_pixel 2>&1
    section "DRM devices"; ls -l /dev/dri 2>&1
    section "sound cards"; cat /proc/asound/cards 2>&1
    section "input devices"; cat /proc/bus/input/devices 2>&1
    section "mounts"; mount 2>&1
    section "disk space"; df -h 2>&1
    section "PortMaster"
    for d in /mnt/mmc/MUOS/PortMaster /roms/ports/PortMaster /mnt/mmc/Roms/PORTS/PortMaster \
             /mnt/sdcard/Roms/PORTS/PortMaster /opt/system/Tools/PortMaster; do
        [ -d "$d" ] && echo "found: $d"
    done
    find / -xdev -maxdepth 4 -type d -name PortMaster 2>/dev/null
    section "ports folder"; ls -la "$here" 2>&1
    section "launcher processes"; ps 2>/dev/null | head -n 40
    section "environment"; env | sort
} > "$out" 2>&1

sync
