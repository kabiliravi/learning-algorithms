// Game trees: evaluate tic-tac-toe positions by exhaustive backtracking (minimax)
// (Erickson, Algorithms, Section 2.2).
// Usage: node main.js [BOARD PLAYER]   -- BOARD is 9 chars of X, O or '.', PLAYER is X or O.

const LINES = [[0, 1, 2], [3, 4, 5], [6, 7, 8], [0, 3, 6], [1, 4, 7], [2, 5, 8], [0, 4, 8], [2, 4, 6]];
let nodes = 0;

function winner(b) {
  for (const [x, y, z] of LINES) if (b[x] !== "." && b[x] === b[y] && b[y] === b[z]) return b[x];
  return "";
}

// Value for X: +1 X wins, 0 draw, -1 O wins (perfect play).
function play(b, turn) {
  nodes++;
  const w = winner(b);
  if (w) return w === "X" ? 1 : -1;
  if (!b.includes(".")) return 0;
  let best = turn === "X" ? -2 : 2;
  for (let i = 0; i < 9; i++) {
    if (b[i] === ".") {
      b[i] = turn;
      const v = play(b, turn === "X" ? "O" : "X");
      b[i] = ".";
      best = turn === "X" ? Math.max(best, v) : Math.min(best, v);
    }
  }
  return best;
}

function solve(board, turn) {
  const b = [...board];
  if (winner(b) || !b.includes(".")) return [play(b, turn), -1];
  nodes++;
  let best = null, move = -1;
  for (let i = 0; i < 9; i++) {
    if (b[i] === ".") {
      b[i] = turn;
      const v = play(b, turn === "X" ? "O" : "X");
      b[i] = ".";
      if (best === null || (turn === "X" && v > best) || (turn === "O" && v < best)) { best = v; move = i; }
    }
  }
  return [best, move];
}

console.log("Tic-tac-toe game tree (board cells 0..8, row by row)");
const args = process.argv.slice(2);
const cases = args.length === 2 ? [[args[0], args[1]]]
  : [[".........", "X"], ["X...O....", "X"], ["XX.OO....", "X"], ["XX.OO....", "O"], ["XOXOXOOXO", "X"]];
const names = { 1: "X wins", 0: "draw", "-1": "O wins" };
for (const [board, turn] of cases) {
  nodes = 0;
  const [v, m] = solve(board, turn);
  console.log(`${board} ${turn} to move: ${names[v]}, best move ${m}, ${nodes} positions searched`);
}
