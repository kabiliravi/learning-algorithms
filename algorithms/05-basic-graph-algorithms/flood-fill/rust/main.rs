// Flood fill as a graph reduction: pixels are vertices, 4-neighbors of the same color are edges
// (Erickson, Algorithms, Section 5.7).
// Usage: rustc main.rs && ./main [ROW COL]   -- fill the region containing pixel (ROW, COL) with '*'.
use std::env;

/// Recolor the 4-connected region of (r, c); returns the number of pixels changed.
fn flood_fill(img: &mut Vec<Vec<u8>>, r: usize, c: usize, color: u8) -> usize {
    let old = img[r][c];
    if old == color {
        return 0;
    }
    let (rows, cols) = (img.len() as i64, img[0].len() as i64);
    let mut stack = vec![(r as i64, c as i64)];
    let mut changed = 0;
    while let Some((i, j)) = stack.pop() {
        // whatever-first search on the implicit grid graph
        if i >= 0 && i < rows && j >= 0 && j < cols && img[i as usize][j as usize] == old {
            img[i as usize][j as usize] = color;
            changed += 1;
            stack.extend_from_slice(&[(i - 1, j), (i + 1, j), (i, j - 1), (i, j + 1)]);
        }
    }
    changed
}

fn main() {
    let image = ["..##......", ".#..#..##.", ".#..#.#..#", "..##..#..#", "......#.#.", ".###...#.."];
    let args: Vec<usize> = env::args().skip(1).map(|s| s.parse().unwrap()).collect();
    let seeds: Vec<(usize, usize, u8)> = if args.len() == 2 {
        vec![(args[0], args[1], b'*')]
    } else {
        vec![(1, 2, b'*'), (2, 7, b'o'), (0, 0, b'~')]
    };
    let mut img: Vec<Vec<u8>> = image.iter().map(|r| r.bytes().collect()).collect();
    println!("Flood fill");
    println!("before:");
    for row in &img {
        println!("  {}", String::from_utf8_lossy(row));
    }
    for &(r, c, color) in &seeds {
        let n = flood_fill(&mut img, r, c, color);
        println!("fill ({},{}) with '{}': {} pixels", r, c, color as char, n);
    }
    println!("after:");
    for row in &img {
        println!("  {}", String::from_utf8_lossy(row));
    }
}
