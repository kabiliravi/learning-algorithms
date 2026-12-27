// Stable matching: the Gale-Shapley (Boston Pool) algorithm (Erickson, Algorithms, Section 4.5).
// Usage: rustc main.rs && ./main   -- runs built-in instances with doctors and hospitals proposing.
// Preferences are lists of indices, most preferred first.

/// Proposer-optimal stable matching: (partner of each proposer, number of proposals).
fn gale_shapley(prop_pref: &[Vec<usize>], recv_pref: &[Vec<usize>]) -> (Vec<usize>, usize) {
    let n = prop_pref.len();
    let mut rank = vec![vec![0; n]; n]; // rank[r][p]: position of p in r's list
    for r in 0..n {
        for (pos, &p) in recv_pref[r].iter().enumerate() {
            rank[r][p] = pos;
        }
    }
    let mut next = vec![0; n];
    let mut holder: Vec<Option<usize>> = vec![None; n];
    let mut partner: Vec<Option<usize>> = vec![None; n];
    let mut proposals = 0;
    while let Some(p) = (0..n).find(|&i| partner[i].is_none()) {
        // any free proposer works; take the lowest index
        let r = prop_pref[p][next[p]];
        next[p] += 1;
        proposals += 1;
        match holder[r] {
            None => {
                holder[r] = Some(p);
                partner[p] = Some(r);
            }
            Some(q) if rank[r][p] < rank[r][q] => {
                partner[q] = None; // r trades up; q is free again
                holder[r] = Some(p);
                partner[p] = Some(r);
            }
            _ => {}
        }
    }
    (partner.into_iter().map(|x| x.unwrap()).collect(), proposals)
}

fn pos(a: &[usize], x: usize) -> usize {
    a.iter().position(|&v| v == x).unwrap()
}

/// No doctor d and hospital h prefer each other to their assigned partners.
fn is_stable(match_d: &[usize], d_pref: &[Vec<usize>], h_pref: &[Vec<usize>]) -> bool {
    let mut match_h = vec![0; match_d.len()];
    for (d, &h) in match_d.iter().enumerate() {
        match_h[h] = d;
    }
    for d in 0..match_d.len() {
        for &h in &d_pref[d][..pos(&d_pref[d], match_d[d])] {
            if pos(&h_pref[h], d) < pos(&h_pref[h], match_h[h]) {
                return false;
            }
        }
    }
    true
}

fn show(m: &[usize], dn: &str, hn: &str) -> String {
    let (dn, hn) = (dn.as_bytes(), hn.as_bytes());
    m.iter().enumerate().map(|(d, &h)| format!("{}-{}", dn[d] as char, hn[h] as char)).collect::<Vec<_>>().join(" ")
}

fn main() {
    println!("Stable matching (Gale-Shapley)");
    let instances: Vec<(&str, &str, Vec<Vec<usize>>, Vec<Vec<usize>>)> = vec![
        ("ABCD", "WXYZ", vec![vec![0, 1, 2, 3], vec![0, 2, 1, 3], vec![1, 0, 3, 2], vec![0, 3, 2, 1]],
         vec![vec![3, 2, 1, 0], vec![0, 1, 3, 2], vec![1, 3, 0, 2], vec![2, 0, 1, 3]]),
        ("ABC", "XYZ", vec![vec![0, 1, 2], vec![1, 2, 0], vec![2, 0, 1]], vec![vec![1, 2, 0], vec![2, 0, 1], vec![0, 1, 2]]),
    ];
    for (dn, hn, d_pref, h_pref) in &instances {
        println!("doctors {} hospitals {}", dn, hn);
        let (m, k) = gale_shapley(d_pref, h_pref);
        println!("  doctors propose:   {} ({} proposals, stable: {})", show(&m, dn, hn), k, if is_stable(&m, d_pref, h_pref) { "yes" } else { "no" });
        let (mh, k2) = gale_shapley(h_pref, d_pref);
        let mut md = vec![0; mh.len()];
        for (h, &d) in mh.iter().enumerate() {
            md[d] = h;
        }
        println!("  hospitals propose: {} ({} proposals, stable: {})", show(&md, dn, hn), k2, if is_stable(&md, d_pref, h_pref) { "yes" } else { "no" });
    }
}
