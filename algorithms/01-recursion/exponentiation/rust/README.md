# Exponentiation (Repeated Squaring) (Rust)

Rust implementation of [Exponentiation (Repeated Squaring)](../README.md). The concept README explains the algorithm, its correctness, and its analysis.

## Build and run

From this folder:

```sh
rustc -O -o main main.rs && ./main 3 13
```

Needs a Rust toolchain (`rustc`); no Cargo project or external crates are required.

## Check

With no arguments, the program runs its built-in samples. All six language versions are written to print identical output, so you can check this one against another, for example `diff <(python ../python/main.py) <(./main)`.
