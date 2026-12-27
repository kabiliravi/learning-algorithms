// Karatsuba fast multiplication on decimal digit arrays (Erickson, Algorithms, Section 1.9).
// Usage: rustc main.rs && ./main [X Y]   -- multiplies two non-negative decimal integers.
// Digits are stored little-endian: d[0] is the ones digit.
use std::env;

fn trim(mut a: Vec<u32>) -> Vec<u32> {
    while a.len() > 1 && *a.last().unwrap() == 0 {
        a.pop();
    }
    a
}

fn at(a: &[u32], i: usize) -> u32 {
    if i < a.len() { a[i] } else { 0 }
}

fn add(a: &[u32], b: &[u32]) -> Vec<u32> {
    let n = a.len().max(b.len()) + 1;
    let mut out = Vec::with_capacity(n);
    let mut carry = 0;
    for i in 0..n {
        let s = at(a, i) + at(b, i) + carry;
        out.push(s % 10);
        carry = s / 10;
    }
    trim(out)
}

/// a - b, assuming a >= b.
fn sub(a: &[u32], b: &[u32]) -> Vec<u32> {
    let mut out = Vec::with_capacity(a.len());
    let mut borrow = 0i32;
    for i in 0..a.len() {
        let mut s = a[i] as i32 - at(b, i) as i32 - borrow;
        borrow = if s < 0 { 1 } else { 0 };
        s += 10 * borrow;
        out.push(s as u32);
    }
    trim(out)
}

fn shift(a: &[u32], k: usize) -> Vec<u32> {
    let mut out = vec![0; k]; // multiply by 10^k
    out.extend_from_slice(a);
    out
}

fn karatsuba(x: &[u32], y: &[u32], count: &mut u64) -> Vec<u32> {
    let n = x.len().max(y.len());
    let mut x = x.to_vec();
    let mut y = y.to_vec();
    x.resize(n, 0);
    y.resize(n, 0);
    if n == 1 {
        *count += 1;
        let p = x[0] * y[0];
        return trim(vec![p % 10, p / 10]);
    }
    let m = n / 2; // x = x1*10^m + x0
    let (x0, x1, y0, y1) = (&x[..m], &x[m..], &y[..m], &y[m..]);
    let a = karatsuba(x1, y1, count);
    let b = karatsuba(x0, y0, count);
    let c = karatsuba(&add(x0, x1), &add(y0, y1), count);
    let e = sub(&sub(&c, &a), &b); // e = x1*y0 + x0*y1
    add(&add(&shift(&a, 2 * m), &shift(&e, m)), &b)
}

fn to_digits(s: &str) -> Vec<u32> {
    s.bytes().rev().map(|c| (c - b'0') as u32).collect()
}

fn to_str(d: &[u32]) -> String {
    d.iter().rev().map(|v| v.to_string()).collect()
}

fn main() {
    println!("Karatsuba multiplication");
    let args: Vec<String> = env::args().skip(1).collect();
    let custom = args.len() == 2;
    let pairs: Vec<(String, String)> = if custom {
        vec![(args[0].clone(), args[1].clone())]
    } else {
        [("1234", "5678"), ("0", "12345"), ("3141592653589793238462643383279", "2718281828459045235360287471352")]
            .iter().map(|(a, b)| (a.to_string(), b.to_string())).collect()
    };
    for (a, b) in &pairs {
        let mut count = 0;
        let p = to_str(&karatsuba(&to_digits(a), &to_digits(b), &mut count));
        println!("{} x {} = {} ({} digit products)", a, b, p, count);
    }
    if !custom {
        println!("digits n | Karatsuba digit products | schoolbook n^2");
        for &n in &[1usize, 2, 4, 8, 16, 32, 64, 128, 256] {
            let x: Vec<u32> = (0..n).map(|i| ((i * 7 + 3) % 10) as u32).collect();
            let y: Vec<u32> = (0..n).map(|i| ((i * 3 + 1) % 10) as u32).collect();
            let mut count = 0;
            karatsuba(&x, &y, &mut count);
            println!("{:>8} | {:>24} | {:>14}", n, count, n * n);
        }
    }
}
