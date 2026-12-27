// Text segmentation (interpunctio verborum) by backtracking (Erickson, Algorithms, Section 2.5).
// Usage: rustc main.rs && ./main [TEXT]   -- splits TEXT into words of the built-in dictionary.
use std::collections::HashSet;
use std::env;

/// Return the words that spell s[i..], or None. Tries shorter first words first.
fn splittable<'a>(s: &'a str, i: usize, words: &HashSet<&str>, calls: &mut u64) -> Option<Vec<&'a str>> {
    *calls += 1;
    if i == s.len() {
        return Some(Vec::new());
    }
    for j in i + 1..=s.len() {
        if words.contains(&s[i..j]) {
            if let Some(mut rest) = splittable(s, j, words, calls) {
                rest.insert(0, &s[i..j]);
                return Some(rest);
            }
        }
    }
    None
}

/// Number of different ways to split s[i..] into words.
fn count_splits(s: &str, i: usize, words: &HashSet<&str>) -> u64 {
    if i == s.len() {
        return 1;
    }
    (i + 1..=s.len()).filter(|&j| words.contains(&s[i..j])).map(|j| count_splits(s, j, words)).sum()
}

fn main() {
    let words: HashSet<&str> = "a and art at bot both ear earth hand hands he hear heart pin sat saturn spin than turn urn urns"
        .split_whitespace().collect();
    println!("Text segmentation (backtracking)");
    let args: Vec<String> = env::args().skip(1).collect();
    let texts: Vec<String> = if !args.is_empty() {
        vec![args[0].clone()]
    } else {
        ["bothearthandsaturnspin", "heartsatspin", "earthurnsx", ""].iter().map(|s| s.to_string()).collect()
    };
    for s in &texts {
        let mut calls = 0;
        let shown = match splittable(s, 0, &words, &mut calls) {
            Some(w) => w.join(" "),
            None => "not splittable".to_string(),
        };
        println!("\"{}\": {} ({} calls, {} segmentations)", s, shown, calls, count_splits(s, 0, &words));
    }
}
