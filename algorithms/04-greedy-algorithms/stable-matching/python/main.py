"""Stable matching: the Gale-Shapley (Boston Pool) algorithm (Erickson, Algorithms, Section 4.5).

Usage: python main.py   -- runs built-in instances with doctors and hospitals proposing.
Preferences are lists of indices, most preferred first.
"""


def gale_shapley(prop_pref: list[list[int]], recv_pref: list[list[int]]) -> tuple[list[int], int]:
    """Proposer-optimal stable matching. Returns (partner of each proposer, number of proposals)."""
    n = len(prop_pref)
    rank = [[0] * n for _ in range(n)]            # rank[r][p]: position of p in r's list
    for r in range(n):
        for pos, p in enumerate(recv_pref[r]):
            rank[r][p] = pos
    nxt = [0] * n                                 # next receiver each proposer will ask
    holder = [-1] * n                             # proposer tentatively accepted by each receiver
    partner = [-1] * n
    proposals = 0
    while True:
        free = [p for p in range(n) if partner[p] == -1]
        if not free:
            break
        p = free[0]                                # any free proposer works; take the lowest index
        r = prop_pref[p][nxt[p]]
        nxt[p] += 1
        proposals += 1
        if holder[r] == -1:
            holder[r], partner[p] = p, r
        elif rank[r][p] < rank[r][holder[r]]:      # r trades up; the old proposer is free again
            partner[holder[r]] = -1
            holder[r], partner[p] = p, r
    return partner, proposals


def is_stable(match_d: list[int], d_pref, h_pref) -> bool:
    """No doctor d and hospital h prefer each other to their assigned partners."""
    n = len(match_d)
    match_h = [0] * n
    for d, h in enumerate(match_d):
        match_h[h] = d
    for d in range(n):
        for h in d_pref[d][:d_pref[d].index(match_d[d])]:      # hospitals d prefers to its own
            if h_pref[h].index(d) < h_pref[h].index(match_h[h]):
                return False
    return True


def show(match_d: list[int], dn: str, hn: str) -> str:
    return " ".join(f"{dn[d]}-{hn[h]}" for d, h in enumerate(match_d))


def main() -> None:
    print("Stable matching (Gale-Shapley)")
    instances = [
        ("ABCD", "WXYZ", [[0, 1, 2, 3], [0, 2, 1, 3], [1, 0, 3, 2], [0, 3, 2, 1]],
         [[3, 2, 1, 0], [0, 1, 3, 2], [1, 3, 0, 2], [2, 0, 1, 3]]),
        ("ABC", "XYZ", [[0, 1, 2], [1, 2, 0], [2, 0, 1]], [[1, 2, 0], [2, 0, 1], [0, 1, 2]]),
    ]
    for dn, hn, d_pref, h_pref in instances:
        print(f"doctors {dn} hospitals {hn}")
        m, k = gale_shapley(d_pref, h_pref)
        print(f"  doctors propose:   {show(m, dn, hn)} ({k} proposals, stable: {'yes' if is_stable(m, d_pref, h_pref) else 'no'})")
        mh, k = gale_shapley(h_pref, d_pref)
        md = [0] * len(mh)
        for h, d in enumerate(mh):
            md[d] = h
        print(f"  hospitals propose: {show(md, dn, hn)} ({k} proposals, stable: {'yes' if is_stable(md, d_pref, h_pref) else 'no'})")


if __name__ == "__main__":
    main()
