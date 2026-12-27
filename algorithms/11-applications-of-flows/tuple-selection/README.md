# Tuple Selection: Exam Scheduling

> Erickson, *Algorithms*, Chapter 11 §11.4 "Tuple Selection", including "Exam Scheduling"

## Problem

Choose a set of **tuples**, here (class, room, time slot, proctor), so that
each class appears in at most one tuple and every resource constraint holds:

- a class fits only in a room with at least as many seats as it has
  students;
- each room hosts at most one exam per time slot;
- each proctor works at most one exam per slot, only in the slots when they
  are available, and at most $\mathrm{LOAD}$ exams in total.

Maximize the number of classes scheduled.

## Reduction: a layered network

Each layer of the network stands for one coordinate of the tuple, and each
edge capacity stands for one constraint:

$$
s \xrightarrow{1} \text{class } i
\xrightarrow{1\,[\text{fits}]} \text{room } j
\xrightarrow{1} (j,\text{slot } k)
\xrightarrow{1\,[q\text{ free at }k]} (q,k)
\xrightarrow{1} \text{proctor } q
\xrightarrow{\mathrm{LOAD}} t .
$$

An integral flow decomposes into $s\leadsto t$ paths, and each path *is* one
tuple. The capacity-$1$ edges $(j,k)$ and $(q,k)\to q$ enforce "one exam per
room per slot" and "one exam per proctor per slot". The proctor layer is
duplicated per slot because a single "slot" node shared by all rooms would
let flow paths mix rooms and proctors from different slots.

The general pattern, which the book calls *tuple selection*, is to build one
layer per coordinate of the tuple and to express each constraint as a
capacity.

## Analysis

The network has $O(C + RS + PS)$ vertices and $O(CR + RSP + PS)$ edges, where
$C$, $R$, $S$, and $P$ count the classes, rooms, slots, and proctors. The flow
value is at most $C$, so Ford-Fulkerson performs at most $C$ augmentations.

## Run it

All four classes are scheduled. The 60-student class must use the 70-seat
room, and proctor 1, the only one available in both slots, proctors two
exams, which is exactly the load limit.

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main` |
| Java | `java java/Main.java` |
| Rust | `rustc -O -o main rust/main.rs && ./main` |
| Go | `go run go/main.go` |
| Python | `python python/main.py` |
| JavaScript | `node javascript/main.js` |
