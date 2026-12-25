# What a friend can type to find the bug in sum_digits.c
set pagination off
break digit_sum if number < 0
run
info args
next
next
next
print rest
print rest > 0
finish
