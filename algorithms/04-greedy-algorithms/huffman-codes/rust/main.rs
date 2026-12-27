// Huffman codes: optimal prefix-free binary codes (Erickson, Algorithms, Section 4.4).
// Usage: rustc main.rs && ./main [TEXT]
// Ties are broken by node id (leaves in sorted symbol order, then merged nodes in creation order).
use std::collections::{BTreeMap, HashMap};
use std::env;

fn assign(v: usize, prefix: String, nodes: &[(usize, i64, i64)], symbols: &[char], codes: &mut HashMap<char, String>) {
    let (_, left, right) = nodes[v];
    if left == -1 {
        codes.insert(symbols[v], if prefix.is_empty() { "0".to_string() } else { prefix });
    } else {
        assign(left as usize, format!("{}0", prefix), nodes, symbols, codes);
        assign(right as usize, format!("{}1", prefix), nodes, symbols, codes);
    }
}

fn main() {
    let text = env::args().nth(1).unwrap_or_else(|| "she sells sea shells by the sea shore".to_string());
    let mut count: BTreeMap<char, usize> = BTreeMap::new();
    for c in text.chars() {
        *count.entry(c).or_insert(0) += 1;
    }
    let symbols: Vec<char> = count.keys().cloned().collect();
    let mut nodes: Vec<(usize, i64, i64)> = count.values().map(|&f| (f, -1, -1)).collect(); // (freq, left, right)
    let mut active: Vec<usize> = (0..nodes.len()).collect();
    let extract_min = |active: &mut Vec<usize>, nodes: &Vec<(usize, i64, i64)>| -> usize {
        let mut best = 0;
        for k in 1..active.len() {
            let (v, b) = (active[k], active[best]);
            if (nodes[v].0, v) < (nodes[b].0, b) {
                best = k;
            }
        }
        active.remove(best)
    };
    while active.len() > 1 {
        // merge the two least frequent subtrees
        let x = extract_min(&mut active, &nodes);
        let y = extract_min(&mut active, &nodes);
        nodes.push((nodes[x].0 + nodes[y].0, x as i64, y as i64));
        active.push(nodes.len() - 1);
    }
    let mut codes = HashMap::new();
    if !nodes.is_empty() {
        assign(active[0], String::new(), &nodes, &symbols, &mut codes);
    }
    println!("Huffman code for \"{}\"", text);
    for (i, s) in symbols.iter().enumerate() {
        println!("  '{}' freq {:>2} code {}", s, nodes[i].0, codes[s]);
    }
    let bits: String = text.chars().map(|c| codes[&c].clone()).collect();
    let k = symbols.len();
    let width = if k <= 1 { 1 } else { (usize::BITS - (k - 1).leading_zeros()) as usize };
    println!("encoded length {} bits (fixed-length code: {} bits)", bits.len(), width * text.chars().count());
    println!("first bits {}", &bits[..bits.len().min(48)]);
    let inverse: HashMap<&String, &char> = codes.iter().map(|(s, c)| (c, s)).collect();
    let (mut out, mut cur) = (String::new(), String::new());
    for b in bits.chars() {
        cur.push(b);
        if let Some(&&s) = inverse.get(&cur) {
            // prefix-free: the first match is the right one
            out.push(s);
            cur.clear();
        }
    }
    println!("decodes correctly: {}", if out == text { "yes" } else { "no" });
}
