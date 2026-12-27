// Subset Sum by backtracking (Erickson, Algorithms, Section 2.3).
// Usage: rustc main.rs && ./main T X1 X2 ...   -- is there a subset of the X's that sums to T?
use std::env;

/// Return a subset of x[i..] summing to t, or None. Elements are positive.
fn subset_sum(x: &[i64], i: usize, t: i64, calls: &mut u64) -> Option<Vec<i64>> {
    *calls += 1;
    if t == 0 {
        return Some(Vec::new());
    }
    if t < 0 || i == x.len() {
        return None;
    }
    if let Some(mut s) = subset_sum(x, i + 1, t - x[i], calls) {
        // include x[i] ...
        s.insert(0, x[i]);
        return Some(s);
    }
    subset_sum(x, i + 1, t, calls) // ... or exclude it
}

fn main() {
    println!("Subset sum (backtracking)");
    let args: Vec<i64> = env::args().skip(1).map(|s| s.parse().unwrap()).collect();
    let x = vec![8, 6, 7, 5, 3, 10, 9];
    let cases: Vec<(Vec<i64>, i64)> = if args.len() > 1 {
        vec![(args[1..].to_vec(), args[0])]
    } else {
        vec![(x.clone(), 15), (x.clone(), 5), (x.clone(), 4), (x.clone(), 48), (x.clone(), 49), (vec![], 0)]
    };
    for (xs, t) in &cases {
        let mut calls = 0;
        let result = match subset_sum(xs, 0, *t, &mut calls) {
            Some(s) => format!("{:?}", s),
            None => "no subset".to_string(),
        };
        println!("X={:?} T={}: {} ({} calls)", xs, t, result, calls);
    }
}
