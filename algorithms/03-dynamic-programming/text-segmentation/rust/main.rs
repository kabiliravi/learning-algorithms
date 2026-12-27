// Text segmentation by dynamic programming (Erickson, Algorithms, Section 3.3).
// Usage: rustc main.rs && ./main [TEXT]   -- splits TEXT into words of the built-in dictionary.
use std::collections::HashSet;
use std::env;

/// Fill split[i] (can s[i..] be split?) and count[i] from right to left.
fn segment<'a>(s: &'a str, words: &HashSet<&str>) -> (Option<Vec<&'a str>>, u64) {
    let n = s.len();
    let mut split = vec![false; n + 1];
    let mut count = vec![0u64; n + 1];
    split[n] = true;
    count[n] = 1;
    for i in (0..n).rev() {
        // each entry depends only on entries to its right
        for j in i + 1..=n {
            if words.contains(&s[i..j]) {
                split[i] = split[i] || split[j];
                count[i] += count[j];
            }
        }
    }
    if !split[0] {
        return (None, 0);
    }
    let mut out = Vec::new();
    let mut i = 0;
    while i < n {
        // reconstruct: shortest valid first word
        let j = (i + 1..=n).find(|&j| words.contains(&s[i..j]) && split[j]).unwrap();
        out.push(&s[i..j]);
        i = j;
    }
    (Some(out), count[0])
}

fn main() {
    let words: HashSet<&str> = "a and art at bot both ear earth hand hands he hear heart pin sat saturn spin than turn urn urns"
        .split_whitespace().collect();
    println!("Text segmentation (dynamic programming)");
    let args: Vec<String> = env::args().skip(1).collect();
    let texts: Vec<String> = if !args.is_empty() {
        vec![args[0].clone()]
    } else {
        vec!["bothearthandsaturnspin".into(), "heartsatspin".into(), "earthurnsx".into(), "".into(), "heart".repeat(12)]
    };
    for s in &texts {
        let (w, count) = segment(s, &words);
        let shown = match w { Some(w) => w.join(" "), None => "not splittable".to_string() };
        println!("\"{}\": {} ({} segmentations)", s, shown, count);
    }
}
