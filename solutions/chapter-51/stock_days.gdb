# Exercise 38: print day and stock on every day of stock_run (line 18 is the
# subtraction, so the stock shown is the value BEFORE that day's sales).
# Run: gdb -q -batch -x stock_days.gdb ./stock_run
set pagination off
break 18
commands
  silent
  printf "day %2d  stock %3d\n", day, stock
  continue
end
run
