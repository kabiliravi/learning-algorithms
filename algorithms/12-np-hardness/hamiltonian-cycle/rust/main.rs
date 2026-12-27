// Hamiltonian cycle by backtracking (Erickson, Algorithms, Section 12.11).
// Usage: rustc main.rs && ./main   -- searches two built-in graphs.
// Extends a path from vertex 0, trying neighbors in increasing order, and counts recursive calls.

fn extend(adj: &[Vec<usize>], path: &mut Vec<usize>, used: &mut Vec<bool>, calls: &mut u64) -> bool {
    *calls += 1;
    let u = *path.last().unwrap();
    if path.len() == adj.len() {
        return adj[u].contains(&0); // close the cycle
    }
    for &v in &adj[u] {
        if used[v] {
            continue;
        }
        used[v] = true;
        path.push(v);
        if extend(adj, path, used, calls) {
            return true;
        }
        path.pop();
        used[v] = false;
    }
    false
}

fn main() {
    let graphs: Vec<(&str, usize, Vec<(usize, usize)>)> = vec![
        ("cube Q3", 8, vec![(0, 1), (1, 3), (3, 2), (2, 0), (4, 5), (5, 7), (7, 6), (6, 4), (0, 4), (1, 5), (2, 6), (3, 7)]),
        ("Petersen graph", 10, vec![(0, 1), (1, 2), (2, 3), (3, 4), (4, 0), (0, 5), (1, 6), (2, 7), (3, 8), (4, 9), (5, 7), (7, 9), (9, 6), (6, 8), (8, 5)]),
    ];
    for (name, n, edges) in &graphs {
        let mut adj = vec![Vec::new(); *n];
        for &(u, v) in edges {
            adj[u].push(v);
            adj[v].push(u);
        }
        for a in adj.iter_mut() {
            a.sort();
        }
        let mut path = vec![0];
        let mut used = vec![false; *n];
        used[0] = true;
        let mut calls = 0;
        if extend(&adj, &mut path, &mut used, &mut calls) {
            path.push(0);
            let s: Vec<String> = path.iter().map(|v| v.to_string()).collect();
            println!("{}: Hamiltonian cycle {} ({} recursive calls)", name, s.join(" -> "), calls);
        } else {
            println!("{}: no Hamiltonian cycle ({} recursive calls)", name, calls);
        }
    }
}
