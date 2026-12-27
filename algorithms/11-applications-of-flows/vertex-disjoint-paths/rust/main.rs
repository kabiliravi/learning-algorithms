// Vertex-disjoint paths by splitting every vertex into v_in -> v_out with capacity 1
// (Erickson, Algorithms, Section 11.2).
// Usage: rustc main.rs && ./main   -- compares edge-disjoint and vertex-disjoint s->t paths in a built-in graph.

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
    const N: usize = 8;
    const S: usize = 0;
    const T: usize = 7;
    let edges = [(0, 1), (0, 2), (0, 3), (1, 4), (2, 4), (3, 5), (4, 5), (4, 6), (5, 7), (6, 7), (4, 7)];
    let mut cap = matrix(N);
    for &(u, v) in edges.iter() {
        cap[u][v] = 1;
    }
    let edge_k = max_flow(&mut cap, S, T);
    // Split: v_in = v, v_out = v + N. Edge u->v becomes u_out -> v_in; s and t are not limited.
    let big = edges.len() as i64 + 1;
    let mut cap = matrix(2 * N);
    for v in 0..N {
        cap[v][v + N] = if v == S || v == T { big } else { 1 };
    }
    for &(u, v) in edges.iter() {
        cap[u + N][v] = 1;
    }
    let vert_k = max_flow(&mut cap, S, T + N);
    println!("Disjoint paths from {} to {} (V={}, E={})", S, T, N, edges.len());
    println!("edge-disjoint paths:   {}", edge_k);
    println!("vertex-disjoint paths: {} (split graph has {} vertices)", vert_k, 2 * N);
    let mut flow = matrix(N);
    for &(u, v) in edges.iter() {
        flow[u][v] = if cap[u + N][v] == 0 { 1 } else { 0 }; // u_out -> v_in is used iff its residual is 0
    }
    for _ in 0..vert_k {
        println!("  {}", join(&walk(&mut flow, S, T), " -> "));
    }
}
