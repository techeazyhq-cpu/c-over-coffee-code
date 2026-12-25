# Finds the extra loop round: stop when day reaches count.
set pagination off
break 10 if day == count
run
print day
print count
print cups[day]
print *cups@count
bt 1
