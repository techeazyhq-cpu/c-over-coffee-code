# A watchpoint on the variable shows who changed it, and where.
set pagination off
break main
run
watch cups_left
continue
continue
bt 1
print cups_left
