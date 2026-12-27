// Tuple selection: exam scheduling with classes, rooms, time slots, and proctors as a
// layered flow network (Erickson, Algorithms, Section 11.4).
// Usage: rustc main.rs && ./main   -- schedules a built-in instance.
// Layers: s -> class (1) -> big-enough room (1) -> (room, slot) (1) -> (available proctor, slot) (1)
// -> proctor (1 per slot) -> t (LOAD).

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
    let enroll = [30, 60, 45, 20];
    let room_cap = [50, 70, 25];
    let avail: [&[usize]; 3] = [&[0], &[0, 1], &[1]];
    const SLOTS: usize = 2;
    const LOAD: i64 = 2;
    let (c, r, p) = (enroll.len(), room_cap.len(), avail.len());
    let cls = |i: usize| 1 + i;
    let room = |j: usize| 1 + c + j;
    let rs = |j: usize, k: usize| 1 + c + r + j * SLOTS + k;
    let ps = |q: usize, k: usize| 1 + c + r + r * SLOTS + q * SLOTS + k;
    let prc = |q: usize| 1 + c + r + r * SLOTS + p * SLOTS + q;
    let n = 1 + c + r + r * SLOTS + p * SLOTS + p + 1;
    let (s, t) = (0, n - 1);
    let mut cap = matrix(n);
    for i in 0..c {
        cap[s][cls(i)] = 1;
        for j in 0..r {
            if room_cap[j] >= enroll[i] {
                cap[cls(i)][room(j)] = 1;
            }
        }
    }
    for j in 0..r {
        for k in 0..SLOTS {
            cap[room(j)][rs(j, k)] = 1; // room j hosts one exam per slot
            for q in 0..p {
                if avail[q].contains(&k) {
                    cap[rs(j, k)][ps(q, k)] = 1;
                }
            }
        }
    }
    for q in 0..p {
        for k in 0..SLOTS {
            cap[ps(q, k)][prc(q)] = 1; // proctor q works one exam per slot
        }
        cap[prc(q)][t] = LOAD;
    }
    let orig = cap.clone();
    let scheduled = max_flow(&mut cap, s, t);
    let mut flow = matrix(n);
    for u in 0..n {
        for v in 0..n {
            flow[u][v] = (orig[u][v] - cap[u][v]).max(0);
        }
    }
    println!("Exam scheduling: {} classes, {} rooms, {} slots, {} proctors (load <= {})", c, r, SLOTS, p, LOAD);
    println!("exams scheduled = max flow = {} of {}", scheduled, c);
    for i in 0..c {
        if flow[s][cls(i)] == 0 {
            println!("  class {} ({} students): cannot be scheduled", i, enroll[i]);
            continue;
        }
        let path = walk(&mut flow, cls(i), t); // follow this class's unit of flow
        let j = path[1] - room(0);
        let k = (path[2] - rs(0, 0)) % SLOTS;
        let q = (path[3] - ps(0, 0)) / SLOTS;
        println!("  class {} ({} students): room {} ({} seats), slot {}, proctor {}", i, enroll[i], j, room_cap[j], k, q);
    }
}
