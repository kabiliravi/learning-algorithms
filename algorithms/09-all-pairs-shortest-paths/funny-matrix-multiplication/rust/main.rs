// All-pairs shortest paths by min-plus ("funny") matrix multiplication with repeated squaring
// (Erickson, Algorithms, Sections 9.6-9.7).
// Usage: rustc main.rs && ./main   -- runs on a built-in directed graph with negative edges.
// D_l[u][v] = shortest walk u ~> v with at most l edges; D_{2l} = D_l (min,+) D_l.

const N: usize = 5;
const INF: i64 = 1 << 40;
type Matrix = [[i64; N]; N];

fn show(d: &Matrix) {
    let header: String = (0..N).map(|v| format!("{:>5}", v)).collect();
    println!("       {}", header);
    for u in 0..N {
        let row: String = d[u].iter().map(|&x| if x >= INF / 2 { format!("{:>5}", "inf") } else { format!("{:>5}", x) }).collect();
        println!("  {:>3}: {}", u, row);
    }
}

fn funny_multiply(a: &Matrix, b: &Matrix) -> Matrix {
    // (a (min,+) b)[u][v] = min over x of a[u][x] + b[x][v]
    let mut c = [[INF; N]; N];
    for u in 0..N {
        for v in 0..N {
            for x in 0..N {
                if a[u][x] < INF / 2 && b[x][v] < INF / 2 {
                    c[u][v] = c[u][v].min(a[u][x] + b[x][v]);
                }
            }
        }
    }
    c
}

fn main() {
    let edges = [(0, 1, 6), (0, 2, 7), (1, 2, 8), (1, 3, 5), (1, 4, -4), (2, 3, -3), (2, 4, 9), (3, 1, -2), (4, 0, 2), (4, 3, 7)];
    let mut d = [[INF; N]; N];
    for u in 0..N {
        d[u][u] = 0;
    }
    for &(u, v, w) in edges.iter() {
        d[u][v] = w;
    }
    println!("Min-plus repeated squaring on V={}, E={}", N, edges.len());
    println!("D_1 (at most 1 edge):");
    show(&d);
    let mut len = 1;
    while len < N - 1 {
        d = funny_multiply(&d, &d);
        len *= 2;
        println!("D_{} (at most {} edges):", len, len);
        show(&d);
    }
    println!("{} >= V-1 = {}, so D_{} holds the shortest-path distances", len, N - 1, len);
}
