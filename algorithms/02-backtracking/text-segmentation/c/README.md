# Text Segmentation (Interpunctio Verborum), Backtracking (C)

C implementation of [Text Segmentation (Interpunctio Verborum), Backtracking](../README.md). The concept README explains the algorithm, its correctness, and its analysis.

## Build and run

From this folder:

```sh
gcc -O2 -o main main.c && ./main heartsatspin
```

Needs a C99 compiler (gcc or clang). On Windows use MinGW-w64, WSL, or MSVC (`cl /O2 main.c`).

## Check

With no arguments, the program runs its built-in samples. All six language versions are written to print identical output, so you can check this one against another, for example `diff <(python ../python/main.py) <(./main)`.
