// Longest increasing subsequence by backtracking, two formulations
// (Erickson, Algorithms, Sections 2.6 and 2.7).
// Usage: rustc main.rs && ./main [N1 N2 ...]   -- length of the LIS of the given integers.
use std::env;

/// 'Is this next?': LIS of a[j..] whose elements all exceed a[i] (i = None means -infinity).
fn lis_bigger(a: &[i64], i: Option<usize>, j: usize, calls: &mut u64) -> usize {
    *calls += 1;
    if j == a.len() {
        return 0;
    }
    let skip = lis_bigger(a, i, j + 1, calls);
    if i.map_or(true, |i| a[j] > a[i]) {
        skip.max(1 + lis_bigger(a, Some(j), j + 1, calls))
    } else {
        skip
    }
}

/// 'What's next?': length of the longest increasing subsequence that starts with a[i].
fn lis_first(a: &[i64], i: Option<usize>, calls: &mut u64) -> usize {
    *calls += 1;
    let start = i.map_or(0, |i| i + 1);
    let mut best = 0;
    for j in start..a.len() {
        if i.map_or(true, |i| a[j] > a[i]) {
            best = best.max(lis_first(a, Some(j), calls));
        }
    }
    1 + best
}

fn main() {
    println!("Longest increasing subsequence (backtracking)");
    let args: Vec<i64> = env::args().skip(1).map(|s| s.parse().unwrap()).collect();
    let samples: Vec<Vec<i64>> = if !args.is_empty() {
        vec![args]
    } else {
        vec![vec![3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5, 8, 9, 7], vec![5, 4, 3, 2, 1], vec![1, 2, 3, 4, 5, 6, 7, 8], vec![7], vec![]]
    };
    for a in &samples {
        let (mut c1, mut c2) = (0, 0);
        let x = lis_bigger(a, None, 0, &mut c1);
        let y = lis_first(a, None, &mut c2) - 1; // the -infinity sentinel is not part of the answer
        println!("{:?}: LIS length {} (is-this-next {} calls) = {} (what's-next {} calls)", a, x, c1, y, c2);
    }
}
