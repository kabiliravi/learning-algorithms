// Satisfiability by brute force: try all 2^n assignments (Erickson, Algorithms, Sections 12.5-12.6).
// Usage: rustc main.rs && ./main   -- checks two built-in CNF formulas.
// Literals are +i for x_i and -i for NOT x_i. A satisfying assignment is an NP certificate.

fn lit(l: i32) -> String {
    if l > 0 {
        format!("x{}", l)
    } else {
        format!("!x{}", -l)
    }
}

fn satisfies(bits: &[i32], clauses: &[Vec<i32>]) -> bool {
    clauses.iter().all(|c| c.iter().any(|&l| bits[l.unsigned_abs() as usize] == if l > 0 { 1 } else { 0 }))
}

fn main() {
    let formulas: Vec<(usize, Vec<Vec<i32>>)> = vec![
        (4, vec![vec![1, -2, 3], vec![-1, 2], vec![2, 3, -4], vec![-3, -1], vec![4, -2]]),
        (2, vec![vec![1, 2], vec![-1, 2], vec![1, -2], vec![-1, -2]]),
    ];
    for (n, clauses) in &formulas {
        let n = *n;
        let shown: Vec<String> = clauses.iter().map(|c| format!("({})", c.iter().map(|&l| lit(l)).collect::<Vec<_>>().join(" | "))).collect();
        println!("formula over {} variables: {}", n, shown.join(" & "));
        let mut count = 0;
        let mut first: Option<Vec<i32>> = None;
        for mask in 0..(1usize << n) {
            let mut bits = vec![0i32; n + 1];
            for i in 1..=n {
                bits[i] = ((mask >> (n - i)) & 1) as i32; // x1 is the high bit
            }
            if satisfies(&bits, clauses) {
                count += 1;
                if first.is_none() {
                    first = Some(bits);
                }
            }
        }
        println!("  {} of {} assignments satisfy it", count, 1usize << n);
        match first {
            None => println!("  UNSATISFIABLE"),
            Some(b) => {
                let a: Vec<String> = (1..=n).map(|i| format!("x{}={}", i, b[i])).collect();
                println!("  first satisfying assignment: {}", a.join(" "));
            }
        }
    }
}
