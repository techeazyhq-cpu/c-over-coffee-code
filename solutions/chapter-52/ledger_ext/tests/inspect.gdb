set pagination off
break report_print
run
print count
print *lines@count
print *lines[0].item
print lines[0].item->name
print top
backtrace
