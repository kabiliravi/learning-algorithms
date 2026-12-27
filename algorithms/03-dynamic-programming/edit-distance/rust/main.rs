// Edit distance (Levenshtein) by dynamic programming (Erickson, Algorithms, Section 3.7).
// Usage: rustc main.rs && ./main [A B]   -- prints the distance and an optimal alignment.
use std::env;

fn diff(x: u8, y: u8) -> usize {
    if x != y { 1 } else { 0 }
}

/// e[i][j] = minimum edits turning a[..i] into b[..j].
fn edit_distance(a: &[u8], b: &[u8]) -> Vec<Vec<usize>> {
    let (m, n) = (a.len(), b.len());
    let mut e = vec![vec![0; n + 1]; m + 1];
    for i in 0..=m {
        e[i][0] = i;
    }
    for j in 0..=n {
        e[0][j] = j;
    }
    for i in 1..=m {
        // row-major order: up, left and diagonal are ready
        for j in 1..=n {
            e[i][j] = (e[i][j - 1] + 1).min(e[i - 1][j] + 1).min(e[i - 1][j - 1] + diff(a[i - 1], b[j - 1]));
        }
    }
    e
}

/// Walk back from (m, n), preferring diagonal, then deletion, then insertion.
fn alignment(a: &[u8], b: &[u8], e: &[Vec<usize>]) -> (String, String) {
    let (mut top, mut bot) = (Vec::new(), Vec::new());
    let (mut i, mut j) = (a.len(), b.len());
    while i > 0 || j > 0 {
        if i > 0 && j > 0 && e[i][j] == e[i - 1][j - 1] + diff(a[i - 1], b[j - 1]) {
            i -= 1;
            j -= 1;
            top.push(a[i]);
            bot.push(b[j]);
        } else if i > 0 && e[i][j] == e[i - 1][j] + 1 {
            i -= 1;
            top.push(a[i]);
            bot.push(b'-');
        } else {
            j -= 1;
            top.push(b'-');
            bot.push(b[j]);
        }
    }
    top.reverse();
    bot.reverse();
    (String::from_utf8(top).unwrap(), String::from_utf8(bot).unwrap())
}

fn print_table(a: &[u8], b: &[u8], e: &[Vec<usize>]) {
    let header: String = b.iter().map(|&c| format!("{:>3}", c as char)).collect();
    println!("      {}", header);
    for i in 0..=a.len() {
        let label = if i > 0 { (a[i - 1] as char).to_string() } else { String::new() };
        let row: String = e[i].iter().map(|v| format!("{:>3}", v)).collect();
        println!("{:>3}{}", label, row);
    }
}

fn main() {
    println!("Edit distance");
    let args: Vec<String> = env::args().skip(1).collect();
    let pairs: Vec<(String, String)> = if args.len() == 2 {
        vec![(args[0].clone(), args[1].clone())]
    } else {
        [("FOOD", "MONEY"), ("ALGORITHM", "ALTRUISTIC"), ("KITTEN", "SITTING"), ("", "ABC")]
            .iter().map(|(a, b)| (a.to_string(), b.to_string())).collect()
    };
    for (t, (a, b)) in pairs.iter().enumerate() {
        let (a, b) = (a.as_bytes(), b.as_bytes());
        let e = edit_distance(a, b);
        let (top, bot) = alignment(a, b, &e);
        println!("{} -> {}: distance {}", String::from_utf8_lossy(a), String::from_utf8_lossy(b), e[a.len()][b.len()]);
        println!("  {}\n  {}", top, bot);
        if t == 0 {
            print_table(a, b, &e);
        }
    }
}
