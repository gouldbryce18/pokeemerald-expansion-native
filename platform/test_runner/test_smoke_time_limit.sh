#!/bin/bash
# Tests the time limit of the replay gates (tests/smoke/lib.sh): a game that
# stops running frames never reaches its script's next command, so nothing in
# the script can end it, and without a limit the gate hangs with it (the soft
# reset's four keys and expansion's assertion screen both did, until
# 2026-11-29). The fake game below ignores its arguments and sleeps; with
# SMOKE_TIME_LIMIT=2 the gate must end it, fail, and say why, long before the
# fake would end by itself.
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd)
root=$(cd "$here/../.." && pwd)
CHECKED=tests/smoke/lib.sh
. "$here/script_checks.sh"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT

# Longer than the test is allowed to take, so a gate with no limit is told
# from one that has it by the clock as well as by the message.
FAKE_SECONDS=40
cat > "$tmp/game" <<SH
#!/bin/bash
sleep $FAKE_SECONDS
SH
chmod +x "$tmp/game"

status=0
start=$SECONDS
SMOKE_TIME_LIMIT=2 "$root/tests/smoke/run.sh" "$tmp/game" "$tmp/out" > "$tmp/stdout" 2> "$tmp/stderr" || status=$?
took=$((SECONDS - start))

check "the gate fails (status $status)" test "$status" -eq 1
check "it ends long before the game would ($took seconds)" test "$took" -lt 20
check "it says the replay did not end within the limit" \
    grep -q -E '^FAIL: work: the replay did not end within 2 seconds' "$tmp/stdout"
check "it says so for the second start too, the one into a missing directory" \
    grep -q -E '^FAIL: made_by_the_session: the replay did not end within 2 seconds' "$tmp/stdout"
check "it names what that means" grep -q 'no longer runs frames' "$tmp/stdout"
finish
