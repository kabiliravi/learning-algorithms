// Stable matching: the Gale-Shapley (Boston Pool) algorithm (Erickson, Algorithms, Section 4.5).
// Usage: java Main.java   -- runs built-in instances with doctors and hospitals proposing.
// Preferences are lists of indices, most preferred first.
import java.util.Arrays;

public class Main {
    static int proposals;

    /** Proposer-optimal stable matching: partner of each proposer. */
    static int[] galeShapley(int[][] propPref, int[][] recvPref) {
        int n = propPref.length;
        int[][] rank = new int[n][n]; // rank[r][p]: position of p in r's list
        for (int r = 0; r < n; r++) for (int pos = 0; pos < n; pos++) rank[r][recvPref[r][pos]] = pos;
        int[] next = new int[n], holder = new int[n], partner = new int[n];
        Arrays.fill(holder, -1);
        Arrays.fill(partner, -1);
        proposals = 0;
        while (true) {
            int p = -1;
            for (int i = 0; i < n && p == -1; i++) if (partner[i] == -1) p = i; // lowest free proposer
            if (p == -1) break;
            int r = propPref[p][next[p]++];
            proposals++;
            if (holder[r] == -1) { holder[r] = p; partner[p] = r; }
            else if (rank[r][p] < rank[r][holder[r]]) { partner[holder[r]] = -1; holder[r] = p; partner[p] = r; }
        }
        return partner;
    }

    static int indexOf(int[] a, int x) { for (int i = 0; i < a.length; i++) if (a[i] == x) return i; return -1; }

    /** No doctor d and hospital h prefer each other to their assigned partners. */
    static boolean isStable(int[] matchD, int[][] dPref, int[][] hPref) {
        int[] matchH = new int[matchD.length];
        for (int d = 0; d < matchD.length; d++) matchH[matchD[d]] = d;
        for (int d = 0; d < matchD.length; d++)
            for (int k = 0; k < indexOf(dPref[d], matchD[d]); k++) {
                int h = dPref[d][k];
                if (indexOf(hPref[h], d) < indexOf(hPref[h], matchH[h])) return false;
            }
        return true;
    }

    static String show(int[] m, String dn, String hn) {
        StringBuilder sb = new StringBuilder();
        for (int d = 0; d < m.length; d++) sb.append(d > 0 ? " " : "").append(dn.charAt(d)).append('-').append(hn.charAt(m[d]));
        return sb.toString();
    }

    public static void main(String[] args) {
        System.out.println("Stable matching (Gale-Shapley)");
        String[][] names = {{"ABCD", "WXYZ"}, {"ABC", "XYZ"}};
        int[][][] dPrefs = {{{0, 1, 2, 3}, {0, 2, 1, 3}, {1, 0, 3, 2}, {0, 3, 2, 1}}, {{0, 1, 2}, {1, 2, 0}, {2, 0, 1}}};
        int[][][] hPrefs = {{{3, 2, 1, 0}, {0, 1, 3, 2}, {1, 3, 0, 2}, {2, 0, 1, 3}}, {{1, 2, 0}, {2, 0, 1}, {0, 1, 2}}};
        for (int t = 0; t < 2; t++) {
            String dn = names[t][0], hn = names[t][1];
            System.out.println("doctors " + dn + " hospitals " + hn);
            int[] m = galeShapley(dPrefs[t], hPrefs[t]);
            System.out.println("  doctors propose:   " + show(m, dn, hn) + " (" + proposals + " proposals, stable: " + (isStable(m, dPrefs[t], hPrefs[t]) ? "yes" : "no") + ")");
            int[] mh = galeShapley(hPrefs[t], dPrefs[t]);
            int[] md = new int[mh.length];
            for (int h = 0; h < mh.length; h++) md[mh[h]] = h;
            System.out.println("  hospitals propose: " + show(md, dn, hn) + " (" + proposals + " proposals, stable: " + (isStable(md, dPrefs[t], hPrefs[t]) ? "yes" : "no") + ")");
        }
    }
}
