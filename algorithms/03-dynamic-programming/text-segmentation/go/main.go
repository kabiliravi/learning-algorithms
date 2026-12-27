// Text segmentation by dynamic programming (Erickson, Algorithms, Section 3.3).
// Usage: go run main.go [TEXT]   -- splits TEXT into words of the built-in dictionary.
package main

import (
	"fmt"
	"os"
	"strings"
)

var words = map[string]bool{}

func init() {
	for _, w := range strings.Fields("a and art at bot both ear earth hand hands he hear heart pin sat saturn spin than turn urn urns") {
		words[w] = true
	}
}

// segment fills split[i] (can s[i:] be split?) and count[i] from right to left.
func segment(s string) ([]string, bool, int64) {
	n := len(s)
	split := make([]bool, n+1)
	count := make([]int64, n+1)
	split[n], count[n] = true, 1
	for i := n - 1; i >= 0; i-- { // each entry depends only on entries to its right
		for j := i + 1; j <= n; j++ {
			if words[s[i:j]] {
				split[i] = split[i] || split[j]
				count[i] += count[j]
			}
		}
	}
	if !split[0] {
		return nil, false, 0
	}
	var out []string
	for i := 0; i < n; { // reconstruct: shortest valid first word
		j := i + 1
		for !(words[s[i:j]] && split[j]) {
			j++
		}
		out = append(out, s[i:j])
		i = j
	}
	return out, true, count[0]
}

func main() {
	fmt.Println("Text segmentation (dynamic programming)")
	texts := []string{"bothearthandsaturnspin", "heartsatspin", "earthurnsx", "", strings.Repeat("heart", 12)}
	if len(os.Args) > 1 {
		texts = []string{os.Args[1]}
	}
	for _, s := range texts {
		w, ok, count := segment(s)
		shown := "not splittable"
		if ok {
			shown = strings.Join(w, " ")
		}
		fmt.Printf("\"%s\": %s (%d segmentations)\n", s, shown, count)
	}
}
