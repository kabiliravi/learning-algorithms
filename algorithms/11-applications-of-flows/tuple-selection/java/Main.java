// Tuple selection: exam scheduling with classes, rooms, time slots, and proctors as a
// layered flow network (Erickson, Algorithms, Section 11.4).
// Usage: java Main.java   -- schedules a built-in instance.
// Layers: s -> class (1) -> big-enough room (1) -> (room, slot) (1) -> (available proctor, slot) (1)
// -> proctor (1 per slot) -> t (LOAD).
import java.util.List;

public class Main {
    static final int[] ENROLL = {30, 60, 45, 20}, ROOM_CAP = {50, 70, 25};
    static final int[][] AVAIL = {{0}, {0, 1}, {1}};
    static final int SLOTS = 2, LOAD = 2;
    static final int C = ENROLL.length, R = ROOM_CAP.length, P = AVAIL.length;

    static int cls(int i) { return 1 + i; }
    static int room(int j) { return 1 + C + j; }
    static int rs(int j, int k) { return 1 + C + R + j * SLOTS + k; }
    static int ps(int q, int k) { return 1 + C + R + R * SLOTS + q * SLOTS + k; }
    static int proc(int q) { return 1 + C + R + R * SLOTS + P * SLOTS + q; }

    static int[][] matrix(int n) { return new int[n][n]; }

    /** Edmonds-Karp on a capacity matrix; cap becomes the residual matrix. */
    static int maxFlow(int[][] cap, int s, int t) {
        int n = cap.length, total = 0;
        while (true) {
            int[] parent = new int[n];
            java.util.Arrays.fill(parent, -1);
            parent[s] = s;
            int[] queue = new int[n];
            int head = 0, tail = 0;
            queue[tail++] = s;
            while (head < tail) {
                int u = queue[head++];
                for (int v = 0; v < n; v++) if (cap[u][v] > 0 && parent[v] == -1) { parent[v] = u; queue[tail++] = v; }
            }
            if (parent[t] == -1) return total;
            int b = Integer.MAX_VALUE;
            for (int v = t; v != s; v = parent[v]) b = Math.min(b, cap[parent[v]][v]);
            for (int v = t; v != s; v = parent[v]) { cap[parent[v]][v] -= b; cap[v][parent[v]] += b; }
            total += b;
        }
    }

    /** Vertices reachable from s in the residual graph (the source side of a minimum cut). */
    static boolean[] reachable(int[][] cap, int s) {
        boolean[] reach = new boolean[cap.length];
        java.util.ArrayDeque<Integer> stack = new java.util.ArrayDeque<>();
        reach[s] = true;
        stack.push(s);
        while (!stack.isEmpty()) {
            int u = stack.pop();
            for (int v = 0; v < cap.length; v++) if (cap[u][v] > 0 && !reach[v]) { reach[v] = true; stack.push(v); }
        }
        return reach;
    }

    /** Follows one unit of flow from "from" to "to", consuming it. */
    static java.util.List<Integer> walk(int[][] flow, int from, int to) {
        java.util.List<Integer> path = new java.util.ArrayList<>();
        path.add(from);
        for (int u = from; u != to;) {
            int v = 0;
            while (flow[u][v] <= 0) v++;
            flow[u][v]--;
            path.add(v);
            u = v;
        }
        return path;
    }

    static String join(java.util.List<?> a, String sep) {
        StringBuilder sb = new StringBuilder();
        for (int i = 0; i < a.size(); i++) sb.append(i > 0 ? sep : "").append(a.get(i));
        return sb.toString();
    }

    public static void main(String[] args) {
        int n = 1 + C + R + R * SLOTS + P * SLOTS + P + 1, s = 0, t = n - 1;
        int[][] cap = matrix(n);
        for (int i = 0; i < C; i++) {
            cap[s][cls(i)] = 1;
            for (int j = 0; j < R; j++) if (ROOM_CAP[j] >= ENROLL[i]) cap[cls(i)][room(j)] = 1;
        }
        for (int j = 0; j < R; j++)
            for (int k = 0; k < SLOTS; k++) {
                cap[room(j)][rs(j, k)] = 1; // room j hosts one exam per slot
                for (int q = 0; q < P; q++) for (int a : AVAIL[q]) if (a == k) cap[rs(j, k)][ps(q, k)] = 1;
            }
        for (int q = 0; q < P; q++) {
            for (int k = 0; k < SLOTS; k++) cap[ps(q, k)][proc(q)] = 1; // proctor q works one exam per slot
            cap[proc(q)][t] = LOAD;
        }
        int[][] orig = new int[n][];
        for (int u = 0; u < n; u++) orig[u] = cap[u].clone();
        int scheduled = maxFlow(cap, s, t);
        int[][] flow = matrix(n);
        for (int u = 0; u < n; u++) for (int v = 0; v < n; v++) flow[u][v] = Math.max(0, orig[u][v] - cap[u][v]);
        System.out.println("Exam scheduling: " + C + " classes, " + R + " rooms, " + SLOTS + " slots, " + P + " proctors (load <= " + LOAD + ")");
        System.out.println("exams scheduled = max flow = " + scheduled + " of " + C);
        for (int i = 0; i < C; i++) {
            if (flow[s][cls(i)] == 0) { System.out.println("  class " + i + " (" + ENROLL[i] + " students): cannot be scheduled"); continue; }
            List<Integer> path = walk(flow, cls(i), t); // follow this class's unit of flow
            int j = path.get(1) - room(0), k = (path.get(2) - rs(0, 0)) % SLOTS, q = (path.get(3) - ps(0, 0)) / SLOTS;
            System.out.println("  class " + i + " (" + ENROLL[i] + " students): room " + j + " (" + ROOM_CAP[j] + " seats), slot " + k + ", proctor " + q);
        }
    }
}
