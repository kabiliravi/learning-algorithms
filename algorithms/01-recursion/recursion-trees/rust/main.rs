// Recursion trees: evaluate T(n) = a T(n/2) + n^c exactly and compare level sums
// with the closed form (Erickson, Algorithms, Section 1.7).
// Usage: rustc main.rs && ./main [K]   -- also checks n = 2^0 .. 2^K (default 20).
use std::env;

/// Direct recursive evaluation with T(1) = 1.
fn t(a: i64, c: u32, n: i64) -> i64 {
    if n == 1 { 1 } else { a * t(a, c, n / 2) + n.pow(c) }
}

/// Work at each depth of the recursion tree.
fn level_sums(a: i64, c: u32, n: i64) -> Vec<i64> {
    let mut sums = Vec::new();
    let (mut nodes, mut size) = (1i64, n);
    while size > 1 {
        sums.push(nodes * size.pow(c)); // a^d nodes, each doing (n/2^d)^c work
        nodes *= a;
        size /= 2;
    }
    sums.push(nodes); // a^L leaves, each T(1) = 1
    sums
}

fn main() {
    let kmax: u32 = env::args().nth(1).map(|s| s.parse().unwrap()).unwrap_or(20);
    let recs: Vec<(i64, u32, &str, fn(i64, u32) -> i64)> = vec![
        (2, 1, "T(n) = 2 T(n/2) + n    equal levels      -> Theta(n log n)", |n, k| n * k as i64 + n),
        (1, 1, "T(n) = 1 T(n/2) + n    decreasing levels -> Theta(n)", |n, _| 2 * n - 1),
        (2, 2, "T(n) = 2 T(n/2) + n^2  decreasing levels -> Theta(n^2)", |n, _| 2 * n * n - n),
        (4, 1, "T(n) = 4 T(n/2) + n    increasing levels -> Theta(n^2)", |n, _| 2 * n * n - n),
        (3, 1, "T(n) = 3 T(n/2) + n    increasing levels -> Theta(n^lg 3)", |n, k| 3 * 3i64.pow(k) - 2 * n),
    ];
    println!("Recursion trees, T(1) = 1, n a power of 2");
    for (a, c, desc, closed) in recs {
        println!("{}", desc);
        let sums = level_sums(a, c, 16);
        let parts: Vec<String> = sums.iter().map(|s| s.to_string()).collect();
        println!("  level sums for n = 16: {} (total {})", parts.join(" "), sums.iter().sum::<i64>());
        let ok = (0..=kmax).all(|k| t(a, c, 1i64 << k) == closed(1i64 << k, k));
        println!("  T(16) = {}; closed form matches for n = 2^0..2^{}: {}", t(a, c, 16), kmax, if ok { "yes" } else { "no" });
    }
}
