// Topological sort of a DAG by reversing the DFS postorder (Erickson, Algorithms, Section 6.3).
// Usage: rustc main.rs && ./main   -- sorts a built-in DAG of tasks with dependencies.

fn dfs(v: usize, adj: &[Vec<usize>], seen: &mut Vec<bool>, postorder: &mut Vec<usize>) {
    seen[v] = true;
    for &w in &adj[v] {
        if !seen[w] {
            dfs(w, adj, seen, postorder);
        }
    }
    postorder.push(v); // v finishes after everything it can reach
}

fn main() {
    let tasks = ["shop", "chop", "boil", "mix", "serve", "bake", "preheat", "grease"];
    let edges = [(0, 1), (0, 2), (1, 3), (2, 3), (3, 4), (2, 5), (5, 4), (6, 5), (6, 7), (7, 4)];
    let n = tasks.len();
    let mut adj = vec![Vec::new(); n];
    for &(u, v) in edges.iter() {
        adj[u].push(v);
    }
    let mut seen = vec![false; n];
    let mut order = Vec::new();
    for v in 0..n {
        if !seen[v] {
            dfs(v, &adj, &mut seen, &mut order);
        }
    }
    order.reverse(); // every edge u->v has u before v
    let mut position = vec![0; n];
    for (i, &v) in order.iter().enumerate() {
        position[v] = i;
    }
    println!("Topological sort (reverse postorder)");
    let es: Vec<String> = edges.iter().map(|&(u, v)| format!("{}->{}", tasks[u], tasks[v])).collect();
    println!("edges: {}", es.join(", "));
    println!("order (vertex ids): {:?}", order);
    let names: Vec<&str> = order.iter().map(|&v| tasks[v]).collect();
    println!("order (names): {}", names.join(" "));
    let ok = edges.iter().all(|&(u, v)| position[u] < position[v]);
    println!("every edge points forward: {}", if ok { "yes" } else { "no" });
}
