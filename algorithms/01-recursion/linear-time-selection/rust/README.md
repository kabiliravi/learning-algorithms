# Linear-Time Selection (Median of Medians) (Rust)

Rust implementation of [Linear-Time Selection (Median of Medians)](../README.md). The concept README explains the algorithm, its correctness, and its analysis.

## Build and run

From this folder:

```sh
rustc -O -o main main.rs && ./main 3 9 1 8 2 7
```

Needs a Rust toolchain (`rustc`); no Cargo project or external crates are required.

## Check

With no arguments, the program runs its built-in samples. All six language versions are written to print identical output, so you can check this one against another, for example `diff <(python ../python/main.py) <(./main)`.
