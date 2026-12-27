// The reduction 3SAT -> MaxIndependentSet (Erickson, Algorithms, Section 12.7).
// Usage: rustc main.rs && ./main   -- reduces a built-in 3CNF formula and solves the graph by brute force.
// One vertex per literal occurrence; a triangle per clause; an edge between every x and !x.
// The formula is satisfiable iff the graph has an independent set of size k = number of clauses.

const N_VARS: usize = 4;

fn lit(l: i32) -> String {
    if l > 0 {
        format!("x{}", l)
    } else {
        format!("!x{}", -l)
    }
}

fn main() {
    let clauses: [[i32; 3]; 4] = [[1, 2, 3], [2, -3, -4], [-1, 3, 4], [1, -2, -4]];
    let k = clauses.len();
    let mut verts: Vec<(usize, i32)> = Vec::new(); // (clause, literal); vertex id = 3c + position
    for (c, clause) in clauses.iter().enumerate() {
        for &l in clause {
            verts.push((c, l));
        }
    }
    let n = verts.len();
    let mut adj = vec![vec![false; n]; n];
    let mut edges = 0;
    for a in 0..n {
        for b in a + 1..n {
            if verts[a].0 == verts[b].0 || verts[a].1 == -verts[b].1 {
                adj[a][b] = true;
                adj[b][a] = true;
                edges += 1;
            }
        }
    }
    let shown: Vec<String> = clauses.iter().map(|c| format!("({})", c.iter().map(|&l| lit(l)).collect::<Vec<_>>().join(" | "))).collect();
    println!("3CNF formula: {}", shown.join(" & "));
    println!("graph: {} vertices (one per literal), {} edges, target k = {}", n, edges, k);
    let (mut best, mut best_mask) = (-1i64, 0usize);
    for mask in 0..(1usize << n) {
        // brute-force MaxIndSet
        let members: Vec<usize> = (0..n).filter(|&v| mask >> v & 1 == 1).collect();
        let independent = (0..members.len()).all(|i| (i + 1..members.len()).all(|j| !adj[members[i]][members[j]]));
        if independent && members.len() as i64 > best {
            best = members.len() as i64;
            best_mask = mask;
        }
    }
    let chosen: Vec<usize> = (0..n).filter(|&v| best_mask >> v & 1 == 1).collect();
    let parts: Vec<String> = chosen.iter().map(|&v| format!("{} (clause {})", lit(verts[v].1), verts[v].0)).collect();
    println!("maximum independent set has size {}: {}", best, parts.join(", "));
    if (best as usize) < k {
        println!("size < k, so the formula is unsatisfiable");
        return;
    }
    let mut value = [0i32; N_VARS + 1]; // unmentioned variables: false
    for &v in &chosen {
        let l = verts[v].1;
        value[l.unsigned_abs() as usize] = if l > 0 { 1 } else { 0 };
    }
    let ok = clauses.iter().all(|c| c.iter().any(|&l| value[l.unsigned_abs() as usize] == if l > 0 { 1 } else { 0 }));
    let asg: Vec<String> = (1..=N_VARS).map(|i| format!("x{}={}", i, value[i])).collect();
    println!(
        "size = k, so the formula is satisfiable: {} (check: {})",
        asg.join(" "),
        if ok { "satisfied" } else { "NOT satisfied" }
    );
}
