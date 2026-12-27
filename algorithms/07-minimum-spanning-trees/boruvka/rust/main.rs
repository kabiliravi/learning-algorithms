// Boruvka's minimum spanning tree algorithm (Erickson, Algorithms, Section 7.3).
// Usage: rustc main.rs && ./main   -- runs on a built-in weighted undirected graph.
// Each round, every component adds its lightest outgoing (safe) edge; the number of
// components at least halves, so there are at most ceil(log2 V) rounds. Ties: edge index.

const N: usize = 7;

fn label_components(tree_adj: &[Vec<usize>]) -> (Vec<i64>, usize) {
    // COUNTANDLABEL: whatever-first search over the forest F
    let mut comp = vec![-1i64; N];
    let mut count = 0;
    for s in 0..N {
        if comp[s] != -1 {
            continue;
        }
        let mut stack = vec![s];
        comp[s] = count as i64;
        while let Some(v) = stack.pop() {
            for &w in &tree_adj[v] {
                if comp[w] == -1 {
                    comp[w] = count as i64;
                    stack.push(w);
                }
            }
        }
        count += 1;
    }
    (comp, count)
}

fn main() {
    let edges = [(0, 1, 4), (0, 2, 1), (1, 2, 2), (1, 3, 5), (2, 3, 8), (2, 4, 10), (3, 4, 2), (3, 5, 6), (4, 5, 3), (5, 6, 1)];
    let key = |i: usize| (edges[i].2, i);
    let mut tree_adj = vec![Vec::new(); N];
    let mut in_f = vec![false; edges.len()];
    let (mut total, mut rounds) = (0, 0);
    println!("Boruvka on V={}, E={}", N, edges.len());
    loop {
        let (comp, count) = label_components(&tree_adj);
        if count == 1 {
            break;
        }
        rounds += 1;
        let mut safe: Vec<Option<usize>> = vec![None; count]; // lightest edge leaving each component
        for (i, &(u, v, _)) in edges.iter().enumerate() {
            let (cu, cv) = (comp[u] as usize, comp[v] as usize);
            if cu == cv {
                continue;
            }
            for c in [cu, cv] {
                if safe[c].map_or(true, |j| key(i) < key(j)) {
                    safe[c] = Some(i);
                }
            }
        }
        let mut added = Vec::new();
        for c in 0..count {
            if let Some(i) = safe[c] {
                if !in_f[i] {
                    in_f[i] = true;
                    let (u, v, w) = edges[i];
                    tree_adj[u].push(v);
                    tree_adj[v].push(u);
                    total += w;
                    added.push(format!("({},{}) w={}", u, v, w));
                }
            }
        }
        println!("  round {}: {} components {:?}", rounds, count, comp);
        println!("    safe edges added: {}", added.join(", "));
    }
    println!("MST total weight {} after {} rounds", total, rounds);
}
