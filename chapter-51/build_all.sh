#!/bin/sh
# Compiles the examples of Chapter 51 as shown in the chapter.
# Needs GCC and GDB. Build in a scratch folder, not in the chapter folder.
set -e
W="-std=c11 -Wall -Wextra"
for p in bill guest_list watch_label stock_run runaway inspect menu_board \
         bill_fixed guest_list_fixed watch_label_fixed runaway_fixed \
         menu_board_fixed; do
  gcc $W -g -O0 -o $p $p.c
done
gcc $W -O0 -o bill_nodebug bill.c
gcc $W -g -O2 -o bill_o2 bill.c
gcc $W -g -Og -o bill_og bill.c
gcc $W -g -O2 -o guest_list_o2 guest_list.c
echo "all examples built"
