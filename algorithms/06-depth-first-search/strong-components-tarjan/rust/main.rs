// Strong components in one depth-first search: Tarjan's algorithm with low values
// (Erickson, Algorithms, Section 6.6).
// Usage: rustc main.rs && ./main   -- runs on a built-in directed graph.

struct Tarjan {
    adj: Vec<Vec<usize>>,
    pre: Vec<usize>,
    low: Vec<usize>,
    on_stack: Vec<bool>,
    stack: Vec<usize>,
    comps: Vec<Vec<usize>>,
    clock: usize,
}

impl Tarjan {
    fn dfs(&mut self, v: usize) {
        self.clock += 1;
        self.pre[v] = self.clock;
        self.low[v] = self.clock;
        self.stack.push(v);
        self.on_stack[v] = true;
        for k in 0..self.adj[v].len() {
            let w = self.adj[v][k];
            if self.pre[w] == 0 {
                self.dfs(w);
                self.low[v] = self.low[v].min(self.low[w]);
            } else if self.on_stack[w] {
                // w's component is not finished yet
                self.low[v] = self.low[v].min(self.pre[w]);
            }
        }
        if self.low[v] == self.pre[v] {
            // v is the root of a strong component
            let mut comp = Vec::new();
            loop {
                let w = self.stack.pop().unwrap();
                self.on_stack[w] = false;
                comp.push(w);
                if w == v {
                    break;
                }
            }
            comp.sort();
            self.comps.push(comp);
        }
    }
}

fn main() {
    const N: usize = 8;
    let edges = [(0, 1), (1, 2), (2, 0), (2, 3), (3, 4), (4, 5), (5, 3), (6, 5), (6, 7), (7, 6)];
    let mut adj = vec![Vec::new(); N];
    for &(u, v) in edges.iter() {
        adj[u].push(v);
    }
    let mut t = Tarjan { adj, pre: vec![0; N], low: vec![0; N], on_stack: vec![false; N], stack: vec![], comps: vec![], clock: 0 };
    for v in 0..N {
        if t.pre[v] == 0 {
            t.dfs(v);
        }
    }
    println!("Strong components (Tarjan)");
    println!("pre {:?}", t.pre);
    println!("low {:?}", t.low);
    println!("{} components, found sink-first:", t.comps.len());
    for (i, c) in t.comps.iter().enumerate() {
        println!("  C{}: {:?}", i, c);
    }
}
