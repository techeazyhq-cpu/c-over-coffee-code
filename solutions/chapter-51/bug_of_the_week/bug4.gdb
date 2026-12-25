# Evaluate both versions of the division inside GDB.
set pagination off
break 13
run
print total
print total / 4
print (double)total / 4
print sizeof(total / 4)
