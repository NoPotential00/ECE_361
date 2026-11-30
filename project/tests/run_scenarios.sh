#!/bin/sh
set -u
fail=0
for name in normal queue thresholds fault unexpected midnight report; do
    actual=$(mktemp) || exit 1
    if [ "$name" = report ]; then ./kiln "scenarios/$name.txt" --report > "$actual"; else ./kiln "scenarios/$name.txt" > "$actual"; fi
    if [ $? -ne 0 ] || ! diff -u "scenarios/$name.expected" "$actual"; then
        echo "FAIL scenario $name"; fail=$((fail + 1))
    else echo "PASS scenario $name"; fi
    rm -f "$actual"
done
exit "$fail"
