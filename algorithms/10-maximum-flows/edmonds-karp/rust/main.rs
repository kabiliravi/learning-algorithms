// Edmonds-Karp maximum flow: always augment along a shortest (fewest-edges) residual path,
// found by breadth-first search (Erickson, Algorithms, Section 10.6).
// Usage: rustc main.rs && ./main   -- runs on a built-in flow network, s = 0, t = 5.
// At most O(VE) augmentations, so O(VE^2) time overall, independent of the capacities.
use std::collections::VecDeque;

const N: usize = 6;
const S: usize = 0;
const T: usize = 5;

fn bfs_path(res: &[[i64; N]; N]) -> Option<Vec<usize>> {
    let mut parent = [usize::MAX; N];
    parent[S] = S;
    let mut queue = VecDeque::from(vec![S]);
    while let Some(u) = queue.pop_front() {
        for v in 0..N {
            if res[u][v] > 0 && parent[v] == usize::MAX {
                parent[v] = u;
                queue.push_back(v);
            }
        }
    }
    if parent[T] == usize::MAX {
        return None;
    }
    let mut path = vec![T];
    while *path.last().unwrap() != S {
        path.push(parent[*path.last().unwrap()]);
    }
    path.reverse();
    Some(path)
}

fn main() {
    let edges: [(usize, usize, i64); 10] = [(0, 1, 16), (0, 2, 13), (1, 2, 10), (2, 1, 4), (1, 3, 12), (3, 2, 9), (2, 4, 14), (4, 3, 7), (3, 5, 20), (4, 5, 4)];
    let mut res = [[0i64; N]; N];
    for &(u, v, c) in edges.iter() {
        res[u][v] += c;
    }
    println!("Edmonds-Karp on V={}, E={}, s={}, t={}", N, edges.len(), S, T);
    let (mut total, mut rounds) = (0, 0);
    while let Some(path) = bfs_path(&res) {
        let b = (0..path.len() - 1).map(|i| res[path[i]][path[i + 1]]).min().unwrap();
        for i in 0..path.len() - 1 {
            res[path[i]][path[i + 1]] -= b;
            res[path[i + 1]][path[i]] += b;
        }
        total += b;
        rounds += 1;
        let p: Vec<String> = path.iter().map(|v| v.to_string()).collect();
        println!("  augmentation {}: {} ({} edges) by {}", rounds, p.join(" -> "), path.len() - 1, b);
    }
    println!("maximum flow value {} after {} augmentations", total, rounds);
    let fl: Vec<String> = edges.iter().map(|&(u, v, c)| format!("{}->{}:{}/{}", u, v, (c - res[u][v]).max(0).min(c), c)).collect();
    println!("edge flows: {}", fl.join(", "));
}
