# Scheduling Classes (Interval Scheduling) (Java)

Java implementation of [Scheduling Classes (Interval Scheduling)](../README.md). The concept README explains the algorithm, its correctness, and its analysis.

## Build and run

From this folder:

```sh
java Main.java 1 4 3 5 5 7
```

Needs JDK 11+ (runs the single source file directly, no separate `javac` step).

## Check

With no arguments, the program runs its built-in samples. All six language versions are written to print identical output, so you can check this one against another, for example `diff <(python ../python/main.py) <(java Main.java)`.
