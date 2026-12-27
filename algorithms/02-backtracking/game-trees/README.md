# Game Trees

> Erickson, *Algorithms*, Chapter 2 §2.2 "Game Trees"

## Problem

Two players take turns in a game with perfect information, such as
tic-tac-toe, checkers, or chess. Given a position, decide whether the player to
move can force a win, assuming both players play perfectly. The programs use
tic-tac-toe as the example.

## How it works

Every position is a node of the **game tree**, and its children are the
positions reachable in one move. Leaves are finished games. A position is
*good* for the player to move if **some** move leads to a position that is bad
for the opponent, and *bad* if **every** move leads to a position that is good
for the opponent:

```text
PLAYANYGAME(X, player):
  if X is a winning position for player   return GOOD
  if X is a losing position for player    return BAD
  for each legal move X -> Y
      if PLAYANYGAME(Y, other player) = BAD
          return GOOD          (moving to Y forces a win)
  return BAD                   (every move helps the opponent)
```

With a draw as a third outcome this becomes **minimax**. Score each position
for X as $+1$ for a win, $0$ for a draw, and $-1$ for a loss. X *maximizes* the
score and O *minimizes* it:

$$
\operatorname{val}(X) =
\begin{cases}
\text{score}(X) & X \text{ terminal}\\
\max_{Y \in \text{moves}(X)} \operatorname{val}(Y) & \text{X to move}\\
\min_{Y \in \text{moves}(X)} \operatorname{val}(Y) & \text{O to move}
\end{cases}
$$

## Analysis

The algorithm visits every node of the game tree. Tic-tac-toe has at most
$9! = 362{,}880$ move sequences. Counting all prefixes, the program visits
exactly $549{,}946$ positions from the empty board, and finds that tic-tac-toe
is a **draw**. For chess the tree is astronomically large, about $10^{120}$
nodes, so real engines cut the search off at a fixed depth and fall back on
heuristics and pruning such as alpha-beta.

| Measure | Bound |
| --- | --- |
| Time | $O(\text{size of the game tree})$, at most $O(b^d)$ for branching factor $b$ and depth $d$ |
| Space | $O(d)$ recursion depth |

## Run it

The arguments are a 9-character board (cells 0 to 8, row by row, `.` for empty)
and the player to move. For example, `XX.OO.... X` asks what X should play;
the answer is cell 2, which wins at once.

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main XX.OO.... X` |
| Java | `java java/Main.java XX.OO.... X` |
| Rust | `rustc -O -o main rust/main.rs && ./main XX.OO.... X` |
| Go | `go run go/main.go XX.OO.... X` |
| Python | `python python/main.py XX.OO.... X` |
| JavaScript | `node javascript/main.js XX.OO.... X` |
