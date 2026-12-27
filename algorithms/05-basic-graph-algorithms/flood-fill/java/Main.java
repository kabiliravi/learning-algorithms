// Flood fill as a graph reduction: pixels are vertices, 4-neighbors of the same color are edges
// (Erickson, Algorithms, Section 5.7).
// Usage: java Main.java [ROW COL]   -- fill the region containing pixel (ROW, COL) with '*'.
import java.util.ArrayDeque;
import java.util.Deque;

public class Main {
    /** Recolor the 4-connected region of (r, c); returns the number of pixels changed. */
    static int floodFill(char[][] img, int r, int c, char color) {
        char old = img[r][c];
        if (old == color) return 0;
        Deque<int[]> stack = new ArrayDeque<>();
        stack.push(new int[] {r, c});
        int changed = 0;
        while (!stack.isEmpty()) { // whatever-first search on the implicit grid graph
            int[] p = stack.pop();
            int i = p[0], j = p[1];
            if (i >= 0 && i < img.length && j >= 0 && j < img[0].length && img[i][j] == old) {
                img[i][j] = color;
                changed++;
                stack.push(new int[] {i - 1, j});
                stack.push(new int[] {i + 1, j});
                stack.push(new int[] {i, j - 1});
                stack.push(new int[] {i, j + 1});
            }
        }
        return changed;
    }

    public static void main(String[] args) {
        String[] image = {"..##......", ".#..#..##.", ".#..#.#..#", "..##..#..#", "......#.#.", ".###...#.."};
        int[][] seeds = args.length == 2 ? new int[][] {{Integer.parseInt(args[0]), Integer.parseInt(args[1]), '*'}}
            : new int[][] {{1, 2, '*'}, {2, 7, 'o'}, {0, 0, '~'}};
        char[][] img = new char[image.length][];
        for (int i = 0; i < image.length; i++) img[i] = image[i].toCharArray();
        System.out.println("Flood fill");
        System.out.println("before:");
        for (char[] row : img) System.out.println("  " + new String(row));
        for (int[] s : seeds) System.out.println("fill (" + s[0] + "," + s[1] + ") with '" + (char) s[2] + "': " + floodFill(img, s[0], s[1], (char) s[2]) + " pixels");
        System.out.println("after:");
        for (char[] row : img) System.out.println("  " + new String(row));
    }
}
