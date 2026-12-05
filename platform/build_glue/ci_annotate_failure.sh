#!/bin/sh
# ci_annotate_failure.sh LOG_DIR: repeats the error lines of the logs in LOG_DIR as GitHub
# Actions error annotations (.github/workflows/native.yml), which anyone can read from the API;
# a job's own log needs a login. Text only: at most 10 lines a log, each cut to 300 characters.
dir="${1:?usage: ci_annotate_failure.sh LOG_DIR}"
for log in "$dir"/*.log; do
    [ -f "$log" ] || continue
    lines="$(grep -n -E 'error|Error|FAIL|not found|No such|need .make' "$log" | grep -v '^[0-9]*:make\[' | head -n 10)"
    [ -n "$lines" ] || lines="$(tail -n 10 "$log")"
    printf '%s\n' "$lines" | cut -c1-300 | sed "s|^|::error title=$(basename "$log")::|"
done
exit 0
