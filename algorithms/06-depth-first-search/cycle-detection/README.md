# Detecting Cycles

> Erickson, *Algorithms*, Chapter 6 §6.2 "Detecting Cycles"

## Problem

Decide whether a directed graph $G$ contains a directed cycle, which is the
same as asking whether $G$ is a **DAG**. If it has a cycle, print one.

## How it works

A directed graph has a cycle **if and only if** a depth-first search of it
finds a **back edge**: an edge $v\to w$ where $w$ is still *active*, meaning
it is on the current recursion stack. (See
[preorder and postorder](../preorder-postorder/) for edge classification.)

```text
ISACYCLIC(G):                       ISACYCLICDFS(v):
  for all vertices v                  v.status <- ACTIVE
      v.status <- NEW                 for each edge v->w
  for all vertices v                      if w.status = ACTIVE
      if v.status = NEW                       return FALSE        (back edge)
          if ISACYCLICDFS(v) = FALSE      else if w.status = NEW
              return FALSE                    if ISACYCLICDFS(w) = FALSE
  return TRUE                                     return FALSE
                                      v.status <- FINISHED
                                      return TRUE
```

To *print* the cycle, follow the parent pointers from $v$ back to $w$. They
spell the tree path $w \leadsto v$, and the back edge $v\to w$ closes it.

## Correctness

- If DFS finds a back edge $v\to w$, then $w$ is an ancestor of $v$, so the
  tree path $w\leadsto v$ followed by the edge $v\to w$ is a cycle.
- Conversely, suppose $G$ has a cycle, and let $w$ be the first vertex on it
  that DFS marks. Every other vertex of the cycle is reachable from $w$, so
  each one becomes a descendant of $w$. That includes the vertex $v$ just
  before $w$ on the cycle, and so $v\to w$ is a back edge.

A self-loop $v\to v$ is the shortest possible cycle. The third sample graph
contains one.

## Analysis

| Measure | Bound |
| --- | --- |
| Time | $O(V+E)$ |
| Space | $O(V)$ |

## Run it

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main` |
| Java | `java java/Main.java` |
| Rust | `rustc -O -o main rust/main.rs && ./main` |
| Go | `go run go/main.go` |
| Python | `python python/main.py` |
| JavaScript | `node javascript/main.js` |
