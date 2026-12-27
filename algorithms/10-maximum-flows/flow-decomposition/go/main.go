// Flow decomposition: every (s,t)-flow is a sum of at most E path flows and cycle flows
// (Erickson, Algorithms, Section 10.5).
// Usage: go run main.go   -- decomposes a built-in feasible flow (s = 0, t = 5) that contains a cycle.
package main

import (
	"fmt"
	"strconv"
	"strings"
)

const N, S, T = 6, 0, 5

var flow = [][3]int{{0, 1, 5}, {0, 2, 3}, {1, 2, 1}, {1, 3, 4}, {2, 4, 6}, {3, 2, 2}, {3, 5, 6}, {4, 3, 4}, {4, 5, 2}}
var f [N][N]int

func out(v int) int {
	s := 0
	for w := 0; w < N; w++ {
		s += f[v][w]
	}
	return s
}

func main() {
	for _, e := range flow {
		f[e[0]][e[1]] = e[2]
	}
	fmt.Printf("Decomposing a flow of value %d on %d edges (s=%d, t=%d)\n", out(S), len(flow), S, T)
	pieces := 0
	for {
		start := S
		if out(S) == 0 {
			start = -1
			for v := 0; v < N && start == -1; v++ {
				if out(v) > 0 {
					start = v
				}
			}
			if start == -1 {
				break
			}
		}
		walk := []int{start}
		pos := map[int]int{start: 0}
		kind := ""
		for kind == "" {
			u := walk[len(walk)-1]
			if u == T && start == S {
				kind = "path"
				break
			}
			v := 0
			for f[u][v] == 0 { // follow any edge that carries flow
				v++
			}
			if p, ok := pos[v]; ok { // closed a directed cycle
				walk = append(append([]int{}, walk[p:]...), v)
				kind = "cycle"
			} else {
				pos[v] = len(walk)
				walk = append(walk, v)
			}
		}
		b := 1 << 60
		for i := 0; i+1 < len(walk); i++ {
			if f[walk[i]][walk[i+1]] < b {
				b = f[walk[i]][walk[i+1]]
			}
		}
		for i := 0; i+1 < len(walk); i++ {
			f[walk[i]][walk[i+1]] -= b
		}
		pieces++
		ws := make([]string, len(walk))
		for i, v := range walk {
			ws[i] = strconv.Itoa(v)
		}
		fmt.Printf("  %-5s %s carries %d\n", kind, strings.Join(ws, " -> "), b)
	}
	fmt.Printf("%d pieces (at most E = %d); each removal zeroes at least one edge\n", pieces, len(flow))
}
