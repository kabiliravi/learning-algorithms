// Baseball elimination via maximum flow (Erickson, Algorithms, Section 11.6).
// Usage: rustc main.rs && ./main   -- tests every team of a built-in division for elimination.
// Network: s -> game{i,j} (g_ij) -> i, j (inf); team i -> t (W[x] + R[x] - W[i]).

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

const TEAMS: [&str; 5] = ["NewYork", "Baltimore", "Boston", "Toronto", "Detroit"];
const WINS: [i64; 5] = [75, 71, 69, 63, 49];
const LEFT: [i64; 5] = [28, 28, 27, 27, 27];
const GAMES: [[i64; 5]; 5] = [[0, 3, 8, 7, 3], [3, 0, 2, 7, 7], [8, 2, 0, 0, 3], [7, 7, 0, 0, 3], [3, 7, 3, 3, 0]];

fn check(x: usize) {
    let k = TEAMS.len();
    let best = WINS[x] + LEFT[x];
    for i in 0..k {
        if WINS[i] > best {
            println!("  {:<9} eliminated trivially: {} already has {} > {} wins", TEAMS[x], TEAMS[i], WINS[i], best);
            return;
        }
    }
    let others: Vec<usize> = (0..k).filter(|&i| i != x).collect();
    let mut pairs = Vec::new();
    for a in 0..others.len() {
        for b in a + 1..others.len() {
            if GAMES[others[a]][others[b]] > 0 {
                pairs.push((others[a], others[b]));
            }
        }
    }
    let n = 2 + pairs.len() + k;
    let (s, t) = (0, n - 1);
    let team = |i: usize| 1 + pairs.len() + i;
    let big = LEFT.iter().sum::<i64>() + 1;
    let mut cap = matrix(n);
    for (g, &(i, j)) in pairs.iter().enumerate() {
        cap[s][1 + g] = GAMES[i][j];
        cap[1 + g][team(i)] = big;
        cap[1 + g][team(j)] = big;
    }
    for &i in &others {
        cap[team(i)][t] = best - WINS[i];
    }
    let needed: i64 = pairs.iter().map(|&(i, j)| GAMES[i][j]).sum();
    let flow = max_flow(&mut cap, s, t);
    if flow == needed {
        println!("  {:<9} can still win (max {} wins; all {} other games fit)", TEAMS[x], best, needed);
        return;
    }
    let reach = reachable(&cap, s); // certificate: teams on the source side of the minimum cut
    let group: Vec<usize> = others.iter().copied().filter(|&i| reach[team(i)]).collect();
    let w: i64 = group.iter().map(|&i| WINS[i]).sum();
    let mut g = 0;
    for a in 0..group.len() {
        for b in a + 1..group.len() {
            g += GAMES[group[a]][group[b]];
        }
    }
    let names: Vec<&str> = group.iter().map(|&i| TEAMS[i]).collect();
    println!("  {:<9} eliminated (max {} wins; flow {} < {} games)", TEAMS[x], best, flow, needed);
    println!(
        "            certificate {{{}}}: {} wins + {} games = {} > {} x {} = {}",
        names.join(", "),
        w,
        g,
        w + g,
        group.len(),
        best,
        group.len() as i64 * best
    );
}

fn main() {
    println!("Baseball elimination");
    for x in 0..TEAMS.len() {
        check(x);
    }
}
