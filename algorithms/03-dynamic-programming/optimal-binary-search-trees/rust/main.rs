// Optimal binary search trees by dynamic programming, O(n^3) (Erickson, Algorithms, Section 3.9).
// Usage: rustc main.rs && ./main [F1 F2 ...]   -- access frequencies of keys 1..n in sorted order.
use std::env;

/// cost[i][k] for keys i..k (1-based) and root[i][k], the smallest optimal root.
fn optimal_bst(f: &[i64]) -> (Vec<Vec<i64>>, Vec<Vec<usize>>) {
    let n = f.len();
    let mut pre = vec![0i64; n + 1];
    for i in 0..n {
        pre[i + 1] = pre[i] + f[i]; // F(i, k) = pre[k] - pre[i-1]
    }
    let mut cost = vec![vec![0i64; n + 2]; n + 2];
    let mut root = vec![vec![0usize; n + 2]; n + 2];
    for d in 0..n {
        // by increasing interval length k - i = d
        for i in 1..=n - d {
            let k = i + d;
            let (mut best, mut best_r) = (i64::MAX, 0);
            for r in i..=k {
                let c = cost[i][r - 1] + cost[r + 1][k];
                if c < best {
                    best = c;
                    best_r = r;
                }
            }
            cost[i][k] = pre[k] - pre[i - 1] + best;
            root[i][k] = best_r;
        }
    }
    (cost, root)
}

fn render(root: &[Vec<usize>], i: usize, k: usize) -> String {
    if i > k {
        return "-".to_string();
    }
    let r = root[i][k];
    if i == k {
        r.to_string()
    } else {
        format!("{}({}, {})", r, render(root, i, r - 1), render(root, r + 1, k))
    }
}

fn main() {
    println!("Optimal binary search tree (dynamic programming); keys are 1..n");
    let args: Vec<i64> = env::args().skip(1).map(|s| s.parse().unwrap()).collect();
    let custom = !args.is_empty();
    let samples: Vec<Vec<i64>> = if custom {
        vec![args]
    } else {
        vec![vec![5, 2, 8, 1, 4, 9, 3], vec![1, 1, 1, 1, 1, 1, 1], vec![3, 1, 4, 1, 5, 9, 2, 6, 5, 3], vec![10]]
    };
    for f in &samples {
        let (cost, root) = optimal_bst(f);
        let n = f.len();
        println!("frequencies {:?}: optimal cost {}, tree {}", f, cost[1][n], render(&root, 1, n));
    }
    if !custom {
        let f: Vec<i64> = (0..60).map(|i| (i * 13) % 17 + 1).collect();
        let (cost, root) = optimal_bst(&f);
        println!("n=60: optimal cost {}, root {}", cost[1][60], root[1][60]);
    }
}
