// Mergesort (Erickson, Algorithms, Section 1.4).
// Usage: rustc main.rs && ./main [N1 N2 ...]   -- sorts the given integers (default: built-in samples).
use std::env;

/// Merge the sorted runs a[..mid] and a[mid..].
fn merge(a: &mut [i64], mid: usize) {
    let n = a.len();
    let mut b = Vec::with_capacity(n);
    let (mut i, mut j) = (0, mid);
    for _ in 0..n {
        if j >= n || (i < mid && a[i] <= a[j]) {
            // <= keeps the sort stable
            b.push(a[i]);
            i += 1;
        } else {
            b.push(a[j]);
            j += 1;
        }
    }
    a.copy_from_slice(&b);
}

fn merge_sort(a: &mut [i64]) {
    if a.len() > 1 {
        let mid = a.len() / 2;
        merge_sort(&mut a[..mid]); // recursion fairy sorts each half
        merge_sort(&mut a[mid..]);
        merge(a, mid);
    }
}

fn main() {
    let args: Vec<i64> = env::args().skip(1).map(|s| s.parse().unwrap()).collect();
    let samples: Vec<Vec<i64>> = if !args.is_empty() {
        vec![args]
    } else {
        vec![vec![38, 27, 43, 3, 9, 82, 10], vec![5, 4, 3, 2, 1], vec![], vec![42], vec![3, -1, 3, 0, -1, 2]]
    };
    println!("Mergesort");
    for s in samples {
        let mut a = s.clone();
        merge_sort(&mut a);
        println!("{:?} -> {:?}", s, a);
    }
}
