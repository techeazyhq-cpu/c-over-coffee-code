# Stop before the symptom: look at the result of find_name, not at the print.
set pagination off
break 24
run
print index
print table_numbers
print &table_numbers[index]
print &table_numbers[0]
print table_numbers[index]
