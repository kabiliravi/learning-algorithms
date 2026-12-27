// Depth-first search: preorder, postorder, clock times and edge classification
// (Erickson, Algorithms, Section 6.1).
// Usage: rustc main.rs && ./main   -- runs DFSALL on a built-in directed graph.

const N: usize = 8;

struct Dfs {
    adj: Vec<Vec<usize>>,
    pre: Vec<usize>,
    post: Vec<usize>,
    parent: Vec<i64>,
    preorder: Vec<usize>,
    postorder: Vec<usize>,
    clock: usize,
}

impl Dfs {
    fn visit(&mut self, v: usize) {
        self.clock += 1;
        self.pre[v] = self.clock; // v becomes active
        self.preorder.push(v);
        for k in 0..self.adj[v].len() {
            let w = self.adj[v][k];
            if self.pre[w] == 0 {
                self.parent[w] = v as i64;
                self.visit(w);
            }
        }
        self.clock += 1;
        self.post[v] = self.clock; // v is finished
        self.postorder.push(v);
    }
}

fn main() {
    let edges = [(0, 1), (0, 2), (0, 4), (0, 5), (1, 3), (2, 3), (2, 6), (3, 4), (4, 1), (5, 6), (6, 7), (7, 5)];
    let mut adj = vec![Vec::new(); N];
    for &(u, v) in edges.iter() {
        adj[u].push(v);
    }
    let mut d = Dfs { adj, pre: vec![0; N], post: vec![0; N], parent: vec![-1; N], preorder: vec![], postorder: vec![], clock: 0 };
    for v in 0..N {
        // DFSALL
        if d.pre[v] == 0 {
            d.visit(v);
        }
    }
    println!("DFS of a directed graph with V={}, E={}", N, edges.len());
    for v in 0..N {
        println!("  vertex {}: [pre {:>2}, post {:>2}] parent {}", v, d.pre[v], d.post[v], d.parent[v]);
    }
    println!("preorder  {:?}", d.preorder);
    println!("postorder {:?}", d.postorder);
    for &(u, v) in edges.iter() {
        // compare the active intervals [pre, post]
        let kind = if d.parent[v] == u as i64 {
            "tree"
        } else if d.pre[u] < d.pre[v] && d.post[v] < d.post[u] {
            "forward"
        } else if d.pre[v] <= d.pre[u] && d.post[u] <= d.post[v] {
            "back"
        } else {
            "cross"
        };
        println!("  edge {}->{}: {}", u, v, kind);
    }
}
