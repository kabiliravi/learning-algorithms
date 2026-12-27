// Single-source shortest paths in a DAG: relax edges in topological order
// (Erickson, Algorithms, Section 8.5). Negative edge weights are fine.
// Usage: rustc main.rs && ./main [S]   -- source vertex S (default 0).
use std::env;

const N: usize = 8;

fn dfs(v: usize, adj: &[Vec<(usize, i64)>], seen: &mut Vec<bool>, post: &mut Vec<usize>) {
    seen[v] = true; // topological order = reverse DFS postorder
    for &(w, _) in &adj[v] {
        if !seen[w] {
            dfs(w, adj, seen, post);
        }
    }
    post.push(v);
}

fn main() {
    let edges: [(usize, usize, i64); 12] = [(0, 1, 5), (0, 2, 3), (1, 2, 2), (1, 3, 1), (2, 3, 7), (2, 4, 4), (2, 5, 2),
        (3, 4, -1), (3, 5, 1), (4, 5, -2), (6, 0, 1), (6, 7, 4)];
    let s: usize = env::args().nth(1).map_or(0, |a| a.parse().unwrap());
    let mut adj = vec![Vec::new(); N];
    for &(u, v, w) in edges.iter() {
        adj[u].push((v, w));
    }
    let mut seen = vec![false; N];
    let mut order = Vec::new();
    for v in 0..N {
        if !seen[v] {
            dfs(v, &adj, &mut seen, &mut order);
        }
    }
    order.reverse();
    let mut dist: Vec<Option<i64>> = vec![None; N]; // None = infinity
    let mut pred = vec![usize::MAX; N];
    dist[s] = Some(0);
    for &u in &order {
        if let Some(du) = dist[u] {
            for &(v, w) in &adj[u] {
                // relax every tense edge out of u
                if dist[v].map_or(true, |dv| du + w < dv) {
                    dist[v] = Some(du + w);
                    pred[v] = u;
                }
            }
        }
    }
    println!("DAG shortest paths from {}; topological order {:?}", s, order);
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
                let p: Vec<String> = path.iter().rev().map(|x| x.to_string()).collect();
                println!("  {}: dist {:>2}, path {}", v, d, p.join(" -> "));
            }
        }
    }
}
