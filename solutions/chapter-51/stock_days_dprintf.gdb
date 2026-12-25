# The same with dprintf: one line, no commands block.
set pagination off
dprintf 18, "day %2d  stock %3d\n", day, stock
run
