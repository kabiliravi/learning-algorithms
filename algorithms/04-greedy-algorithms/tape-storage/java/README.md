# Storing Files on Tape (Java)

Java implementation of [Storing Files on Tape](../README.md). The concept README explains the algorithm, its correctness, and its analysis.

## Build and run

From this folder:

```sh
java Main.java 8 9 3 1 5 4
```

Needs JDK 11+ (runs the single source file directly, no separate `javac` step).

## Check

With no arguments, the program runs its built-in samples. All six language versions are written to print identical output, so you can check this one against another, for example `diff <(python ../python/main.py) <(java Main.java)`.
