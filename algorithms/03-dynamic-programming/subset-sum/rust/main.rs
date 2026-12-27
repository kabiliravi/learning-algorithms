// Subset Sum by dynamic programming, O(nT) time (Erickson, Algorithms, Section 3.8).
// Usage: rustc main.rs && ./main T X1 X2 ...
use std::env;

/// ss[i][s] is true iff some subset of x[i..] sums to s. Returns one subset or None.
fn subset_sum(x: &[usize], t: usize) -> Option<Vec<usize>> {
    let n = x.len();
    let mut ss = vec![vec![false; t + 1]; n + 1];
    ss[n][0] = true;
    for i in (0..n).rev() {
        // row i depends only on row i+1
        for s in 0..=t {
            ss[i][s] = ss[i + 1][s] || (s >= x[i] && ss[i + 1][s - x[i]]);
        }
    }
    if !ss[0][t] {
        return None;
    }
    let mut subset = Vec::new();
    let mut s = t;
    for i in 0..n {
        // reconstruct, preferring to include x[i]
        if s >= x[i] && ss[i + 1][s - x[i]] {
            subset.push(x[i]);
            s -= x[i];
        }
    }
    Some(subset)
}

fn main() {
    println!("Subset sum (dynamic programming)");
    let args: Vec<usize> = env::args().skip(1).map(|s| s.parse().unwrap()).collect();
    let x = vec![8, 6, 7, 5, 3, 10, 9];
    let custom = args.len() > 1;
    let cases: Vec<(Vec<usize>, usize)> = if custom {
        vec![(args[1..].to_vec(), args[0])]
    } else {
        vec![(x.clone(), 15), (x.clone(), 5), (x.clone(), 4), (x.clone(), 48), (x.clone(), 49), (vec![], 0)]
    };
    for (xs, t) in &cases {
        let shown = match subset_sum(xs, *t) { Some(s) => format!("{:?}", s), None => "no subset".to_string() };
        println!("X={:?} T={}: {}", xs, t, shown);
    }
    if !custom {
        let big: Vec<usize> = (0..40).map(|i| (i * 37) % 101 + 1).collect();
        for &t in &[1000usize, 2023] {
            let shown = match subset_sum(&big, t) {
                Some(s) => format!("{} elements, sum {}", s.len(), s.iter().sum::<usize>()),
                None => "no subset".to_string(),
            };
            println!("n=40 T={}: {} ({} table cells)", t, shown, 41 * (t + 1));
        }
    }
}
