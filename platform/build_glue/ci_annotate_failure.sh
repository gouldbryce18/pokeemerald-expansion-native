#!/bin/sh
# ci_annotate_failure.sh LOG_DIR: repeats the error lines of the logs in LOG_DIR as GitHub
# Actions error annotations (.github/workflows/native.yml), which anyone can read from the API;
# a job's own log needs a login. GitHub keeps 10 error annotations a step, so the newest log
# (the failing step's) comes first, with at most 5 lines a log, each cut to 300 characters.
# Compiler command lines (which name -Werror) are not errors and are left out.
dir="${1:?usage: ci_annotate_failure.sh LOG_DIR}"
# shellcheck disable=SC2045 # the logs are ours: names without spaces
for log in $(ls -t "$dir"/*.log 2>/dev/null); do
    [ -f "$log" ] || continue
    lines="$(grep -n -E 'error:|Error [0-9]|FAIL|not found|No such file|need .make|: (style|warning|performance|portability): .*\[[A-Za-z0-9_]+\]$' "$log" |
        grep -v -E '^[0-9]+:([a-z0-9_-]*-)?(gcc|g\+\+|cc|clang)[ ]' | head -n 5)"
    [ -n "$lines" ] || lines="$(tail -n 5 "$log")"
    printf '%s\n' "$lines" | cut -c1-300 | sed "s|^|::error title=$(basename "$log")::|"
done
exit 0
