// Edge-disjoint paths via maximum flow with unit capacities (Erickson, Algorithms, Section 11.1).
// Usage: rustc main.rs && ./main   -- finds the maximum number of edge-disjoint s->t paths in a built-in graph.
// By Menger's theorem this also equals the minimum number of edges whose removal separates s from t.

fn matrix(n: usize) -> Vec<Vec<i64>> {
    vec![vec![0; n]; n]
}

/// Edmonds-Karp on a capacity matrix; cap becomes the residual matrix.
fn max_flow(cap: &mut Vec<Vec<i64>>, s: usize, t: usize) -> i64 {
    let n = cap.len();
    let mut total = 0;
    loop {
        let mut parent = vec![usize::MAX; n];
        parent[s] = s;
        let mut queue = vec![s];
        let mut head = 0;
        while head < queue.len() {
            let u = queue[head];
            head += 1;
            for v in 0..n {
                if cap[u][v] > 0 && parent[v] == usize::MAX {
                    parent[v] = u;
                    queue.push(v);
                }
            }
        }
        if parent[t] == usize::MAX {
            return total;
        }
        let mut b = i64::MAX;
        let mut v = t;
        while v != s {
            b = b.min(cap[parent[v]][v]);
            v = parent[v];
        }
        v = t;
        while v != s {
            let u = parent[v];
            cap[u][v] -= b;
            cap[v][u] += b;
            v = u;
        }
        total += b;
    }
}

/// Vertices reachable from s in the residual graph (the source side of a minimum cut).
#[allow(dead_code)]
fn reachable(cap: &[Vec<i64>], s: usize) -> Vec<bool> {
    let mut reach = vec![false; cap.len()];
    reach[s] = true;
    let mut stack = vec![s];
    while let Some(u) = stack.pop() {
        for v in 0..cap.len() {
            if cap[u][v] > 0 && !reach[v] {
                reach[v] = true;
                stack.push(v);
            }
        }
    }
    reach
}

/// Follows one unit of flow from `from` to `to`, consuming it.
#[allow(dead_code)]
fn walk(flow: &mut Vec<Vec<i64>>, from: usize, to: usize) -> Vec<usize> {
    let mut path = vec![from];
    let mut u = from;
    while u != to {
        let v = (0..flow.len()).find(|&w| flow[u][w] > 0).unwrap();
        flow[u][v] -= 1;
        path.push(v);
        u = v;
    }
    path
}

#[allow(dead_code)]
fn join(a: &[usize], sep: &str) -> String {
    a.iter().map(|v| v.to_string()).collect::<Vec<_>>().join(sep)
}

fn main() {
    const N: usize = 7;
    const S: usize = 0;
    const T: usize = 6;
    let edges = [(0, 1), (0, 2), (0, 3), (1, 2), (1, 4), (2, 4), (2, 5), (3, 5), (4, 6), (5, 6), (3, 6), (4, 5)];
    let mut cap = matrix(N);
    for &(u, v) in edges.iter() {
        cap[u][v] = 1;
    }
    let k = max_flow(&mut cap, S, T);
    let mut flow = matrix(N);
    for &(u, v) in edges.iter() {
        flow[u][v] = if cap[u][v] == 0 { 1 } else { 0 }; // residual 0 means the edge carries flow
    }
    println!("Edge-disjoint paths from {} to {} (V={}, E={})", S, T, N, edges.len());
    println!("maximum number of edge-disjoint paths = max flow = {}", k);
    for _ in 0..k {
        println!("  {}", join(&walk(&mut flow, S, T), " -> "));
    }
}
