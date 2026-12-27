// Maximum bipartite matching via maximum flow (Erickson, Algorithms, Section 11.3).
// Usage: rustc main.rs && ./main   -- matches workers to jobs they are qualified for.
// Network: s -> each worker (cap 1), worker -> qualified job (cap 1), each job -> t (cap 1).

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
    let workers = ["Ana", "Ben", "Cai", "Dee"];
    let jobs = ["cook", "driver", "medic", "pilot"];
    let can_do = [(0, 0), (0, 1), (1, 0), (2, 0), (2, 1), (3, 2), (3, 3)];
    let (nl, nr) = (workers.len(), jobs.len());
    let n = nl + nr + 2;
    let (s, t) = (0, n - 1); // workers are 1..nl, jobs are nl+1..nl+nr
    let mut cap = matrix(n);
    for i in 0..nl {
        cap[s][1 + i] = 1;
    }
    for j in 0..nr {
        cap[1 + nl + j][t] = 1;
    }
    for &(i, j) in can_do.iter() {
        cap[1 + i][1 + nl + j] = 1;
    }
    let size = max_flow(&mut cap, s, t);
    println!("Bipartite matching: {} workers, {} jobs, {} qualifications", nl, nr, can_do.len());
    println!("maximum matching size = {}", size);
    for &(i, j) in can_do.iter() {
        if cap[1 + i][1 + nl + j] == 0 {
            println!("  {} -> {}", workers[i], jobs[j]);
        }
    }
    let unmatched: Vec<&str> = (0..nl).filter(|&i| cap[s][1 + i] == 1).map(|i| workers[i]).collect();
    println!("unmatched workers: {}", if unmatched.is_empty() { "none".to_string() } else { unmatched.join(", ") });
    // Certificate from the minimum cut: reachable workers A have neighborhood N(A) = reachable jobs.
    let reach = reachable(&cap, s);
    let a: Vec<&str> = (0..nl).filter(|&i| reach[1 + i]).map(|i| workers[i]).collect();
    let na: Vec<&str> = (0..nr).filter(|&j| reach[1 + nl + j]).map(|j| jobs[j]).collect();
    if a.len() > na.len() {
        println!("Hall violation: {{{}}} can only do {{{}}}, so no perfect matching exists", a.join(", "), na.join(", "));
    } else {
        println!("the matching is perfect");
    }
}
