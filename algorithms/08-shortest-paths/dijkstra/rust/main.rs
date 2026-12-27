// Dijkstra's single-source shortest-path algorithm (Erickson, Algorithms, Section 8.6).
// Usage: rustc main.rs && ./main [S]   -- source vertex S (default 0).
// The graph is the shared undirected sample (each edge usable in both directions, all
// weights non-negative). The priority queue is a linear scan; ties go to the smaller vertex.
use std::env;

fn main() {
    const N: usize = 7;
    const INF: i64 = i64::MAX / 4;
    let edges: [(usize, usize, i64); 10] = [(0, 1, 4), (0, 2, 1), (1, 2, 2), (1, 3, 5), (2, 3, 8), (2, 4, 10), (3, 4, 2), (3, 5, 6), (4, 5, 3), (5, 6, 1)];
    let s: usize = env::args().nth(1).map_or(0, |a| a.parse().unwrap());
    let mut adj = vec![Vec::new(); N];
    for &(u, v, w) in edges.iter() {
        adj[u].push((v, w));
        adj[v].push((u, w));
    }
    let mut dist = vec![INF; N];
    let mut pred = vec![usize::MAX; N];
    let mut done = vec![false; N];
    dist[s] = 0;
    println!("Dijkstra from {}", s);
    for _ in 0..N {
        let mut u: Option<usize> = None;
        for x in 0..N {
            // EXTRACTMIN
            if !done[x] && dist[x] < INF && u.map_or(true, |y| dist[x] < dist[y]) {
                u = Some(x);
            }
        }
        let u = match u {
            Some(u) => u,
            None => break,
        };
        done[u] = true;
        let mut relaxed = Vec::new();
        for &(v, w) in &adj[u] {
            // relax every tense edge out of u
            if dist[u] + w < dist[v] {
                dist[v] = dist[u] + w;
                pred[v] = u;
                relaxed.push(format!("{}:{}", v, dist[v]));
            }
        }
        let r = if relaxed.is_empty() { "nothing".to_string() } else { relaxed.join(", ") };
        println!("  scan {} (dist {}); relaxed {}", u, dist[u], r);
    }
    println!("shortest path tree:");
    for v in 0..N {
        if dist[v] == INF {
            println!("  {}: unreachable", v);
            continue;
        }
        let mut path = vec![v];
        let mut x = v;
        while x != s {
            x = pred[x];
            path.push(x);
        }
        let p: Vec<String> = path.iter().rev().map(|x| x.to_string()).collect();
        println!("  {}: dist {:>2}, path {}", v, dist[v], p.join(" -> "));
    }
}
