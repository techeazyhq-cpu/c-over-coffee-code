# C, Over Coffee: example code

The example programs from the book *C, Over Coffee*, a friendly guide to the C language written as a conversation between two friends at a coffee shop.

Each folder holds the code for one chapter, for example `chapter-15/` for the chapter on pointers. The `first-hour/` folder goes with the opening part of the book, "Your first hour". The book text is not part of this repository.

## Answers to the exercises

`C-Over-Coffee-Answers.pdf` holds the answers to the exercises of all 52 chapters. The code for the "Build it" exercises is in `solutions/chapter-NN/`. Try an exercise yourself first, then compare.

## What you need

A Linux system (or WSL on Windows) with GCC. On Ubuntu or Debian:

```
sudo apt install build-essential gdb valgrind
```

## How to use it

```
cd chapter-01
gcc -Wall -Wextra -o hello hello.c
./hello
```

Some programs are broken on purpose, to show a bug or a compiler message from the chapter. Chapters with several files (for example chapter 41) have their own `Makefile`.

## Licence

MIT. See the LICENSE file.
