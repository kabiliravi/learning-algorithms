// Bellman-Ford shortest paths with negative edges and negative-cycle detection
// (Erickson, Algorithms, Section 8.7).
// Usage: go run main.go   -- runs on two built-in graphs (source 0).
// Each pass relaxes every tense edge (in input order); after i passes dist(v) is at most the
// length of the shortest walk to v with at most i edges. V-1 passes suffice unless a negative
// cycle is reachable, in which case some edge is still tense afterward.
package main

import (
	"fmt"
	"strconv"
	"strings"
)

const N = 5

var good = [][3]int{{0, 1, 6}, {0, 2, 7}, {1, 2, 8}, {1, 3, 5}, {1, 4, -4}, {2, 3, -3}, {2, 4, 9}, {3, 1, -2}, {4, 0, 2}, {4, 3, 7}}
var bad = [][3]int{{0, 1, 6}, {0, 2, 7}, {1, 2, 8}, {1, 3, 5}, {1, 4, -4}, {2, 3, -3}, {2, 4, 9}, {3, 1, -2}, {4, 0, 2}, {4, 3, 1}}

func show(dist []int, finite []bool) string {
	s := make([]string, N)
	for i := range dist {
		if finite[i] {
			s[i] = strconv.Itoa(dist[i])
		} else {
			s[i] = "inf"
		}
	}
	return "[" + strings.Join(s, ", ") + "]"
}

func bellmanFord(name string, edges [][3]int, s int) {
	fmt.Printf("%s: V=%d, E=%d, source %d\n", name, N, len(edges), s)
	dist := make([]int, N)
	finite := make([]bool, N) // false = infinity
	pred := make([]int, N)
	predW := make([]int, N)
	for i := range pred {
		pred[i] = -1
	}
	dist[s], finite[s] = 0, true
	tense := func(u, v, w int) bool { return finite[u] && (!finite[v] || dist[u]+w < dist[v]) }
	for i := 1; i < N; i++ {
		changed := false
		for _, e := range edges {
			u, v, w := e[0], e[1], e[2]
			if tense(u, v, w) { // relax the tense edge u->v
				dist[v], finite[v], pred[v], predW[v] = dist[u]+w, true, u, w
				changed = true
			}
		}
		fmt.Printf("  pass %d: %s\n", i, show(dist, finite))
		if !changed {
			fmt.Println("  no tense edges left; stopping early")
			break
		}
	}
	for _, e := range edges { // one more pass: anything still tense?
		u, v, w := e[0], e[1], e[2]
		if !tense(u, v, w) {
			continue
		}
		pred[v], predW[v] = u, w
		x := v
		for k := 0; k < N; k++ { // walk back V times to land on the cycle
			x = pred[x]
		}
		cycle := []string{strconv.Itoa(x)}
		length := predW[x]
		for y := pred[x]; y != x; y = pred[y] {
			cycle = append([]string{strconv.Itoa(y)}, cycle...)
			length += predW[y]
		}
		cycle = append([]string{strconv.Itoa(x)}, cycle...)
		fmt.Printf("  edge %d->%d still tense: negative cycle %s (length %d)\n", u, v, strings.Join(cycle, " -> "), length)
		return
	}
	ps := make([]string, N)
	for i, p := range pred {
		ps[i] = strconv.Itoa(p)
	}
	fmt.Printf("  shortest distances %s, predecessors [%s]\n", show(dist, finite), strings.Join(ps, ", "))
}

func main() {
	bellmanFord("graph A", good, 0)
	bellmanFord("graph B", bad, 0)
}
