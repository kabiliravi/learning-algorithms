// 3-coloring by backtracking (Erickson, Algorithms, Section 12.10).
// Usage: rustc main.rs && ./main   -- tries to 3-color three built-in graphs.
// Vertices are colored in index order, colors tried in order 0, 1, 2.

const NAMES: [&str; 3] = ["red", "green", "blue"];

fn extend(v: usize, adj: &[Vec<usize>], color: &mut Vec<i32>, calls: &mut u64) -> bool {
    *calls += 1;
    if v == adj.len() {
        return true;
    }
    for c in 0..3 {
        if adj[v].iter().all(|&w| color[w] != c) {
            color[v] = c;
            if extend(v + 1, adj, color, calls) {
                return true;
            }
        }
    }
    color[v] = -1;
    false
}

fn main() {
    let graphs: Vec<(&str, usize, Vec<(usize, usize)>)> = vec![
        ("Petersen graph", 10, vec![(0, 1), (1, 2), (2, 3), (3, 4), (4, 0), (0, 5), (1, 6), (2, 7), (3, 8), (4, 9), (5, 7), (7, 9), (9, 6), (6, 8), (8, 5)]),
        ("K4", 4, vec![(0, 1), (0, 2), (0, 3), (1, 2), (1, 3), (2, 3)]),
        ("wheel W5 (hub 0 + 5-cycle)", 6, vec![(0, 1), (0, 2), (0, 3), (0, 4), (0, 5), (1, 2), (2, 3), (3, 4), (4, 5), (5, 1)]),
    ];
    for (name, n, edges) in &graphs {
        let mut adj = vec![Vec::new(); *n];
        for &(u, v) in edges {
            adj[u].push(v);
            adj[v].push(u);
        }
        let mut color = vec![-1; *n];
        let mut calls = 0;
        if !extend(0, &adj, &mut color, &mut calls) {
            println!("{}: NOT 3-colorable ({} recursive calls)", name, calls);
            continue;
        }
        println!("{}: 3-colorable ({} recursive calls)", name, calls);
        let parts: Vec<String> = color.iter().enumerate().map(|(v, &c)| format!("{}={}", v, NAMES[c as usize])).collect();
        println!("  {}", parts.join(", "));
    }
}
