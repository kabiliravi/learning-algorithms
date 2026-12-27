// Whatever-first search with three kinds of bag: stack (depth-first-ish), queue
// (breadth-first) and priority queue (best-first) (Erickson, Algorithms, Sections 5.5-5.6).
// Usage: rustc main.rs && ./main [S]   -- start vertex (default 0).
use std::collections::VecDeque;
use std::env;

const N: usize = 7;

/// Put (parent, vertex, weight) triples into the bag; mark a vertex when it is taken out.
fn wfs(adj: &[Vec<(usize, i64)>], s: usize, kind: &str) -> (Vec<usize>, Vec<i64>, Vec<i64>, usize, i64) {
    let mut bag: VecDeque<(i64, usize, i64)> = VecDeque::new();
    bag.push_back((-1, s, 0));
    let mut marked = vec![false; N];
    let mut parent = vec![-1i64; N];
    let mut depth = vec![0i64; N];
    let mut order = Vec::new();
    let (mut inserts, mut tree_weight) = (1, 0);
    while !bag.is_empty() {
        let (p, v, w) = match kind {
            "stack" => bag.pop_back().unwrap(),
            "queue" => bag.pop_front().unwrap(),
            _ => {
                let k = (0..bag.len()).min_by_key(|&i| (bag[i].2, bag[i].1, bag[i].0)).unwrap();
                bag.remove(k).unwrap()
            }
        };
        if !marked[v] {
            marked[v] = true;
            parent[v] = p;
            depth[v] = if p >= 0 { depth[p as usize] + 1 } else { 0 };
            tree_weight += w;
            order.push(v);
            for &(u, wt) in &adj[v] {
                bag.push_back((v as i64, u, wt));
                inserts += 1;
            }
        }
    }
    (order, parent, depth, inserts, tree_weight)
}

fn main() {
    let s: usize = env::args().nth(1).map(|x| x.parse().unwrap()).unwrap_or(0);
    let edges = [(0, 1, 4), (0, 2, 1), (1, 2, 2), (1, 3, 5), (2, 3, 8), (2, 4, 10), (3, 4, 2), (3, 5, 6), (4, 5, 3), (5, 6, 1)];
    let mut adj: Vec<Vec<(usize, i64)>> = vec![Vec::new(); N];
    for &(u, v, w) in edges.iter() {
        adj[u].push((v, w));
        adj[v].push((u, w));
    }
    for l in adj.iter_mut() {
        l.sort();
    }
    println!("Whatever-first search from {} (V={}, E={})", s, N, edges.len());
    for kind in ["stack", "queue", "priority"].iter() {
        let (order, parent, depth, inserts, tw) = wfs(&adj, s, kind);
        println!("{:>8} bag: visit order {:?}", kind, order);
        println!("          parents {:?}, {} bag insertions", parent, inserts);
        if *kind == "queue" {
            println!("          depths (fewest edges from {}) {:?}", s, depth);
        }
        if *kind == "priority" {
            println!("          tree weight {} (best-first by edge weight is Jarnik/Prim)", tw);
        }
    }
}
