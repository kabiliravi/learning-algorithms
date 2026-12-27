// Peasant multiplication / duplation and mediation (Erickson, Algorithms, Section 0.2).
// Usage: rustc main.rs && ./main [X Y]   -- X and Y are non-negative integers.
use std::env;

fn peasant_multiply(mut x: u64, mut y: u64, trace: bool) -> u64 {
    let mut prod = 0u64;
    while x > 0 {
        let odd = x % 2 == 1;
        if odd {
            prod += y;
        }
        if trace {
            println!("  x={:<6} y={:<8} {}  prod={}", x, y, if odd { "odd -> add" } else { "even" }, prod);
        }
        x /= 2; // mediation: halve
        y += y; // duplation: double
    }
    prod
}

fn main() {
    println!("Peasant multiplication (duplation and mediation)");
    let args: Vec<String> = env::args().skip(1).collect();
    let pairs: Vec<(u64, u64)> = if args.len() == 2 {
        vec![(args[0].parse().unwrap(), args[1].parse().unwrap())]
    } else {
        vec![(123, 456), (0, 7), (1, 99), (65535, 65537)]
    };
    for (t, &(x, y)) in pairs.iter().enumerate() {
        println!("{} x {} = {}", x, y, peasant_multiply(x, y, t == 0));
    }
}
