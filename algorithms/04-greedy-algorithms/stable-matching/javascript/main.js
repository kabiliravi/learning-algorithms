// Stable matching: the Gale-Shapley (Boston Pool) algorithm (Erickson, Algorithms, Section 4.5).
// Usage: node main.js   -- runs built-in instances with doctors and hospitals proposing.
// Preferences are lists of indices, most preferred first.

// Proposer-optimal stable matching. Returns [partner of each proposer, number of proposals].
function galeShapley(propPref, recvPref) {
  const n = propPref.length;
  const rank = recvPref.map((list) => { const r = new Array(n); list.forEach((p, pos) => (r[p] = pos)); return r; });
  const next = new Array(n).fill(0), holder = new Array(n).fill(-1), partner = new Array(n).fill(-1);
  let proposals = 0;
  for (;;) {
    const p = partner.indexOf(-1); // any free proposer works; take the lowest index
    if (p === -1) break;
    const r = propPref[p][next[p]++];
    proposals++;
    if (holder[r] === -1) { holder[r] = p; partner[p] = r; }
    else if (rank[r][p] < rank[r][holder[r]]) { partner[holder[r]] = -1; holder[r] = p; partner[p] = r; }
  }
  return [partner, proposals];
}

// No doctor d and hospital h prefer each other to their assigned partners.
function isStable(matchD, dPref, hPref) {
  const matchH = [];
  matchD.forEach((h, d) => (matchH[h] = d));
  for (let d = 0; d < matchD.length; d++) {
    for (const h of dPref[d].slice(0, dPref[d].indexOf(matchD[d]))) {
      if (hPref[h].indexOf(d) < hPref[h].indexOf(matchH[h])) return false;
    }
  }
  return true;
}

const show = (m, dn, hn) => m.map((h, d) => `${dn[d]}-${hn[h]}`).join(" ");
console.log("Stable matching (Gale-Shapley)");
const instances = [
  ["ABCD", "WXYZ", [[0, 1, 2, 3], [0, 2, 1, 3], [1, 0, 3, 2], [0, 3, 2, 1]], [[3, 2, 1, 0], [0, 1, 3, 2], [1, 3, 0, 2], [2, 0, 1, 3]]],
  ["ABC", "XYZ", [[0, 1, 2], [1, 2, 0], [2, 0, 1]], [[1, 2, 0], [2, 0, 1], [0, 1, 2]]],
];
for (const [dn, hn, dPref, hPref] of instances) {
  console.log(`doctors ${dn} hospitals ${hn}`);
  let [m, k] = galeShapley(dPref, hPref);
  console.log(`  doctors propose:   ${show(m, dn, hn)} (${k} proposals, stable: ${isStable(m, dPref, hPref) ? "yes" : "no"})`);
  const [mh, k2] = galeShapley(hPref, dPref);
  const md = [];
  mh.forEach((d, h) => (md[d] = h));
  console.log(`  hospitals propose: ${show(md, dn, hn)} (${k2} proposals, stable: ${isStable(md, dPref, hPref) ? "yes" : "no"})`);
}
