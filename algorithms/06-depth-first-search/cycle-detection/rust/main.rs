// Detecting directed cycles with depth-first search (Erickson, Algorithms, Section 6.2).
// Usage: rustc main.rs && ./main   -- checks a cyclic graph and a DAG; prints a cycle if one exists.

#[derive(Clone, Copy, PartialEq)]
enum Status {
    New,
    Active,
    Finished,
}

fn dfs(v: usize, adj: &[Vec<usize>], status: &mut Vec<Status>, parent: &mut Vec<usize>) -> Option<Vec<usize>> {
    status[v] = Status::Active;
    for &w in &adj[v] {
        if status[w] == Status::Active {
            // back edge v->w closes a cycle
            let mut cycle = vec![v];
            let mut x = v;
            while x != w {
                x = parent[x];
                cycle.push(x);
            }
            cycle.reverse();
            cycle.push(w);
            return Some(cycle);
        }
        if status[w] == Status::New {
            parent[w] = v;
            if let Some(c) = dfs(w, adj, status, parent) {
                return Some(c);
            }
        }
    }
    status[v] = Status::Finished;
    None
}

fn find_cycle(n: usize, edges: &[(usize, usize)]) -> Option<Vec<usize>> {
    let mut adj = vec![Vec::new(); n];
    for &(u, v) in edges {
        adj[u].push(v);
    }
    let mut status = vec![Status::New; n];
    let mut parent = vec![0; n];
    for v in 0..n {
        if status[v] == Status::New {
            if let Some(c) = dfs(v, &adj, &mut status, &mut parent) {
                return Some(c);
            }
        }
    }
    None
}

fn main() {
    let graphs: Vec<(&str, usize, Vec<(usize, usize)>)> = vec![
        ("cyclic", 8, vec![(0, 1), (0, 2), (0, 4), (0, 5), (1, 3), (2, 3), (2, 6), (3, 4), (4, 1), (5, 6), (6, 7), (7, 5)]),
        ("dag", 8, vec![(0, 1), (0, 2), (1, 3), (2, 3), (3, 4), (2, 5), (5, 4), (6, 5), (6, 7), (7, 4)]),
        ("self-loop", 2, vec![(0, 1), (1, 1)]),
    ];
    println!("Directed cycle detection");
    for (name, n, edges) in &graphs {
        match find_cycle(*n, edges) {
            None => println!("{}: acyclic (a DAG)", name),
            Some(c) => println!("{}: cycle {}", name, c.iter().map(|v| v.to_string()).collect::<Vec<_>>().join(" -> ")),
        }
    }
}
