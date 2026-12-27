# Scheduling Classes (Interval Scheduling) (Go)

Go implementation of [Scheduling Classes (Interval Scheduling)](../README.md). The concept README explains the algorithm, its correctness, and its analysis.

## Build and run

From this folder:

```sh
go run main.go 1 4 3 5 5 7
```

Needs Go 1.17+; standard library only.

## Check

With no arguments, the program runs its built-in samples. All six language versions are written to print identical output, so you can check this one against another, for example `diff <(python ../python/main.py) <(go run main.go)`.
