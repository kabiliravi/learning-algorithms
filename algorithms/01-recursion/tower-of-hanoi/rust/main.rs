// Tower of Hanoi (Erickson, Algorithms, Section 1.3).
// Usage: rustc main.rs && ./main [N]   -- prints the moves for N disks (default 3).
use std::env;

fn hanoi(n: u32, src: char, dst: char, tmp: char, moves: &mut Vec<(u32, char, char)>) {
    if n > 0 {
        hanoi(n - 1, src, tmp, dst, moves); // move the n-1 smaller disks out of the way
        moves.push((n, src, dst)); // move the largest disk
        hanoi(n - 1, tmp, dst, src, moves); // move the smaller disks back on top
    }
}

fn main() {
    let n: u32 = env::args().nth(1).map(|s| s.parse().unwrap()).unwrap_or(3);
    let mut moves = Vec::new();
    hanoi(n, 'A', 'C', 'B', &mut moves);
    println!("Tower of Hanoi with {} disks: {} moves", n, moves.len());
    for &(disk, src, dst) in moves.iter().take(32) {
        println!("  move disk {} from {} to {}", disk, src, dst);
    }
    if moves.len() > 32 {
        println!("  ...");
    }
    for k in 1..=10 {
        let mut m = Vec::new();
        hanoi(k, 'A', 'C', 'B', &mut m);
        println!("T({}) = {} = 2^{} - 1", k, m.len(), k);
    }
}
