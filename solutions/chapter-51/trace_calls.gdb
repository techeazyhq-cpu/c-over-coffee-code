# Exercise 37: trace every call of add_tax in ./bill without stopping.
# Run: gdb -q -batch -x trace_calls.gdb ./bill
set pagination off
break add_tax
commands
  silent
  printf "add_tax called with amount = %d\n", amount
  continue
end
run
