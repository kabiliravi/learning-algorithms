// Jarnik's (Prim's) minimum spanning tree algorithm (Erickson, Algorithms, Section 7.4).
// Usage: rustc main.rs && ./main [S]   -- start vertex S (default 0).
// Grows one tree from S, always adding the lightest edge with exactly one endpoint in the tree.
// The priority queue is a linear scan over vertices; ties are broken by edge index.
use std::env;

fn main() {
    const N: usize = 7;
    let edges = [(0, 1, 4), (0, 2, 1), (1, 2, 2), (1, 3, 5), (2, 3, 8), (2, 4, 10), (3, 4, 2), (3, 5, 6), (4, 5, 3), (5, 6, 1)];
    let s: usize = env::args().nth(1).map_or(0, |a| a.parse().unwrap());
    let key = |i: usize| (edges[i].2, i);
    let mut adj = vec![Vec::new(); N];
    for (i, &(u, v, _)) in edges.iter().enumerate() {
        adj[u].push((v, i));
        adj[v].push((u, i));
    }
    let mut in_tree = vec![false; N];
    let mut best: Vec<Option<usize>> = vec![None; N]; // best[v]: lightest edge tree->v
    in_tree[s] = true;
    for &(w, i) in &adj[s] {
        best[w] = Some(i);
    }
    println!("Jarnik/Prim from vertex {}", s);
    let mut total = 0;
    for _ in 0..N - 1 {
        let mut v: Option<usize> = None;
        for x in 0..N {
            // extract-min
            if let (false, Some(bx)) = (in_tree[x], best[x]) {
                if v.map_or(true, |y| key(bx) < key(best[y].unwrap())) {
                    v = Some(x);
                }
            }
        }
        let v = match v {
            Some(v) => v,
            None => break, // graph is disconnected
        };
        let (a, b, w) = edges[best[v].unwrap()];
        in_tree[v] = true;
        total += w;
        println!("  add ({},{}) w={} -> vertex {} joins the tree", a, b, w, v);
        for &(x, i) in &adj[v] {
            // decrease-key
            if !in_tree[x] && best[x].map_or(true, |bx| key(i) < key(bx)) {
                best[x] = Some(i);
            }
        }
    }
    println!("MST total weight {}", total);
}
