# Chapter 39 solutions

- `bank_extended/` is the chapter's `bank/` project with the changes of exercises 15 to 20, 26, 27 and 28:
  `bank_transfer` (src/transfer.c), the fee (src/fee.c), the frozen flag and `BANK_ERR_FROZEN`,
  `bank_rename`, `bank_history_count`, and the two compare functions (src/compare.c).
  Run `sh build.sh` (build, tests, demo). For the sanitizers:
  `EXTRA_FLAGS="-g -fsanitize=address,undefined" EXTRA_LINK="-fsanitize=address,undefined" sh build.sh`.
  `sh package.sh` makes `bank-1.0/` with the public headers and the library only.
- `shop/` is exercise 21 (an opaque `shop_cart_t` that uses `bank.h`).
- `tools/` is exercises 23 to 25 (`colors`, `counter`, and `libtools.a`).
- `mistakes/` is exercise 22 (a header with a function body and no guard).

Note: the chapter's `bank/` folder is not in the public code repository at the time of writing.
The base copy used here came from the chapter-39 review folder.
