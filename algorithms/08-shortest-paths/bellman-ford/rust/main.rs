// Bellman-Ford shortest paths with negative edges and negative-cycle detection
// (Erickson, Algorithms, Section 8.7).
// Usage: rustc main.rs && ./main   -- runs on two built-in graphs (source 0).
// Each pass relaxes every tense edge (in input order); after i passes dist(v) is at most the
// length of the shortest walk to v with at most i edges. V-1 passes suffice unless a negative
// cycle is reachable, in which case some edge is still tense afterward.

const N: usize = 5;

fn show(dist: &[Option<i64>]) -> String {
    let s: Vec<String> = dist.iter().map(|d| d.map_or("inf".to_string(), |x| x.to_string())).collect();
    format!("[{}]", s.join(", "))
}

fn tense(dist: &[Option<i64>], u: usize, v: usize, w: i64) -> bool {
    match (dist[u], dist[v]) {
        (Some(_), None) => true,
        (Some(du), Some(dv)) => du + w < dv,
        _ => false,
    }
}

fn bellman_ford(name: &str, edges: &[(usize, usize, i64)], s: usize) {
    println!("{}: V={}, E={}, source {}", name, N, edges.len(), s);
    let mut dist: Vec<Option<i64>> = vec![None; N];
    let mut pred: Vec<i64> = vec![-1; N];
    let mut pred_w = vec![0i64; N];
    dist[s] = Some(0);
    for i in 1..N {
        let mut changed = false;
        for &(u, v, w) in edges {
            if tense(&dist, u, v, w) {
                // relax the tense edge u->v
                dist[v] = Some(dist[u].unwrap() + w);
                pred[v] = u as i64;
                pred_w[v] = w;
                changed = true;
            }
        }
        println!("  pass {}: {}", i, show(&dist));
        if !changed {
            println!("  no tense edges left; stopping early");
            break;
        }
    }
    for &(u, v, w) in edges {
        // one more pass: anything still tense?
        if !tense(&dist, u, v, w) {
            continue;
        }
        pred[v] = u as i64;
        pred_w[v] = w;
        let mut x = v;
        for _ in 0..N {
            x = pred[x] as usize; // walk back V times to land on the cycle
        }
        let mut cycle = vec![x];
        let mut length = pred_w[x];
        let mut y = pred[x] as usize;
        while y != x {
            cycle.push(y);
            length += pred_w[y];
            y = pred[y] as usize;
        }
        cycle.push(x);
        cycle.reverse();
        let c: Vec<String> = cycle.iter().map(|v| v.to_string()).collect();
        println!("  edge {}->{} still tense: negative cycle {} (length {})", u, v, c.join(" -> "), length);
        return;
    }
    println!("  shortest distances {}, predecessors {:?}", show(&dist), pred);
}

fn main() {
    let good = [(0, 1, 6), (0, 2, 7), (1, 2, 8), (1, 3, 5), (1, 4, -4), (2, 3, -3), (2, 4, 9), (3, 1, -2), (4, 0, 2), (4, 3, 7)];
    let bad = [(0, 1, 6), (0, 2, 7), (1, 2, 8), (1, 3, 5), (1, 4, -4), (2, 3, -3), (2, 4, 9), (3, 1, -2), (4, 0, 2), (4, 3, 1)];
    bellman_ford("graph A", &good, 0);
    bellman_ford("graph B", &bad, 0);
}
