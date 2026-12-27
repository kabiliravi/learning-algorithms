// Kruskal's minimum spanning tree algorithm with union-find (Erickson, Algorithms, Section 7.5).
// Usage: rustc main.rs && ./main   -- runs on a built-in weighted undirected graph.
// Ties between equal weights are broken by edge index, which makes all weights distinct.

fn find(parent: &mut Vec<usize>, mut x: usize) -> usize {
    while parent[x] != x {
        parent[x] = parent[parent[x]]; // path halving
        x = parent[x];
    }
    x
}

fn main() {
    const N: usize = 7;
    let edges = [(0, 1, 4), (0, 2, 1), (1, 2, 2), (1, 3, 5), (2, 3, 8), (2, 4, 10), (3, 4, 2), (3, 5, 6), (4, 5, 3), (5, 6, 1)];
    let mut parent: Vec<usize> = (0..N).collect();
    let mut rank = vec![0; N];
    let mut order: Vec<usize> = (0..edges.len()).collect();
    order.sort_by_key(|&i| (edges[i].2, i));
    println!("Kruskal on V={}, E={}; edges in sorted order:", N, edges.len());
    let (mut total, mut count) = (0, 0);
    for &i in &order {
        let (u, v, w) = edges[i];
        let (mut ru, mut rv) = (find(&mut parent, u), find(&mut parent, v));
        if ru == rv {
            println!("  ({},{}) w={:>2}: useless (both ends in one component)", u, v, w);
            continue;
        }
        if rank[ru] < rank[rv] {
            std::mem::swap(&mut ru, &mut rv); // union by rank
        }
        parent[rv] = ru;
        if rank[ru] == rank[rv] {
            rank[ru] += 1;
        }
        count += 1;
        total += w;
        println!("  ({},{}) w={:>2}: safe -> add", u, v, w);
    }
    println!("MST has {} edges, total weight {}", count, total);
}
