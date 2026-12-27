// Independent set, clique, and vertex cover are the same problem in disguise
// (Erickson, Algorithms, Section 12.9).
// Usage: rustc main.rs && ./main   -- brute-forces all three on a built-in graph.
// S is independent in G <=> S is a clique in the complement <=> V \ S is a vertex cover of G.

const N: usize = 7;
const EDGES: [(usize, usize); 10] = [(0, 1), (0, 2), (1, 2), (1, 3), (2, 4), (3, 4), (3, 5), (4, 6), (5, 6), (2, 3)];

fn all_pairs(adj: &[[bool; N]; N], m: usize, want: bool) -> bool {
    for a in 0..N {
        for b in a + 1..N {
            if m >> a & 1 == 1 && m >> b & 1 == 1 && adj[a][b] != want {
                return false;
            }
        }
    }
    true
}

fn cover(m: usize) -> bool {
    EDGES.iter().all(|&(u, v)| m >> u & 1 == 1 || m >> v & 1 == 1)
}

fn best_subset(ok: &dyn Fn(usize) -> bool, maximize: bool) -> usize {
    let mut best: Option<usize> = None;
    for mask in 0..(1usize << N) {
        if !ok(mask) {
            continue;
        }
        let s = mask.count_ones();
        let better = match best {
            None => true,
            Some(b) => {
                if maximize {
                    s > b.count_ones()
                } else {
                    s < b.count_ones()
                }
            }
        };
        if better {
            best = Some(mask);
        }
    }
    best.unwrap()
}

fn fmt_set(m: usize) -> String {
    let s: Vec<String> = (0..N).filter(|&v| m >> v & 1 == 1).map(|v| v.to_string()).collect();
    format!("size {} [{}]", m.count_ones(), s.join(", "))
}

fn main() {
    let mut adj = [[false; N]; N];
    for &(u, v) in EDGES.iter() {
        adj[u][v] = true;
        adj[v][u] = true;
    }
    let independent = |m: usize| all_pairs(&adj, m, false);
    let clique = |m: usize| all_pairs(&adj, m, true);
    println!("graph G: V={}, E={}; complement has {} edges", N, EDGES.len(), N * (N - 1) / 2 - EDGES.len());
    let i = best_subset(&independent, true);
    println!("maximum independent set of G:   {}", fmt_set(i));
    println!("maximum clique of complement:   {}", fmt_set(best_subset(&independent, true))); // = independent in G
    println!("minimum vertex cover of G:      {}", fmt_set(best_subset(&cover, false)));
    let comp = ((1usize << N) - 1) ^ i;
    println!("V minus the independent set:    {} (is a cover: {})", fmt_set(comp), if cover(comp) { "yes" } else { "no" });
    println!("maximum clique of G itself:     {}", fmt_set(best_subset(&clique, true)));
}
