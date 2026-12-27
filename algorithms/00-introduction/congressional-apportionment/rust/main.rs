// Huntington-Hill congressional apportionment (Erickson, Algorithms, Section 0.3).
// Usage: rustc main.rs && ./main [R]   -- R = total number of seats (default 30).
use std::env;

const STATES: [&str; 6] = ["Alpha", "Bravo", "Charlie", "Delta", "Echo", "Foxtrot"];
const POP: [i64; 6] = [4802982, 721523, 6392017, 2915918, 37253956, 1052567];

/// Huntington-Hill priority P / sqrt(r(r+1)).
fn priority(pop: i64, reps: usize) -> f64 {
    pop as f64 / ((reps * (reps + 1)) as f64).sqrt()
}

fn apportion(pop: &[i64], seats: usize, log: bool) -> Vec<usize> {
    let n = pop.len();
    let mut rep = vec![1usize; n]; // every state gets its first representative
    for seat in n + 1..=seats {
        let mut best = 0; // EXTRACTMAX by linear scan (ties -> lowest index)
        for s in 1..n {
            if priority(pop[s], rep[s]) > priority(pop[best], rep[best]) {
                best = s;
            }
        }
        if log {
            println!("  seat {:>2} -> {:<8} priority {}", seat, STATES[best], priority(pop[best], rep[best]).floor() as i64);
        }
        rep[best] += 1;
    }
    rep
}

fn main() {
    let seats: usize = env::args().nth(1).map(|s| s.parse().unwrap()).unwrap_or(30);
    println!("Huntington-Hill apportionment of {} seats", seats);
    let rep = apportion(&POP, seats, true);
    let total: i64 = POP.iter().sum();
    for i in 0..STATES.len() {
        let quota = POP[i] * seats as i64 * 1000 / total; // exact quota x 1000
        println!("{:<8} pop {:>9} quota {}.{:03} seats {}", STATES[i], POP[i], quota / 1000, quota % 1000, rep[i]);
    }
}
