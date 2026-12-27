// N Queens by backtracking (Erickson, Algorithms, Section 2.1).
// Usage: rustc main.rs && ./main [N]   -- counts solutions for N (default 8) and prints the first one.
use std::env;

/// q[0..r] holds legal queens in rows 0..r-1; try every column for row r.
fn place_queens(q: &mut Vec<i32>, r: usize, n: usize, solutions: &mut Vec<Vec<i32>>) {
    if r == n {
        solutions.push(q.clone());
        return;
    }
    for j in 0..n as i32 {
        let legal = (0..r).all(|i| {
            let d = (r - i) as i32;
            q[i] != j && q[i] != j + d && q[i] != j - d
        });
        if legal {
            q[r] = j;
            place_queens(q, r + 1, n, solutions);
        }
    }
}

fn main() {
    let n: usize = env::args().nth(1).map(|s| s.parse().unwrap()).unwrap_or(8);
    println!("N Queens");
    for k in 1..=10 {
        let mut sols = Vec::new();
        place_queens(&mut vec![0; k], 0, k, &mut sols);
        println!("n={}: {} solutions", k, sols.len());
    }
    let mut sols = Vec::new();
    place_queens(&mut vec![0; n], 0, n, &mut sols);
    if let Some(first) = sols.first() {
        let cols: Vec<i32> = first.iter().map(|c| c + 1).collect();
        println!("first solution for n={} (column of the queen in each row, 1-based): {:?}", n, cols);
        for &c in first {
            let row: Vec<&str> = (0..n as i32).map(|j| if j == c { "Q" } else { "." }).collect();
            println!("{}", row.join(" "));
        }
    }
}
