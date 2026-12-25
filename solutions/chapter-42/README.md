# Chapter 42 solutions

Build every program with `-std=c11 -Wall -Wextra -Wpedantic`. Run the chapter's own files from the public repository's `chapter-42/` folder.

- `menu_ext/`: the chapter's menu loader with the Part 2 additions (exercises 26 to 32, 36, 37 and 38). `make test`, `make oom`.
- `fault_fopen/`: a `--wrap=fopen` fault injector (exercise 25).
- `retry_eintr/`: `read_retry` and a test with `alarm` (exercise 33).
- `copy_verified/`: copy with a size check (exercise 34).
- `copy_with_log/`: four resources, one `goto cleanup`, and failure injection at each step (exercise 39).
- `copy_nested_log.c`, `copy_goto_log.c`: the log file added to the nested and goto copy (exercise 16).
- `count_alloc.c`, `test_menu_oom_path.c`: helpers for exercises 22 and 23.
