// Storing files on tape: greedy order by length / frequency ratio (Erickson, Algorithms, Section 4.1).
// Usage: rustc main.rs && ./main L1 F1 L2 F2 ...   -- length and access frequency of each file.
use std::env;

/// Sum over files k of F[k] * (length of everything up to and including k).
fn cost(order: &[usize], length: &[i64], freq: &[i64]) -> i64 {
    let (mut total, mut pos) = (0, 0);
    for &k in order {
        pos += length[k];
        total += freq[k] * pos;
    }
    total
}

/// Sort by increasing L/F, comparing L[i]*F[j] with L[j]*F[i] (stable sort).
fn greedy_order(length: &[i64], freq: &[i64]) -> Vec<usize> {
    let mut order: Vec<usize> = (0..length.len()).collect();
    order.sort_by(|&i, &j| (length[i] * freq[j]).cmp(&(length[j] * freq[i])));
    order
}

/// Try every permutation to confirm the greedy order is optimal.
fn brute_force(length: &[i64], freq: &[i64], prefix: &mut Vec<usize>, used: &mut Vec<bool>) -> i64 {
    let n = length.len();
    if prefix.len() == n {
        return cost(prefix, length, freq);
    }
    let mut best = i64::MAX;
    for k in 0..n {
        if !used[k] {
            used[k] = true;
            prefix.push(k);
            best = best.min(brute_force(length, freq, prefix, used));
            prefix.pop();
            used[k] = false;
        }
    }
    best
}

fn main() {
    println!("Storing files on tape");
    let v: Vec<i64> = env::args().skip(1).map(|s| s.parse().unwrap()).collect();
    let cases: Vec<(Vec<i64>, Vec<i64>)> = if v.len() > 1 {
        vec![(v.iter().step_by(2).cloned().collect(), v.iter().skip(1).step_by(2).cloned().collect())]
    } else {
        vec![(vec![8, 3, 5, 2, 7, 4], vec![1, 1, 1, 1, 1, 1]), (vec![8, 3, 5, 2, 7, 4], vec![9, 1, 4, 1, 6, 2])]
    };
    for (length, freq) in &cases {
        let n = length.len();
        let identity: Vec<usize> = (0..n).collect();
        let order = greedy_order(length, freq);
        let best = brute_force(length, freq, &mut Vec::new(), &mut vec![false; n]);
        println!("lengths {:?} frequencies {:?}", length, freq);
        println!("  given order cost {}", cost(&identity, length, freq));
        println!("  greedy order {:?} cost {}; brute-force optimum {}", order, cost(&order, length, freq), best);
    }
}
