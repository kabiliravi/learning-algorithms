// Edit distance (Levenshtein) by dynamic programming (Erickson, Algorithms, Section 3.7).
// Usage: java Main.java [A B]   -- prints the distance and an optimal alignment.
public class Main {
    static int diff(char x, char y) { return x != y ? 1 : 0; }

    /** e[i][j] = minimum edits turning a[:i] into b[:j]. */
    static int[][] editDistance(String a, String b) {
        int m = a.length(), n = b.length();
        int[][] e = new int[m + 1][n + 1];
        for (int i = 0; i <= m; i++) e[i][0] = i;
        for (int j = 0; j <= n; j++) e[0][j] = j;
        for (int i = 1; i <= m; i++) // row-major order: up, left and diagonal are ready
            for (int j = 1; j <= n; j++)
                e[i][j] = Math.min(Math.min(e[i][j - 1] + 1, e[i - 1][j] + 1), e[i - 1][j - 1] + diff(a.charAt(i - 1), b.charAt(j - 1)));
        return e;
    }

    /** Walk back from (m, n), preferring diagonal, then deletion, then insertion. */
    static String[] alignment(String a, String b, int[][] e) {
        StringBuilder top = new StringBuilder(), bot = new StringBuilder();
        int i = a.length(), j = b.length();
        while (i > 0 || j > 0) {
            if (i > 0 && j > 0 && e[i][j] == e[i - 1][j - 1] + diff(a.charAt(i - 1), b.charAt(j - 1))) {
                top.append(a.charAt(--i)); bot.append(b.charAt(--j));
            } else if (i > 0 && e[i][j] == e[i - 1][j] + 1) {
                top.append(a.charAt(--i)); bot.append('-');
            } else {
                top.append('-'); bot.append(b.charAt(--j));
            }
        }
        return new String[] {top.reverse().toString(), bot.reverse().toString()};
    }

    static void printTable(String a, String b, int[][] e) {
        StringBuilder sb = new StringBuilder("      ");
        for (char c : b.toCharArray()) sb.append(String.format("%3c", c));
        System.out.println(sb);
        for (int i = 0; i <= a.length(); i++) {
            sb = new StringBuilder(String.format("%3s", i > 0 ? String.valueOf(a.charAt(i - 1)) : ""));
            for (int v : e[i]) sb.append(String.format("%3d", v));
            System.out.println(sb);
        }
    }

    public static void main(String[] args) {
        System.out.println("Edit distance");
        String[][] pairs = args.length == 2 ? new String[][] {{args[0], args[1]}}
            : new String[][] {{"FOOD", "MONEY"}, {"ALGORITHM", "ALTRUISTIC"}, {"KITTEN", "SITTING"}, {"", "ABC"}};
        for (int t = 0; t < pairs.length; t++) {
            String a = pairs[t][0], b = pairs[t][1];
            int[][] e = editDistance(a, b);
            String[] al = alignment(a, b, e);
            System.out.println(a + " -> " + b + ": distance " + e[a.length()][b.length()]);
            System.out.println("  " + al[0] + "\n  " + al[1]);
            if (t == 0) printTable(a, b, e);
        }
    }
}
