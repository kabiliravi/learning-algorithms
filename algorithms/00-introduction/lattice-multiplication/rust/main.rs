// Lattice multiplication (Erickson, Algorithms, Section 0.2).
// Usage: rustc main.rs && ./main [X Y]   -- X and Y are non-negative decimal integers.
use std::env;

fn lattice_multiply(a: &str, b: &str) -> String {
    let x: Vec<u64> = a.bytes().rev().map(|c| (c - b'0') as u64).collect(); // digit of 10^i
    let y: Vec<u64> = b.bytes().rev().map(|c| (c - b'0') as u64).collect();
    let (m, n) = (x.len(), y.len());
    let mut z = vec![0u64; m + n];
    let mut hold: u64 = 0;
    for k in 0..m + n {
        // one diagonal per output digit
        for i in 0..m {
            if k >= i && k - i < n {
                hold += x[i] * y[k - i];
            }
        }
        z[k] = hold % 10;
        hold /= 10; // carry into the next diagonal
    }
    while z.len() > 1 && *z.last().unwrap() == 0 {
        z.pop();
    }
    z.iter().rev().map(|d| d.to_string()).collect()
}

fn main() {
    println!("Lattice multiplication");
    let args: Vec<String> = env::args().skip(1).collect();
    let pairs: Vec<(String, String)> = if args.len() == 2 {
        vec![(args[0].clone(), args[1].clone())]
    } else {
        [("934", "314"), ("1234", "5678"), ("0", "99"), ("99999999999999999999", "99999999999999999999")]
            .iter().map(|(a, b)| (a.to_string(), b.to_string())).collect()
    };
    for (a, b) in pairs {
        println!("{} x {} = {}", a, b, lattice_multiply(&a, &b));
    }
}
