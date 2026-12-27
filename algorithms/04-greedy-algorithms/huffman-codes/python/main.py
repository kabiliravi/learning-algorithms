"""Huffman codes: optimal prefix-free binary codes (Erickson, Algorithms, Section 4.4).

Usage: python main.py [TEXT]
Ties are broken by node id (leaves in sorted symbol order, then merged nodes in creation order)
so every language builds the same tree.
"""
import sys


def huffman(text: str):
    symbols = sorted(set(text))
    freq = [text.count(c) for c in symbols]
    # node id -> [frequency, left child, right child]; leaves have children -1
    nodes = [[f, -1, -1] for f in freq]
    active = list(range(len(nodes)))

    def extract_min() -> int:
        best = min(active, key=lambda v: (nodes[v][0], v))
        active.remove(best)
        return best

    while len(active) > 1:              # merge the two least frequent subtrees
        x = extract_min()
        y = extract_min()
        nodes.append([nodes[x][0] + nodes[y][0], x, y])
        active.append(len(nodes) - 1)
    codes = {}

    def assign(v: int, prefix: str) -> None:
        if nodes[v][1] == -1:
            codes[symbols[v]] = prefix or "0"   # a one-symbol alphabet still needs one bit
        else:
            assign(nodes[v][1], prefix + "0")
            assign(nodes[v][2], prefix + "1")

    if nodes:
        assign(active[0], "")
    return symbols, freq, codes


def decode(bits: str, codes: dict) -> str:
    inverse = {c: s for s, c in codes.items()}
    out, cur = [], ""
    for b in bits:
        cur += b
        if cur in inverse:                # prefix-free: the first match is the right one
            out.append(inverse[cur])
            cur = ""
    return "".join(out)


def main() -> None:
    text = sys.argv[1] if len(sys.argv) > 1 else "she sells sea shells by the sea shore"
    symbols, freq, codes = huffman(text)
    print(f'Huffman code for "{text}"')
    for s, f in zip(symbols, freq):
        print(f"  '{s}' freq {f:>2} code {codes[s]}")
    bits = "".join(codes[c] for c in text)
    fixed = max(1, (len(symbols) - 1).bit_length()) * len(text)
    print(f"encoded length {len(bits)} bits (fixed-length code: {fixed} bits)")
    print(f"first bits {bits[:48]}")
    print(f"decodes correctly: {'yes' if decode(bits, codes) == text else 'no'}")


if __name__ == "__main__":
    main()
