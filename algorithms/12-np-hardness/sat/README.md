# Satisfiability (SAT) and Brute Force

> Erickson, *Algorithms*, Chapter 12 §12.5 "Reductions and SAT" and §12.6 "3SAT (from CircuitSAT)"

## Problem

Given a boolean formula $\Phi$ in **conjunctive normal form** (an AND of
clauses, each an OR of literals $x_i$ or $\overline{x_i}$), is there an
assignment of true/false values to the variables that makes $\Phi$ true?

$$
\Phi = (x_1 \lor \overline{x_2} \lor x_3)\land(\overline{x_1}\lor x_2)\land(x_2\lor x_3\lor\overline{x_4})\land(\overline{x_3}\lor\overline{x_1})\land(x_4\lor\overline{x_2})
$$

## SAT is in NP

A satisfying assignment is a **certificate**: given one, you can check it in
time linear in the size of $\Phi$. No known algorithm decides SAT
significantly faster than trying all

$$
2^n \text{ assignments, in } O(2^n \cdot |\Phi|) \text{ time.}
$$

## The Cook-Levin theorem and CircuitSAT

**CircuitSAT** asks whether a boolean circuit built from AND, OR, and NOT
gates has an input that makes its output true. The **Cook-Levin theorem**
says that CircuitSAT is NP-hard: any polynomial-time verifier for an NP
problem can be compiled into a polynomial-size circuit.

- **CircuitSAT $\le_P$ SAT (Tseitin's transformation).** Introduce one
  variable $y_g$ per gate and add a few clauses that force $y_g$ to equal the
  gate's output. For example, $y = a\land b$ becomes
  $(y\lor\overline a\lor\overline b)\land(\overline y\lor a)\land(\overline y\lor b)$.
  The formula has $O(\text{size of circuit})$ clauses and is satisfiable if
  and only if the circuit is.
- **SAT $\le_P$ 3SAT.** Split each long clause with fresh variables:
  $(\ell_1\lor\ell_2\lor\ell_3\lor\ell_4) \mapsto (\ell_1\lor\ell_2\lor z)\land(\overline z\lor\ell_3\lor\ell_4)$.
  Shorter clauses can be padded.

So SAT and 3SAT are NP-complete.

## Run it

The program counts the satisfying assignments of each formula and prints the
first one in lexicographic order, with $x_1$ as the high bit. The second
formula contains all four clauses over two variables, which rules out every
assignment, so it is unsatisfiable.

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main` |
| Java | `java java/Main.java` |
| Rust | `rustc -O -o main rust/main.rs && ./main` |
| Go | `go run go/main.go` |
| Python | `python python/main.py` |
| JavaScript | `node javascript/main.js` |
