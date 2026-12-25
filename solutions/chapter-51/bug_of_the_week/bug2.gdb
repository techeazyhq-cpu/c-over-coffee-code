# Stop in the function and read the leftover value before the first loop round.
set pagination off
break sum_sales
run
print total
next
next
print total
print sales[0]
info locals
