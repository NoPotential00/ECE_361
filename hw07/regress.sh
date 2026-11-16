#!/bin/sh
# Compare both the output bytes and status for every fixture.
set -eu
cd "$(dirname "$0")"
actual=$(mktemp)
trap 'rm -f "$actual"' EXIT HUP INT TERM
failed=0
count=0
for input in inputs/*.txt; do
    name=$(basename "$input" .txt)
    status=0
    ./balance < "$input" > "$actual" || status=$?
    expected_status=$(cat "expected/$name.status")
    count=$((count + 1))
    if diff -u "expected/$name.out" "$actual" && [ "$status" -eq "$expected_status" ]; then
        echo "PASS $name"
    else
        echo "FAIL $name (status $status, expected $expected_status)"
        failed=$((failed + 1))
    fi
done
echo "$count regression tests, $failed failed"
[ "$failed" -eq 0 ]
