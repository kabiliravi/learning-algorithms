// Strong components in linear time: Kosaraju and Sharir's two-pass algorithm
// (Erickson, Algorithms, Sections 6.5-6.6).
// Usage: rustc main.rs && ./main   -- runs on a built-in directed graph.
use std::collections::BTreeSet;

fn dfs_rev(v: usize, radj: &[Vec<usize>], seen: &mut Vec<bool>, stack: &mut Vec<usize>) {
    seen[v] = true; // pass 1: DFS of rev(G), pushing vertices in postorder
    for &w in &radj[v] {
        if !seen[w] {
            dfs_rev(w, radj, seen, stack);
        }
    }
    stack.push(v);
}

fn label(v: usize, r: i64, adj: &[Vec<usize>], root: &mut Vec<i64>, comp: &mut Vec<usize>) {
    root[v] = r;
    comp.push(v);
    for &w in &adj[v] {
        if root[w] == -1 {
            label(w, r, adj, root, comp);
        }
    }
}

fn main() {
    const N: usize = 8;
    let edges = [(0, 1), (1, 2), (2, 0), (2, 3), (3, 4), (4, 5), (5, 3), (6, 5), (6, 7), (7, 6)];
    let mut adj = vec![Vec::new(); N];
    let mut radj = vec![Vec::new(); N];
    for &(u, v) in edges.iter() {
        adj[u].push(v);
        radj[v].push(u);
    }
    let mut seen = vec![false; N];
    let mut stack = Vec::new();
    for v in 0..N {
        if !seen[v] {
            dfs_rev(v, &radj, &mut seen, &mut stack);
        }
    }
    let mut root = vec![-1i64; N];
    let mut comps: Vec<Vec<usize>> = Vec::new();
    while let Some(v) = stack.pop() {
        // pass 2: each search in G peels off one sink component
        if root[v] == -1 {
            let mut comp = Vec::new();
            label(v, v as i64, &adj, &mut root, &mut comp);
            comp.sort();
            comps.push(comp);
        }
    }
    let mut cid = vec![0; N];
    for (i, c) in comps.iter().enumerate() {
        for &v in c {
            cid[v] = i;
        }
    }
    println!("Strong components (Kosaraju-Sharir)");
    println!("{} components, found sink-first:", comps.len());
    for (i, c) in comps.iter().enumerate() {
        println!("  C{}: {:?}", i, c);
    }
    println!("root label of each vertex: {:?}", root);
    let dag: BTreeSet<(usize, usize)> = edges.iter().filter(|&&(u, v)| cid[u] != cid[v]).map(|&(u, v)| (cid[u], cid[v])).collect();
    let parts: Vec<String> = dag.iter().map(|(a, b)| format!("C{}->C{}", a, b)).collect();
    println!("condensation DAG edges: {}", parts.join(", "));
}
