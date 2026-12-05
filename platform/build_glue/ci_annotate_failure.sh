#!/bin/sh
# ci_annotate_failure.sh LOG_DIR: repeats the error lines of the logs in LOG_DIR as GitHub
# Actions error annotations (.github/workflows/native.yml), which anyone can read from the API;
# a job's own log needs a login. Text only: at most 10 lines a log, each cut to 300 characters.
# Compiler command lines (which name -Werror) are not errors and are left out.
dir="${1:?usage: ci_annotate_failure.sh LOG_DIR}"
for log in "$dir"/*.log; do
    [ -f "$log" ] || continue
    lines="$(grep -n -E 'error:|Error [0-9]|FAIL|not found|No such file|need .make|: (style|warning|performance|portability): ' "$log" |
        grep -v -E '^[0-9]+:([a-z0-9_-]*-)?(gcc|g\+\+|cc|clang)[ ]' | head -n 10)"
    [ -n "$lines" ] || lines="$(tail -n 10 "$log")"
    printf '%s\n' "$lines" | cut -c1-300 | sed "s|^|::error title=$(basename "$log")::|"
done
exit 0
