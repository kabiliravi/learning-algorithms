// Flow decomposition: every (s,t)-flow is a sum of at most E path flows and cycle flows
// (Erickson, Algorithms, Section 10.5).
// Usage: rustc main.rs && ./main   -- decomposes a built-in feasible flow (s = 0, t = 5) that contains a cycle.

const N: usize = 6;
const S: usize = 0;
const T: usize = 5;

fn main() {
    let flow = [(0, 1, 5), (0, 2, 3), (1, 2, 1), (1, 3, 4), (2, 4, 6), (3, 2, 2), (3, 5, 6), (4, 3, 4), (4, 5, 2)];
    let mut f = [[0i64; N]; N];
    for &(u, v, x) in flow.iter() {
        f[u][v] = x;
    }
    let out = |f: &[[i64; N]; N], v: usize| f[v].iter().sum::<i64>();
    println!("Decomposing a flow of value {} on {} edges (s={}, t={})", out(&f, S), flow.len(), S, T);
    let mut pieces = 0;
    loop {
        let start = if out(&f, S) > 0 {
            S
        } else {
            match (0..N).find(|&v| out(&f, v) > 0) {
                Some(v) => v,
                None => break,
            }
        };
        let mut walk = vec![start];
        let mut pos = [usize::MAX; N];
        pos[start] = 0;
        let kind;
        loop {
            let u = *walk.last().unwrap();
            if u == T && start == S {
                kind = "path";
                break;
            }
            let v = (0..N).find(|&w| f[u][w] > 0).unwrap(); // follow any edge that carries flow
            if pos[v] != usize::MAX {
                // closed a directed cycle
                let mut cyc = walk[pos[v]..].to_vec();
                cyc.push(v);
                walk = cyc;
                kind = "cycle";
                break;
            }
            pos[v] = walk.len();
            walk.push(v);
        }
        let b = (0..walk.len() - 1).map(|i| f[walk[i]][walk[i + 1]]).min().unwrap();
        for i in 0..walk.len() - 1 {
            f[walk[i]][walk[i + 1]] -= b;
        }
        pieces += 1;
        let ws: Vec<String> = walk.iter().map(|v| v.to_string()).collect();
        println!("  {:<5} {} carries {}", kind, ws.join(" -> "), b);
    }
    println!("{} pieces (at most E = {}); each removal zeroes at least one edge", pieces, flow.len());
}
