// Linear-time selection: Quickselect with median-of-medians pivots
// (Blum, Floyd, Pratt, Rivest, Tarjan; Erickson, Algorithms, Section 1.8).
// Usage: rustc main.rs && ./main K N1 N2 ...   -- prints the K-th smallest (1-based) of the numbers.
use std::env;

fn sorted(a: &[i64]) -> Vec<i64> {
    let mut b = a.to_vec();
    b.sort();
    b
}

/// Return the k-th smallest element of a (1 <= k <= a.len()); counts calls.
fn mom_select(a: &[i64], k: usize, calls: &mut usize) -> i64 {
    *calls += 1;
    let n = a.len();
    if n <= 25 {
        return sorted(a)[k - 1]; // brute force small inputs
    }
    let medians: Vec<i64> = a.chunks(5).map(|g| { let s = sorted(g); s[s.len() / 2] }).collect();
    let mom = mom_select(&medians, medians.len() / 2, calls); // pivot
    let less: Vec<i64> = a.iter().cloned().filter(|&x| x < mom).collect();
    let greater: Vec<i64> = a.iter().cloned().filter(|&x| x > mom).collect();
    let equal = n - less.len() - greater.len();
    if k <= less.len() {
        mom_select(&less, k, calls)
    } else if k <= less.len() + equal {
        mom
    } else {
        mom_select(&greater, k - less.len() - equal, calls)
    }
}

fn main() {
    println!("Median-of-medians selection");
    let args: Vec<i64> = env::args().skip(1).map(|s| s.parse().unwrap()).collect();
    let mut calls = 0;
    if args.len() > 1 {
        let k = args[0] as usize;
        println!("{}-th smallest = {}", k, mom_select(&args[1..], k, &mut calls));
        return;
    }
    let small = vec![3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5];
    let ranks: Vec<i64> = (1..=small.len()).map(|k| mom_select(&small, k, &mut calls)).collect();
    println!("{:?} by rank: {:?}", small, ranks);
    let a: Vec<i64> = (0..1000).map(|i| (i * 7919 + 13) % 10007).collect();
    let s = sorted(&a);
    for &k in &[1usize, 250, 500, 501, 1000] {
        calls = 0;
        let v = mom_select(&a, k, &mut calls);
        println!("n=1000 k={}: {} (sorted check {}, {} calls)", k, v, s[k - 1], calls);
    }
}
