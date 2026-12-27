// Dynamic programming in DAGs: longest path to a target and number of paths,
// evaluated in DFS postorder (Erickson, Algorithms, Section 6.4).
// Usage: rustc main.rs && ./main [S T]   -- source and target vertices (default 0 and 4).
use std::env;

const N: usize = 9;

struct Dp {
    adj: Vec<Vec<(usize, i64)>>,
    t: usize,
    llp: Vec<Option<i64>>, // LLP(v): longest path v ~> t; None = no path
    next: Vec<i64>,
    paths: Vec<u64>,
    done: Vec<bool>,
}

impl Dp {
    fn dfs(&mut self, v: usize) {
        // memoized recursion = DP in postorder
        self.done[v] = true;
        if v == self.t {
            self.llp[v] = Some(0);
            self.paths[v] = 1;
            return;
        }
        for k in 0..self.adj[v].len() {
            let (w, wt) = self.adj[v][k];
            if !self.done[w] {
                self.dfs(w);
            }
            self.paths[v] += self.paths[w];
            if let Some(lw) = self.llp[w] {
                if self.llp[v].map_or(true, |lv| wt + lw > lv) {
                    self.llp[v] = Some(wt + lw);
                    self.next[v] = w as i64;
                }
            }
        }
    }
}

fn main() {
    let args: Vec<usize> = env::args().skip(1).map(|s| s.parse().unwrap()).collect();
    let (s, t) = if args.len() == 2 { (args[0], args[1]) } else { (0, 4) };
    let edges = [(0, 1, 3), (0, 2, 2), (1, 3, 4), (2, 3, 1), (3, 4, 2), (2, 5, 7), (5, 4, 1), (6, 5, 2), (6, 7, 3), (7, 4, 5), (4, 8, 1)];
    let mut adj = vec![Vec::new(); N];
    for &(u, v, w) in edges.iter() {
        adj[u].push((v, w));
    }
    let mut dp = Dp { adj, t, llp: vec![None; N], next: vec![-1; N], paths: vec![0; N], done: vec![false; N] };
    for v in 0..N {
        if !dp.done[v] {
            dp.dfs(v);
        }
    }
    println!("Longest paths to t={} in a weighted DAG with V={}, E={}", t, N, edges.len());
    for v in 0..N {
        let shown = dp.llp[v].map_or("-inf".to_string(), |x| x.to_string());
        println!("  LLP({}) = {:>4}, paths to t = {}", v, shown, dp.paths[v]);
    }
    match dp.llp[s] {
        None => println!("no path from {} to {}", s, t),
        Some(len) => {
            let mut path = vec![s.to_string()];
            let mut v = s;
            while v != t {
                v = dp.next[v] as usize;
                path.push(v.to_string());
            }
            println!("longest path {} ~> {}: {} (length {})", s, t, path.join(" -> "), len);
        }
    }
}
