// Johnson's all-pairs shortest paths: reweight with Bellman-Ford potentials, then run
// Dijkstra from every vertex (Erickson, Algorithms, Section 9.3).
// Usage: rustc main.rs && ./main   -- runs on a built-in directed graph with negative edges.

const N: usize = 5;
const INF: i64 = 1 << 40;
const EDGES: [(usize, usize, i64); 10] = [(0, 1, 6), (0, 2, 7), (1, 2, 8), (1, 3, 5), (1, 4, -4), (2, 3, -3), (2, 4, 9), (3, 1, -2), (4, 0, 2), (4, 3, 7)];

fn show(d: &[[i64; N]; N]) {
    let header: String = (0..N).map(|v| format!("{:>5}", v)).collect();
    println!("       {}", header);
    for u in 0..N {
        let row: String = d[u].iter().map(|&x| if x >= INF / 2 { format!("{:>5}", "inf") } else { format!("{:>5}", x) }).collect();
        println!("  {:>3}: {}", u, row);
    }
}

fn potentials() -> Option<Vec<i64>> {
    // Bellman-Ford from a new vertex q with 0-weight edges to every vertex
    let mut h = vec![0i64; N];
    for _ in 0..N {
        for &(u, v, w) in EDGES.iter() {
            if h[u] + w < h[v] {
                h[v] = h[u] + w;
            }
        }
    }
    if EDGES.iter().any(|&(u, v, w)| h[u] + w < h[v]) {
        None
    } else {
        Some(h)
    }
}

fn dijkstra(s: usize, adj: &[Vec<(usize, i64)>]) -> Vec<i64> {
    let mut dist = vec![INF; N];
    let mut done = vec![false; N];
    dist[s] = 0;
    for _ in 0..N {
        let mut u: Option<usize> = None;
        for x in 0..N {
            if !done[x] && dist[x] < INF && u.map_or(true, |y| dist[x] < dist[y]) {
                u = Some(x);
            }
        }
        let u = match u {
            Some(u) => u,
            None => break,
        };
        done[u] = true;
        for &(v, w) in &adj[u] {
            if dist[u] + w < dist[v] {
                dist[v] = dist[u] + w;
            }
        }
    }
    dist
}

fn main() {
    println!("Johnson on V={}, E={}", N, EDGES.len());
    let h = match potentials() {
        Some(h) => h,
        None => {
            println!("negative cycle detected");
            return;
        }
    };
    println!("potentials h = {:?}", h);
    let mut adj = vec![Vec::new(); N];
    let mut rw = Vec::new();
    for &(u, v, w) in EDGES.iter() {
        let w2 = w + h[u] - h[v]; // w'(u->v) = h(u) + w(u->v) - h(v) >= 0
        adj[u].push((v, w2));
        rw.push(format!("{}->{}:{}=>{}", u, v, w, w2));
    }
    println!("reweighted edges: {}", rw.join(", "));
    let mut dist = [[INF; N]; N];
    for s in 0..N {
        let d = dijkstra(s, &adj);
        for v in 0..N {
            if d[v] < INF {
                dist[s][v] = d[v] - h[s] + h[v]; // undo the reweighting
            }
        }
    }
    println!("distances:");
    show(&dist);
}
