// Breadth-first search: shortest paths in an unweighted directed graph (Erickson, Algorithms, Section 8.4).
// Usage: rustc main.rs && ./main [S]   -- source vertex S (default 0).
use std::collections::VecDeque;
use std::env;

fn main() {
    const N: usize = 8;
    let edges = [(0, 1), (0, 2), (1, 3), (2, 3), (2, 4), (3, 5), (4, 5), (5, 6), (4, 6), (6, 0)];
    let s: usize = env::args().nth(1).map_or(0, |a| a.parse().unwrap());
    let mut adj = vec![Vec::new(); N];
    for &(u, v) in edges.iter() {
        adj[u].push(v);
    }
    let mut dist: Vec<Option<usize>> = vec![None; N]; // None = infinity
    let mut pred = vec![usize::MAX; N];
    dist[s] = Some(0);
    let mut queue = VecDeque::from(vec![s]);
    while let Some(u) = queue.pop_front() {
        for &v in &adj[u] {
            if dist[v].is_none() {
                dist[v] = Some(dist[u].unwrap() + 1);
                pred[v] = u;
                queue.push_back(v);
            }
        }
    }
    println!("BFS shortest paths from {} (V={}, E={})", s, N, edges.len());
    for v in 0..N {
        match dist[v] {
            None => println!("  {}: unreachable", v),
            Some(d) => {
                let mut path = vec![v];
                let mut x = v;
                while x != s {
                    x = pred[x];
                    path.push(x);
                }
                path.reverse();
                let p: Vec<String> = path.iter().map(|x| x.to_string()).collect();
                println!("  {}: dist {}, path {}", v, d, p.join(" -> "));
            }
        }
    }
}
