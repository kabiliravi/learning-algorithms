// Ford-Fulkerson maximum flow with depth-first augmenting paths, plus the minimum cut
// read off the final residual graph (Erickson, Algorithms, Sections 10.1-10.4).
// Usage: rustc main.rs && ./main   -- runs on a built-in flow network, s = 0, t = 5.

const N: usize = 6;
const S: usize = 0;
const T: usize = 5;

fn go(u: usize, res: &[[i64; N]; N], seen: &mut [bool; N], parent: &mut [usize; N]) -> bool {
    seen[u] = true;
    if u == T {
        return true;
    }
    for v in 0..N {
        if res[u][v] > 0 && !seen[v] {
            parent[v] = u;
            if go(v, res, seen, parent) {
                return true;
            }
        }
    }
    false
}

fn dfs_path(res: &[[i64; N]; N]) -> Option<Vec<usize>> {
    // any s->t path in the residual graph, neighbors tried in increasing order
    let mut seen = [false; N];
    let mut parent = [0usize; N];
    if !go(S, res, &mut seen, &mut parent) {
        return None;
    }
    let mut path = vec![T];
    while *path.last().unwrap() != S {
        path.push(parent[*path.last().unwrap()]);
    }
    path.reverse();
    Some(path)
}

fn join(a: &[usize], sep: &str) -> String {
    a.iter().map(|v| v.to_string()).collect::<Vec<_>>().join(sep)
}

fn main() {
    let edges: [(usize, usize, i64); 10] = [(0, 1, 16), (0, 2, 13), (1, 2, 10), (2, 1, 4), (1, 3, 12), (3, 2, 9), (2, 4, 14), (4, 3, 7), (3, 5, 20), (4, 5, 4)];
    let mut res = [[0i64; N]; N]; // residual capacities
    for &(u, v, c) in edges.iter() {
        res[u][v] += c;
    }
    println!("Ford-Fulkerson on V={}, E={}, s={}, t={}", N, edges.len(), S, T);
    let mut total = 0;
    while let Some(path) = dfs_path(&res) {
        let b = (0..path.len() - 1).map(|i| res[path[i]][path[i + 1]]).min().unwrap(); // bottleneck
        for i in 0..path.len() - 1 {
            res[path[i]][path[i + 1]] -= b;
            res[path[i + 1]][path[i]] += b;
        }
        total += b;
        println!("  augment {} by {} (flow now {})", join(&path, " -> "), b, total);
    }
    println!("maximum flow value |f*| = {}", total);
    let mut reach = [false; N]; // S side = reachable from s in the residual graph
    reach[S] = true;
    let mut stack = vec![S];
    while let Some(u) = stack.pop() {
        for v in 0..N {
            if res[u][v] > 0 && !reach[v] {
                reach[v] = true;
                stack.push(v);
            }
        }
    }
    let side_s: Vec<usize> = (0..N).filter(|&v| reach[v]).collect();
    let side_t: Vec<usize> = (0..N).filter(|&v| !reach[v]).collect();
    let cut: Vec<&(usize, usize, i64)> = edges.iter().filter(|&&(u, v, _)| reach[u] && !reach[v]).collect();
    println!("minimum cut: S = [{}], T = [{}]", join(&side_s, ", "), join(&side_t, ", "));
    let parts: Vec<String> = cut.iter().map(|&&(u, v, c)| format!("{}->{} (cap {})", u, v, c)).collect();
    println!("  cut edges: {}", parts.join(", "));
    println!("  cut capacity ||S,T|| = {}", cut.iter().map(|e| e.2).sum::<i64>());
}
