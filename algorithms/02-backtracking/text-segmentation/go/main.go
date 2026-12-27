// Text segmentation (interpunctio verborum) by backtracking (Erickson, Algorithms, Section 2.5).
// Usage: go run main.go [TEXT]   -- splits TEXT into words of the built-in dictionary.
package main

import (
	"fmt"
	"os"
	"strings"
)

var words = map[string]bool{}
var calls int

func init() {
	for _, w := range strings.Fields("a and art at bot both ear earth hand hands he hear heart pin sat saturn spin than turn urn urns") {
		words[w] = true
	}
}

// splittable returns the words that spell s[i:] and true, or nil and false.
func splittable(s string, i int) ([]string, bool) {
	calls++
	if i == len(s) {
		return []string{}, true
	}
	for j := i + 1; j <= len(s); j++ {
		if words[s[i:j]] {
			if rest, ok := splittable(s, j); ok {
				return append([]string{s[i:j]}, rest...), true
			}
		}
	}
	return nil, false
}

// countSplits returns the number of different ways to split s[i:] into words.
func countSplits(s string, i int) int {
	if i == len(s) {
		return 1
	}
	total := 0
	for j := i + 1; j <= len(s); j++ {
		if words[s[i:j]] {
			total += countSplits(s, j)
		}
	}
	return total
}

func main() {
	fmt.Println("Text segmentation (backtracking)")
	texts := []string{"bothearthandsaturnspin", "heartsatspin", "earthurnsx", ""}
	if len(os.Args) > 1 {
		texts = []string{os.Args[1]}
	}
	for _, s := range texts {
		calls = 0
		shown := "not splittable"
		if w, ok := splittable(s, 0); ok {
			shown = strings.Join(w, " ")
		}
		fmt.Printf("\"%s\": %s (%d calls, %d segmentations)\n", s, shown, calls, countSplits(s, 0))
	}
}
