// All-pairs shortest paths by min-plus ("funny") matrix multiplication with repeated squaring
// (Erickson, Algorithms, Sections 9.6-9.7).
// Usage: go run main.go   -- runs on a built-in directed graph with negative edges.
// D_l[u][v] = shortest walk u ~> v with at most l edges; D_{2l} = D_l (min,+) D_l.
package main

import "fmt"

const (
	N   = 5
	INF = 1 << 40
)

type matrix [N][N]int

var edges = [][3]int{{0, 1, 6}, {0, 2, 7}, {1, 2, 8}, {1, 3, 5}, {1, 4, -4}, {2, 3, -3}, {2, 4, 9}, {3, 1, -2}, {4, 0, 2}, {4, 3, 7}}

func show(d matrix) {
	fmt.Print("       ")
	for v := 0; v < N; v++ {
		fmt.Printf("%5d", v)
	}
	fmt.Println()
	for u := 0; u < N; u++ {
		fmt.Printf("  %3d: ", u)
		for v := 0; v < N; v++ {
			if d[u][v] >= INF/2 {
				fmt.Printf("%5s", "inf")
			} else {
				fmt.Printf("%5d", d[u][v])
			}
		}
		fmt.Println()
	}
}

func funnyMultiply(a, b matrix) matrix { // (a (min,+) b)[u][v] = min over x of a[u][x] + b[x][v]
	var c matrix
	for u := 0; u < N; u++ {
		for v := 0; v < N; v++ {
			c[u][v] = INF
			for x := 0; x < N; x++ {
				if a[u][x] < INF/2 && b[x][v] < INF/2 && a[u][x]+b[x][v] < c[u][v] {
					c[u][v] = a[u][x] + b[x][v]
				}
			}
		}
	}
	return c
}

func main() {
	var d matrix
	for u := 0; u < N; u++ {
		for v := 0; v < N; v++ {
			if u != v {
				d[u][v] = INF
			}
		}
	}
	for _, e := range edges {
		d[e[0]][e[1]] = e[2]
	}
	fmt.Printf("Min-plus repeated squaring on V=%d, E=%d\n", N, len(edges))
	fmt.Println("D_1 (at most 1 edge):")
	show(d)
	length := 1
	for length < N-1 {
		d = funnyMultiply(d, d)
		length *= 2
		fmt.Printf("D_%d (at most %d edges):\n", length, length)
		show(d)
	}
	fmt.Printf("%d >= V-1 = %d, so D_%d holds the shortest-path distances\n", length, N-1, length)
}
