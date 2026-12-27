// Huffman codes: optimal prefix-free binary codes (Erickson, Algorithms, Section 4.4).
// Usage: go run main.go [TEXT]
// Ties are broken by node id (leaves in sorted symbol order, then merged nodes in creation order).
package main

import (
	"fmt"
	"math/bits"
	"os"
	"sort"
	"strings"
)

type node struct{ freq, left, right int }

func huffman(text string) ([]byte, []int, map[byte]string) {
	count := map[byte]int{}
	for i := 0; i < len(text); i++ {
		count[text[i]]++
	}
	var symbols []byte
	for c := range count {
		symbols = append(symbols, c)
	}
	sort.Slice(symbols, func(a, b int) bool { return symbols[a] < symbols[b] })
	freq := make([]int, len(symbols))
	var nodes []node
	var active []int
	for i, c := range symbols {
		freq[i] = count[c]
		nodes = append(nodes, node{freq[i], -1, -1})
		active = append(active, i)
	}
	extractMin := func() int {
		best := 0
		for k := 1; k < len(active); k++ {
			v, b := active[k], active[best]
			if nodes[v].freq < nodes[b].freq || (nodes[v].freq == nodes[b].freq && v < b) {
				best = k
			}
		}
		v := active[best]
		active = append(active[:best], active[best+1:]...)
		return v
	}
	for len(active) > 1 { // merge the two least frequent subtrees
		x := extractMin()
		y := extractMin()
		nodes = append(nodes, node{nodes[x].freq + nodes[y].freq, x, y})
		active = append(active, len(nodes)-1)
	}
	codes := map[byte]string{}
	var assign func(v int, prefix string)
	assign = func(v int, prefix string) {
		if nodes[v].left == -1 {
			if prefix == "" {
				prefix = "0" // a one-symbol alphabet still needs one bit
			}
			codes[symbols[v]] = prefix
			return
		}
		assign(nodes[v].left, prefix+"0")
		assign(nodes[v].right, prefix+"1")
	}
	if len(nodes) > 0 {
		assign(active[0], "")
	}
	return symbols, freq, codes
}

func decode(bitstr string, codes map[byte]string) string {
	inverse := map[string]byte{}
	for s, c := range codes {
		inverse[c] = s
	}
	var out []byte
	cur := ""
	for i := 0; i < len(bitstr); i++ {
		cur += string(bitstr[i])
		if s, ok := inverse[cur]; ok { // prefix-free: the first match is the right one
			out = append(out, s)
			cur = ""
		}
	}
	return string(out)
}

func main() {
	text := "she sells sea shells by the sea shore"
	if len(os.Args) > 1 {
		text = os.Args[1]
	}
	symbols, freq, codes := huffman(text)
	fmt.Printf("Huffman code for \"%s\"\n", text)
	for i, s := range symbols {
		fmt.Printf("  '%c' freq %2d code %s\n", s, freq[i], codes[s])
	}
	var sb strings.Builder
	for i := 0; i < len(text); i++ {
		sb.WriteString(codes[text[i]])
	}
	encoded := sb.String()
	width := bits.Len(uint(len(symbols) - 1))
	if width < 1 {
		width = 1
	}
	fmt.Printf("encoded length %d bits (fixed-length code: %d bits)\n", len(encoded), width*len(text))
	first := encoded
	if len(first) > 48 {
		first = first[:48]
	}
	fmt.Printf("first bits %s\n", first)
	ok := "no"
	if decode(encoded, codes) == text {
		ok = "yes"
	}
	fmt.Printf("decodes correctly: %s\n", ok)
}
