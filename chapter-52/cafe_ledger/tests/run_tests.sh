#!/bin/sh
# usage: sh tests/run_tests.sh ./cafe_ledger
program=$1
failures=0
menu=data/menu.txt
sales=data/sales.txt

# check NAME WANTED_EXIT WANTED_TEXT ARGUMENTS...
check() {
    name=$1; wanted_exit=$2; wanted_text=$3; shift 3
    output=$("$program" "$@" 2>&1)
    exit_code=$?
    if [ "$exit_code" -eq "$wanted_exit" ] &&
       printf '%s\n' "$output" | grep -qF -- "$wanted_text"; then
        echo "PASS  $name"
    else
        echo "FAIL  $name (exit $exit_code, wanted $wanted_exit)"
        failures=$((failures + 1))
    fi
}

best="croissant               12     45.60"
check "best seller first"   4 "$best" $menu $sales
total="TOTAL (all items)             128.80"
check "total counts all"    4 "$total" $menu $sales --top 1
check "unknown item"        4 'data/sales.txt:9: skipped: "tea 2"' $menu $sales
check "no arguments"        1 "usage:"
check "--top needs number"  1 "usage:" $menu $sales --top
check "--top 0 refused"     1 "usage:" $menu $sales --top 0
check "missing menu file"   2 "cannot open the menu file" nothing.txt $sales
check "duplicate item"      2 "(line 2)" tests/menu_duplicate.txt $sales
check "empty menu"          2 "has no items" tests/menu_empty.txt $sales
check "negative price"      2 "(line 1)" tests/menu_negative.txt $sales
check "missing sales file"  3 "cannot read the sales" $menu nothing.txt
none="0 sales lines counted, 0 skipped"
check "empty sales file"    0 "$none" $menu tests/sales_empty.txt
check "very long line"      4 "(line too long)" $menu tests/sales_long_line.txt

if [ "$failures" -eq 0 ]; then
    echo "all tests passed"
else
    echo "$failures test(s) failed"
    exit 1
fi
