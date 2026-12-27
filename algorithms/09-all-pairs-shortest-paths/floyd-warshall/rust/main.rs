// Floyd-Warshall all-pairs shortest paths (Erickson, Algorithms, Section 9.8).
// Usage: rustc main.rs && ./main   -- runs on a built-in directed graph with negative edges.
// dist[u][v] after round r = shortest path from u to v whose intermediate vertices are all < r.

const N: usize = 5;
const INF: i64 = 1 << 40;

fn show(d: &[[i64; N]; N]) {
    let header: String = (0..N).map(|v| format!("{:>5}", v)).collect();
    println!("       {}", header);
    for u in 0..N {
        let row: String = d[u].iter().map(|&x| if x >= INF / 2 { format!("{:>5}", "inf") } else { format!("{:>5}", x) }).collect();
        println!("  {:>3}: {}", u, row);
    }
}

fn main() {
    let edges = [(0, 1, 6), (0, 2, 7), (1, 2, 8), (1, 3, 5), (1, 4, -4), (2, 3, -3), (2, 4, 9), (3, 1, -2), (4, 0, 2), (4, 3, 7)];
    let mut dist = [[INF; N]; N];
    let mut next = [[usize::MAX; N]; N]; // first hop on a shortest u->v path
    for u in 0..N {
        dist[u][u] = 0;
        next[u][u] = u;
    }
    for &(u, v, w) in edges.iter() {
        dist[u][v] = w;
        next[u][v] = v;
    }
    for r in 0..N {
        // allow r as an intermediate vertex
        for u in 0..N {
            for v in 0..N {
                if dist[u][r] < INF / 2 && dist[r][v] < INF / 2 && dist[u][r] + dist[r][v] < dist[u][v] {
                    dist[u][v] = dist[u][r] + dist[r][v];
                    next[u][v] = next[u][r];
                }
            }
        }
    }
    println!("Floyd-Warshall on V={}, E={}", N, edges.len());
    if (0..N).any(|v| dist[v][v] < 0) {
        println!("negative cycle detected (dist[v][v] < 0)");
        return;
    }
    show(&dist);
    for &(s, t) in [(2usize, 0usize), (3, 4)].iter() {
        let mut path = vec![s.to_string()];
        let mut x = s;
        while x != t {
            x = next[x][t];
            path.push(x.to_string());
        }
        println!("path {} ~> {}: {} (length {})", s, t, path.join(" -> "), dist[s][t]);
    }
}
