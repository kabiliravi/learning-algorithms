// Graph representations: adjacency lists vs adjacency matrix (Erickson, Algorithms, Sections 5.3-5.4).
// Usage: rustc main.rs && ./main   -- builds both structures for a sample undirected graph.

fn join(a: &[usize]) -> String {
    a.iter().map(|v| v.to_string()).collect::<Vec<_>>().join(" ")
}

fn main() {
    const N: usize = 8;
    let edges = [(0, 1), (0, 2), (1, 2), (1, 3), (2, 4), (3, 4), (3, 5), (6, 7)];
    let mut adj: Vec<Vec<usize>> = vec![Vec::new(); N]; // adjacency lists: O(V + E) space
    let mut mat = [[0usize; N]; N]; // adjacency matrix: O(V^2) space
    for &(u, v) in edges.iter() {
        adj[u].push(v);
        adj[v].push(u);
        mat[u][v] = 1;
        mat[v][u] = 1;
    }
    for l in adj.iter_mut() {
        l.sort();
    }
    println!("Undirected graph with V={}, E={}", N, edges.len());
    println!("adjacency lists:");
    for v in 0..N {
        println!("  {}: {}", v, join(&adj[v]));
    }
    println!("adjacency matrix:");
    for v in 0..N {
        println!("  {}", join(&mat[v]));
    }
    let degs: Vec<String> = (0..N).map(|v| format!("{}:{}", v, adj[v].len())).collect();
    println!("degrees: {}", degs.join(" "));
    println!("sum of degrees = {} = 2E", adj.iter().map(|l| l.len()).sum::<usize>());
    for &(u, v) in &[(3usize, 4usize), (0, 5)] {
        let in_list = adj[u].contains(&v);
        let in_mat = mat[u][v] == 1;
        println!("edge {}-{}? list: {} (scanned {} entries), matrix: {} (1 lookup)", u, v,
                 if in_list { "yes" } else { "no" }, adj[u].len(), if in_mat { "yes" } else { "no" });
    }
    println!("storage: lists {} cells, matrix {} cells", N + 2 * edges.len(), N * N);
}
