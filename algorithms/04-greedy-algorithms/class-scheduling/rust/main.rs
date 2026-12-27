// Scheduling classes (interval scheduling): greedy by earliest finish time
// (Erickson, Algorithms, Section 4.2).
// Usage: rustc main.rs && ./main S1 F1 S2 F2 ...   -- start and finish times (closed intervals).
use std::env;

/// Repeatedly take the compatible class that finishes first.
fn greedy_schedule(c: &[(i64, i64)]) -> Vec<usize> {
    let mut order: Vec<usize> = (0..c.len()).collect();
    order.sort_by_key(|&i| c[i].1); // stable sort by finish time
    let mut chosen: Vec<usize> = Vec::new();
    for i in order {
        if chosen.last().map_or(true, |&last| c[i].0 > c[last].1) {
            chosen.push(i);
        }
    }
    chosen
}

/// Largest set of pairwise disjoint classes, checking all 2^n subsets.
fn brute_force(c: &[(i64, i64)]) -> usize {
    let n = c.len();
    let mut best = 0;
    for mask in 0u32..(1 << n) {
        let mut chosen: Vec<(i64, i64)> = (0..n).filter(|&i| mask >> i & 1 == 1).map(|i| c[i]).collect();
        chosen.sort();
        if (1..chosen.len()).all(|k| chosen[k].0 > chosen[k - 1].1) {
            best = best.max(chosen.len());
        }
    }
    best
}

fn main() {
    let v: Vec<i64> = env::args().skip(1).map(|s| s.parse().unwrap()).collect();
    let classes: Vec<(i64, i64)> = if v.len() > 1 {
        v.chunks(2).filter(|p| p.len() == 2).map(|p| (p[0], p[1])).collect()
    } else {
        vec![(1, 4), (3, 5), (0, 6), (5, 7), (3, 9), (5, 9), (6, 10), (8, 11), (8, 12), (2, 14), (12, 16)]
    };
    println!("Class scheduling (earliest finish time first)");
    let all: Vec<String> = classes.iter().enumerate().map(|(i, (s, f))| format!("{}:[{},{}]", i, s, f)).collect();
    println!("classes: {}", all.join(" "));
    let chosen = greedy_schedule(&classes);
    let picks: Vec<String> = chosen.iter().map(|&i| format!("{}:[{},{}]", i, classes[i].0, classes[i].1)).collect();
    println!("greedy picks: {}", picks.join(" "));
    println!("greedy count {}, brute-force maximum {}", chosen.len(), brute_force(&classes));
}
