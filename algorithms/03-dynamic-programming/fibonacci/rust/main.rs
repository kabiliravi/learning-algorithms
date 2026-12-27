// Fibonacci numbers: backtracking vs memoization vs dynamic programming vs matrix powers
// (Erickson, Algorithms, Sections 3.1 and 3.2).
// Usage: rustc main.rs && ./main [N]   -- 0 <= N <= 92 so F(N) fits in an i64.
use std::collections::HashMap;
use std::env;

fn rec_fibo(n: u32, calls: &mut u64) -> i64 {
    *calls += 1;
    if n < 2 { n as i64 } else { rec_fibo(n - 1, calls) + rec_fibo(n - 2, calls) }
}

fn mem_fibo(n: u32, memo: &mut HashMap<u32, i64>) -> i64 {
    if n < 2 {
        return n as i64;
    }
    if let Some(&v) = memo.get(&n) {
        return v;
    }
    let v = mem_fibo(n - 1, memo) + mem_fibo(n - 2, memo);
    memo.insert(n, v);
    v
}

fn iter_fibo(n: usize) -> i64 {
    let mut f = vec![0i64; n + 2];
    f[1] = 1;
    for i in 2..=n {
        f[i] = f[i - 1] + f[i - 2];
    }
    f[n]
}

fn iter_fibo2(n: usize) -> i64 {
    let (mut prev, mut curr) = (1i64, 0i64); // remember only the last two values
    for _ in 0..n {
        let next = prev + curr;
        prev = curr;
        curr = next;
    }
    curr
}

type Mat = [[i64; 2]; 2];

fn mat_mul(a: &Mat, b: &Mat, mults: &mut u64) -> Mat {
    *mults += 1;
    [[a[0][0] * b[0][0] + a[0][1] * b[1][0], a[0][0] * b[0][1] + a[0][1] * b[1][1]],
     [a[1][0] * b[0][0] + a[1][1] * b[1][0], a[1][0] * b[0][1] + a[1][1] * b[1][1]]]
}

/// m^n for n >= 1 by repeated squaring.
fn mat_pow(m: &Mat, n: u32, mults: &mut u64) -> Mat {
    if n == 1 {
        return *m;
    }
    let half = mat_pow(m, n / 2, mults);
    let sq = mat_mul(&half, &half, mults);
    if n % 2 == 0 { sq } else { mat_mul(&sq, m, mults) }
}

/// [[0,1],[1,1]]^n = [[F(n-1), F(n)], [F(n), F(n+1)]].
fn fast_fibo(n: u32, mults: &mut u64) -> i64 {
    if n == 0 { 0 } else { mat_pow(&[[0, 1], [1, 1]], n, mults)[0][1] }
}

fn main() {
    let n: u32 = env::args().nth(1).map(|s| s.parse().unwrap()).unwrap_or(90);
    println!("Fibonacci numbers");
    println!("   n | F(n)  | RECFIBO calls");
    for &k in &[0u32, 1, 2, 5, 10, 15, 20, 25] {
        let mut calls = 0;
        let f = rec_fibo(k, &mut calls);
        println!("{:>4} | {:<5} | {}", k, f, calls);
    }
    let mut memo = HashMap::new();
    let v = mem_fibo(n, &mut memo);
    println!("MEMFIBO({})   = {} ({} memo entries)", n, v, memo.len());
    println!("ITERFIBO({})  = {}", n, iter_fibo(n as usize));
    println!("ITERFIBO2({}) = {}", n, iter_fibo2(n as usize));
    let mut mults = 0;
    let f = fast_fibo(n, &mut mults);
    println!("FASTFIBO({})  = {} ({} 2x2 matrix multiplications)", n, f, mults);
}
