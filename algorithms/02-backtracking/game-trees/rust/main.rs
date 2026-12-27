// Game trees: evaluate tic-tac-toe positions by exhaustive backtracking (minimax)
// (Erickson, Algorithms, Section 2.2).
// Usage: rustc main.rs && ./main [BOARD PLAYER]   -- BOARD is 9 chars of X, O or '.', PLAYER is X or O.
use std::env;

const LINES: [[usize; 3]; 8] = [[0, 1, 2], [3, 4, 5], [6, 7, 8], [0, 3, 6], [1, 4, 7], [2, 5, 8], [0, 4, 8], [2, 4, 6]];

fn winner(b: &[u8]) -> u8 {
    for l in LINES.iter() {
        if b[l[0]] != b'.' && b[l[0]] == b[l[1]] && b[l[1]] == b[l[2]] {
            return b[l[0]];
        }
    }
    0
}

fn other(t: u8) -> u8 {
    if t == b'X' { b'O' } else { b'X' }
}

/// Value for X: +1 X wins, 0 draw, -1 O wins (perfect play).
fn play(b: &mut [u8], turn: u8, nodes: &mut u64) -> i32 {
    *nodes += 1;
    let w = winner(b);
    if w != 0 {
        return if w == b'X' { 1 } else { -1 };
    }
    if !b.contains(&b'.') {
        return 0;
    }
    let mut best = if turn == b'X' { -2 } else { 2 };
    for i in 0..9 {
        if b[i] == b'.' {
            b[i] = turn;
            let v = play(b, other(turn), nodes);
            b[i] = b'.';
            best = if turn == b'X' { best.max(v) } else { best.min(v) };
        }
    }
    best
}

fn solve(board: &str, turn: u8, nodes: &mut u64) -> (i32, i32) {
    let mut b: Vec<u8> = board.bytes().collect();
    if winner(&b) != 0 || !b.contains(&b'.') {
        return (play(&mut b, turn, nodes), -1);
    }
    *nodes += 1;
    let (mut best, mut mv) = (0, -1);
    for i in 0..9 {
        if b[i] == b'.' {
            b[i] = turn;
            let v = play(&mut b, other(turn), nodes);
            b[i] = b'.';
            if mv == -1 || (turn == b'X' && v > best) || (turn == b'O' && v < best) {
                best = v;
                mv = i as i32;
            }
        }
    }
    (best, mv)
}

fn main() {
    println!("Tic-tac-toe game tree (board cells 0..8, row by row)");
    let args: Vec<String> = env::args().skip(1).collect();
    let cases: Vec<(String, String)> = if args.len() == 2 {
        vec![(args[0].clone(), args[1].clone())]
    } else {
        [(".........", "X"), ("X...O....", "X"), ("XX.OO....", "X"), ("XX.OO....", "O"), ("XOXOXOOXO", "X")]
            .iter().map(|(a, b)| (a.to_string(), b.to_string())).collect()
    };
    for (board, turn) in &cases {
        let mut nodes = 0;
        let (v, m) = solve(board, turn.as_bytes()[0], &mut nodes);
        let name = match v { 1 => "X wins", 0 => "draw", _ => "O wins" };
        println!("{} {} to move: {}, best move {}, {} positions searched", board, turn, name, m, nodes);
    }
}
