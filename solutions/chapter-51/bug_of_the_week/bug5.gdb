# Where does the pointer point, and what is stored there now?
set pagination off
break 27
run
print saved_counter
print *saved_counter
print $rsp
x/s saved_counter
info frame
