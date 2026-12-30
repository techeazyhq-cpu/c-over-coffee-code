#!/bin/sh
# Compiles every example exactly as shown in the chapter.
set -e
F="-std=c11 -Wall -Wextra -Wpedantic -O2 -pthread"
for p in hello_threads arg_shared_address arg_ok where_things_live counter_plain counter_mutex counter_atomic counter_bench till_transfer wait_styles order_queue closing_flag publish thread_local_demo false_sharing parallel_collatz pthread_error race_with_delay; do
  gcc $F -o $p $p.c
done
gcc -std=c11 -Wall -Wextra -Wpedantic -O2 -o c11_threads c11_threads.c
gcc $F -DPLAIN_FLAG -o closing_plain closing_flag.c
for level in 0 1 2; do gcc -std=c11 -Wall -Wextra -Wpedantic -O$level -pthread -o counter_o$level counter_plain.c; done
gcc -std=c11 -O1 -g -pthread -fsanitize=thread -o counter_tsan counter_plain.c
gcc -std=c11 -O1 -g -pthread -fsanitize=thread -o till_tsan till_transfer.c
gcc -std=c11 -O1 -g -pthread -fsanitize=thread -o oq_tsan order_queue.c
gcc -std=c11 -O1 -g -pthread -fsanitize=address,undefined -o oq_asan order_queue.c
