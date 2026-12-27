// Dynamic programming on trees: maximum independent set in a rooted tree
// (Erickson, Algorithms, Section 3.10).
// Usage: rustc main.rs && ./main P0 P1 ... -- parent of each vertex (-1 for the root; parent[v] < v).
use std::env;

fn tree_mis(parent: &[i64]) -> (usize, Vec<usize>) {
    let n = parent.len();
    let mut children = vec![Vec::new(); n];
    for v in 1..n {
        children[parent[v] as usize].push(v);
    }
    let mut yes = vec![1usize; n]; // best set in subtree(v) containing v
    let mut no = vec![0usize; n]; // best set in subtree(v) excluding v
    for v in (0..n).rev() {
        // children before parents
        for &w in &children[v] {
            yes[v] += no[w];
            no[v] += yes[w].max(no[w]);
        }
    }
    let mut taken = vec![false; n];
    for v in 0..n {
        // reconstruct top-down
        let parent_taken = v > 0 && taken[parent[v] as usize];
        taken[v] = !parent_taken && yes[v] >= no[v];
    }
    (yes[0].max(no[0]), (0..n).filter(|&v| taken[v]).collect())
}

fn main() {
    println!("Maximum independent set in a tree");
    let args: Vec<i64> = env::args().skip(1).map(|s| s.parse().unwrap()).collect();
    let trees: Vec<Vec<i64>> = if !args.is_empty() {
        vec![args]
    } else {
        vec![
            vec![-1, 0, 0, 1, 1, 2, 2, 3, 3, 6],
            vec![-1, 0, 1, 2, 3, 4, 5],
            vec![-1, 0, 0, 0, 0, 0],
            vec![-1],
            vec![-1, 0, 0, 0, 1, 1, 2, 3, 3, 3, 4, 7, 7, 9],
        ]
    };
    for parent in &trees {
        let (size, chosen) = tree_mis(parent);
        println!("parents {:?}: MIS size {}, vertices {:?}", parent, size, chosen);
    }
}
