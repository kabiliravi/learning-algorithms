// Longest increasing subsequence by dynamic programming, both recurrences
// (Erickson, Algorithms, Section 3.6).
// Usage: rustc main.rs && ./main [N1 N2 ...]
use std::env;

fn with_sentinel(a: &[i64]) -> Vec<i64> {
    let mut b = vec![i64::MIN]; // b[0] = -infinity
    b.extend_from_slice(a);
    b
}

/// First recurrence ('is this next?') over all O(n^2) pairs i < j.
fn lis_bigger_table(a: &[i64]) -> usize {
    let (b, n) = (with_sentinel(a), a.len());
    let mut t = vec![vec![0usize; n + 2]; n + 1];
    for j in (1..=n).rev() {
        // fill columns right to left
        for i in 0..j {
            let skip = t[i][j + 1];
            t[i][j] = if b[i] < b[j] { skip.max(1 + t[j][j + 1]) } else { skip };
        }
    }
    t[0][1]
}

/// Second recurrence ('what's next?'); also reconstructs one LIS.
fn lis_first_table(a: &[i64]) -> (usize, Vec<i64>) {
    let (b, n) = (with_sentinel(a), a.len());
    let mut first = vec![0usize; n + 1];
    for i in (0..=n).rev() {
        let best = (i + 1..=n).filter(|&j| b[j] > b[i]).map(|j| first[j]).max().unwrap_or(0);
        first[i] = 1 + best;
    }
    let mut seq = Vec::new();
    let mut i = 0;
    while first[i] > 1 {
        let j = (i + 1..=n).find(|&j| b[j] > b[i] && first[j] == first[i] - 1).unwrap();
        seq.push(b[j]);
        i = j;
    }
    (first[0] - 1, seq)
}

fn main() {
    println!("Longest increasing subsequence (dynamic programming)");
    let args: Vec<i64> = env::args().skip(1).map(|s| s.parse().unwrap()).collect();
    let custom = !args.is_empty();
    let samples: Vec<Vec<i64>> = if custom {
        vec![args]
    } else {
        vec![vec![3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5, 8, 9, 7], vec![5, 4, 3, 2, 1], vec![1, 2, 3, 4, 5, 6, 7, 8], vec![7], vec![]]
    };
    for a in &samples {
        let (y, seq) = lis_first_table(a);
        println!("{:?}: LIS length {} = {}, one LIS: {:?}", a, lis_bigger_table(a), y, seq);
    }
    if !custom {
        let a: Vec<i64> = (0..1000).map(|i| (i * 7919 + 13) % 10007).collect();
        let (y, seq) = lis_first_table(&a);
        println!("n=1000 pseudo-random: LIS length {} = {}, starts {:?}", lis_bigger_table(&a), y, &seq[..5]);
    }
}
