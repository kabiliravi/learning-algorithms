// Quicksort with Lomuto-style partition (Erickson, Algorithms, Section 1.5).
// Usage: rustc main.rs && ./main [N1 N2 ...]   -- sorts the given integers (default: built-in samples).
use std::env;

/// Partition a around pivot a[p]; return the pivot's final index.
fn partition(a: &mut [i64], p: usize) -> usize {
    let hi = a.len() - 1;
    a.swap(p, hi); // move the pivot to the end
    let pivot = a[hi];
    let mut small = 0; // a[..small] < pivot
    for i in 0..hi {
        if a[i] < pivot {
            a.swap(small, i);
            small += 1;
        }
    }
    a.swap(small, hi);
    small
}

fn quick_sort(a: &mut [i64]) {
    if a.len() > 1 {
        let p = (a.len() - 1) / 2; // middle element as pivot
        let r = partition(a, p);
        let (left, right) = a.split_at_mut(r);
        quick_sort(left);
        quick_sort(&mut right[1..]);
    }
}

fn main() {
    let args: Vec<i64> = env::args().skip(1).map(|s| s.parse().unwrap()).collect();
    let samples: Vec<Vec<i64>> = if !args.is_empty() {
        vec![args]
    } else {
        vec![vec![38, 27, 43, 3, 9, 82, 10], vec![5, 4, 3, 2, 1], vec![], vec![42], vec![3, -1, 3, 0, -1, 2]]
    };
    println!("Quicksort");
    for s in samples {
        let mut a = s.clone();
        quick_sort(&mut a);
        println!("{:?} -> {:?}", s, a);
    }
    let mut a = vec![38, 27, 43, 3, 9, 82, 10];
    let r = partition(&mut a, 0);
    println!("partition around 38 -> {:?}, pivot at index {}", a, r);
}
