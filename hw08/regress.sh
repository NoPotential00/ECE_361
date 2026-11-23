#!/bin/sh
set -eu
check() {
    input=$1 expected=$2 wanted=$3
    status=0
    actual=$(printf '%s' "$input" | ./treestats) || status=$?
    if [ "$actual" != "$expected" ] || [ "$status" -ne "$wanted" ]; then
        printf 'FAIL treestats: %s (status %s)\n' "$actual" "$status"
        exit 1
    fi
    printf 'PASS treestats: %s\n' "$expected"
}
check '27 14 35 10 19 31 42' 'n 7, height 3' 0
check '' 'empty tree' 0
check '1 2 3 4 x' 'not a number after 4 values' 1
