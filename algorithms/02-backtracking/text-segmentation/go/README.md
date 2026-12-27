# Text Segmentation (Interpunctio Verborum), Backtracking (Go)

Go implementation of [Text Segmentation (Interpunctio Verborum), Backtracking](../README.md). The concept README explains the algorithm, its correctness, and its analysis.

## Build and run

From this folder:

```sh
go run main.go heartsatspin
```

Needs Go 1.17+; standard library only.

## Check

With no arguments, the program runs its built-in samples. All six language versions are written to print identical output, so you can check this one against another, for example `diff <(python ../python/main.py) <(go run main.go)`.
