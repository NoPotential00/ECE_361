#!/bin/sh
set -eu
cd "$(dirname "$0")"
actual=$(mktemp)
trap 'rm -f "$actual"' EXIT HUP INT TERM
for scenario in scenarios/*.txt; do
    name=$(basename "$scenario" .txt)
    ./replay "$scenario" > "$actual"
    diff -u "expected/$name.txt" "$actual"
    printf 'PASS regression %s\n' "$name"
done
