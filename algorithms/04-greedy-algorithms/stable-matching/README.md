# Stable Matching (Gale-Shapley)

> Erickson, *Algorithms*, Chapter 4 §4.5 "Stable Matching": Some Bad Ideas, The Boston Pool and Gale-Shapley Algorithms, Running Time, Correctness, Optimality!

## Problem

There are $n$ doctors and $n$ hospitals. Every doctor ranks all the hospitals,
and every hospital ranks all the doctors. A perfect matching is
**unstable** if some doctor $\alpha$ and hospital $B$ that are *not* matched
to each other both prefer each other to their assigned partners. Such a pair
would leave the matching on their own. Find a **stable** matching, one with
no such pair.

## How it works

Before the matching algorithm of 1962, U.S. medical residency matching was run
by the "Boston Pool" algorithm, which Gale and Shapley later rediscovered
independently:

```text
GALESHAPLEY:
  while some doctor α is unmatched
      α offers to the highest-ranked hospital B that has not yet rejected α
      if B is unmatched:                     B tentatively accepts α
      else if B prefers α to its current α': B accepts α and rejects α'
      else:                                  B rejects α
```

Hospitals only ever *trade up*, while each doctor's offers move *down* that
doctor's list. Which free doctor proposes next does not matter. These
programs always choose the free doctor with the lowest index.

## Analysis

Each doctor proposes to each hospital at most once, so the algorithm makes at
most $n^2$ proposals:

| Measure | Bound |
| --- | --- |
| Time | $O(n^2)$, given an $O(1)$ rank lookup $rank[B][\alpha]$ |
| Space | $O(n^2)$ for the preferences |

## Correctness

- **Everyone ends up matched.** Once a hospital receives an offer, it stays
  matched. If some doctor were rejected by all $n$ hospitals, all $n$
  hospitals would be matched to other doctors, which is impossible because
  there are only $n-1$ other doctors.
- **The matching is stable.** Suppose $\alpha$ prefers $B$ to $\alpha$'s final
  partner. Then $\alpha$ proposed to $B$ earlier and was rejected, either
  immediately or later. At that moment $B$ held a doctor it preferred, and
  $B$ only trades up afterward. So $B$ does *not* prefer $\alpha$ to its final
  partner, and the pair is not unstable.

## Optimality

Call a hospital *feasible* for a doctor if some stable matching pairs them.
Gale-Shapley gives every proposer its **best** feasible partner, and every
receiver its **worst** feasible partner, simultaneously. The 3×3 sample shows
this: the doctor-proposing run gives every doctor its first choice, while the
hospital-proposing run gives every hospital its first choice.

## Run it

The program runs two built-in instances, a 4×4 one and a 3×3 one. Each runs
twice, once with doctors proposing and once with hospitals proposing, and each
result is checked for stability.

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main` |
| Java | `java java/Main.java` |
| Rust | `rustc -O -o main rust/main.rs && ./main` |
| Go | `go run go/main.go` |
| Python | `python python/main.py` |
| JavaScript | `node javascript/main.js` |
