// Counting and labeling connected components with whatever-first search over all vertices
// (Erickson, Algorithms, Section 5.6 "Disconnected Graphs").
// Usage: rustc main.rs && ./main   -- runs on a built-in graph with three components.

fn count_and_label(adj: &[Vec<usize>]) -> (usize, Vec<i64>) {
    let mut comp = vec![-1i64; adj.len()];
    let mut count = 0;
    for v in 0..adj.len() {
        // WFSALL: start a new search at each unmarked vertex
        if comp[v] != -1 {
            continue;
        }
        let mut stack = vec![v];
        while let Some(u) = stack.pop() {
            if comp[u] == -1 {
                comp[u] = count as i64;
                for &w in &adj[u] {
                    if comp[w] == -1 {
                        stack.push(w);
                    }
                }
            }
        }
        count += 1;
    }
    (count, comp)
}

fn main() {
    const N: usize = 11;
    let edges = [(0, 1), (0, 2), (1, 3), (2, 3), (3, 4), (4, 5), (5, 6), (4, 6), (7, 8), (8, 9)];
    let mut adj = vec![Vec::new(); N];
    for &(u, v) in edges.iter() {
        adj[u].push(v);
        adj[v].push(u);
    }
    let (count, comp) = count_and_label(&adj);
    println!("Connected components of a graph with V={}, E={}", N, edges.len());
    println!("number of components: {}", count);
    println!("component label of each vertex: {:?}", comp);
    for c in 0..count {
        let members: Vec<usize> = (0..N).filter(|&v| comp[v] == c as i64).collect();
        println!("  component {}: {:?}", c, members);
    }
    for &(u, v) in &[(0usize, 6usize), (2, 8), (10, 10)] {
        println!("connected({}, {})? {}", u, v, if comp[u] == comp[v] { "yes" } else { "no" });
    }
}
