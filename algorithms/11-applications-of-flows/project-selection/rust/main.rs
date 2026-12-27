// Project selection (maximum-weight closure) via minimum cut (Erickson, Algorithms, Section 11.7).
// Usage: rustc main.rs && ./main   -- picks the most profitable set of projects closed under prerequisites.
// Network: s -> p (profit) if profit > 0, p -> t (cost) if profit < 0, i -> j (inf) if i needs j.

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
    let names = ["app", "website", "servers", "design", "database", "api", "ads", "license"];
    let profit: [i64; 8] = [8, 6, -4, -3, -5, 2, 1, -3];
    let needs = [(0, 2), (0, 3), (1, 3), (1, 4), (5, 4), (6, 7)]; // (i, j): doing i requires doing j
    let k = names.len();
    let (s, t, n) = (k, k + 1, k + 2);
    let big = profit.iter().map(|p| p.abs()).sum::<i64>() + 1;
    let mut cap = matrix(n);
    for (i, &p) in profit.iter().enumerate() {
        if p > 0 {
            cap[s][i] = p;
        } else if p < 0 {
            cap[i][t] = -p;
        }
    }
    for &(i, j) in needs.iter() {
        cap[i][j] = big;
    }
    let positive: i64 = profit.iter().filter(|&&p| p > 0).sum();
    let cut = max_flow(&mut cap, s, t);
    let reach = reachable(&cap, s);
    let chosen: Vec<usize> = (0..k).filter(|&i| reach[i]).collect();
    let items: Vec<String> = (0..k).map(|i| format!("{}({:+})", names[i], profit[i])).collect();
    let deps: Vec<String> = needs.iter().map(|&(i, j)| format!("{} needs {}", names[i], names[j])).collect();
    let chosen_names: Vec<&str> = chosen.iter().map(|&i| names[i]).collect();
    println!("Project selection");
    println!("  {}", items.join(", "));
    println!("  prerequisites: {}", deps.join(", "));
    println!("positive profit {} - min cut {} = best profit {}", positive, cut, positive - cut);
    println!(
        "chosen projects: {} (profit {})",
        if chosen.is_empty() { "none".to_string() } else { chosen_names.join(", ") },
        chosen.iter().map(|&i| profit[i]).sum::<i64>()
    );
}
