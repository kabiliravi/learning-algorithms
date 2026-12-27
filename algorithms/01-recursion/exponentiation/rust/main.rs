// Exponentiation: SlowPower vs Pingala's (divide and conquer) vs Peasant (repeated squaring)
// (Erickson, Algorithms, Section 1.10). Computes a^n mod P with P = 1_000_000_007.
// Usage: rustc main.rs && ./main [A N]   -- computes A^N mod P (N >= 1).
use std::env;

const P: u64 = 1_000_000_007;

fn mul(x: u64, y: u64, mults: &mut u64) -> u64 {
    *mults += 1;
    x * y % P
}

fn slow_power(a: u64, n: u64, m: &mut u64) -> u64 {
    let mut x = a;
    for _ in 1..n {
        x = mul(x, a, m);
    }
    x
}

/// a^n = (a^(n/2))^2, times a if n is odd.
fn pingala_power(a: u64, n: u64, m: &mut u64) -> u64 {
    if n == 1 {
        return a;
    }
    let x = pingala_power(a, n / 2, m);
    let sq = mul(x, x, m);
    if n % 2 == 0 { sq } else { mul(sq, a, m) }
}

/// a^n = (a^2)^(n/2), times a if n is odd.
fn peasant_power(a: u64, n: u64, m: &mut u64) -> u64 {
    if n == 1 {
        return a;
    }
    let sq = mul(a, a, m);
    let r = peasant_power(sq, n / 2, m);
    if n % 2 == 0 { r } else { mul(r, a, m) }
}

fn main() {
    println!("Exponentiation mod {}", P);
    let args: Vec<u64> = env::args().skip(1).map(|s| s.parse().unwrap()).collect();
    let cases: Vec<(u64, u64)> = if args.len() == 2 {
        vec![(args[0], args[1])]
    } else {
        vec![(3, 13), (2, 100), (5, 1), (7, 1_000_000), (123456789, P - 1)]
    };
    for (a, n) in cases {
        let (mut m1, mut m2) = (0, 0);
        let r1 = pingala_power(a % P, n, &mut m1);
        let r2 = peasant_power(a % P, n, &mut m2);
        assert_eq!(r1, r2);
        let slow = if n <= 1_000_000 {
            let mut m = 0;
            assert_eq!(slow_power(a % P, n, &mut m), r1);
            m.to_string()
        } else {
            "skipped".to_string()
        };
        println!("{}^{} = {} | multiplications: slow {}, pingala {}, peasant {}", a, n, r1, slow, m1, m2);
    }
}
