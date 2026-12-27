// Optimal binary search trees by backtracking (Erickson, Algorithms, Section 2.8).
// Usage: rustc main.rs && ./main [F1 F2 ...]   -- access frequencies of keys 1..n in sorted order.
use std::env;

/// Minimum total cost sum f[x] * depth(x) of a BST on the keys f[i..k] (k exclusive).
fn opt_cost(f: &[i64], i: usize, k: usize, calls: &mut u64) -> i64 {
    *calls += 1;
    if i >= k {
        return 0;
    }
    let total: i64 = f[i..k].iter().sum(); // every key is one level deeper than the root
    let mut best = i64::MAX;
    for r in i..k {
        let c = opt_cost(f, i, r, calls) + opt_cost(f, r + 1, k, calls);
        best = best.min(c);
    }
    total + best
}

fn main() {
    println!("Optimal binary search tree (backtracking)");
    let args: Vec<i64> = env::args().skip(1).map(|s| s.parse().unwrap()).collect();
    let samples: Vec<Vec<i64>> = if !args.is_empty() {
        vec![args]
    } else {
        vec![vec![5, 2, 8, 1, 4, 9, 3], vec![1, 1, 1, 1, 1, 1, 1], vec![3, 1, 4, 1, 5, 9, 2, 6, 5, 3], vec![10]]
    };
    for f in &samples {
        let mut calls = 0;
        let c = opt_cost(f, 0, f.len(), &mut calls);
        println!("frequencies {:?}: optimal cost {} ({} calls)", f, c, calls);
    }
}
