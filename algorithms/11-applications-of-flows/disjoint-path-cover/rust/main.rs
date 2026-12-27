// Minimum disjoint path cover of a DAG via bipartite matching (Erickson, Algorithms, Section 11.5).
// Usage: rustc main.rs && ./main   -- covers a built-in DAG with as few vertex-disjoint paths as possible.
// Split every vertex into v_out (left) and v_in (right); #paths = V - |max matching|.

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
    let edges = [(0, 1), (0, 2), (1, 3), (2, 3), (3, 4), (2, 5), (5, 6), (4, 7), (6, 7), (1, 5)];
    let n = 2 * N + 2;
    let (s, t) = (2 * N, 2 * N + 1); // v_out = v, v_in = N + v
    let mut cap = matrix(n);
    for v in 0..N {
        cap[s][v] = 1;
        cap[N + v][t] = 1;
    }
    for &(u, v) in edges.iter() {
        cap[u][N + v] = 1;
    }
    let m = max_flow(&mut cap, s, t) as usize;
    let mut succ = vec![usize::MAX; N];
    let mut has_pred = vec![false; N];
    for &(u, v) in edges.iter() {
        if cap[u][N + v] == 0 {
            // matched edge: v follows u on a path
            succ[u] = v;
            has_pred[v] = true;
        }
    }
    println!("Disjoint path cover of a DAG with V={}, E={}", N, edges.len());
    println!("maximum matching = {}, so minimum number of paths = V - {} = {}", m, m, N - m);
    for v in 0..N {
        if has_pred[v] {
            continue;
        }
        let mut path = vec![v];
        while succ[*path.last().unwrap()] != usize::MAX {
            path.push(succ[*path.last().unwrap()]);
        }
        println!("  {}", join(&path, " -> "));
    }
}
