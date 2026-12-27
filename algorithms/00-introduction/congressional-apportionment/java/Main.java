// Huntington-Hill congressional apportionment (Erickson, Algorithms, Section 0.3).
// Usage: java Main.java [R]   -- R = total number of seats (default 30).
public class Main {
    static final String[] STATES = {"Alpha", "Bravo", "Charlie", "Delta", "Echo", "Foxtrot"};
    static final long[] POP = {4802982, 721523, 6392017, 2915918, 37253956, 1052567};

    static double priority(long pop, int reps) { return pop / Math.sqrt((double) reps * (reps + 1)); }

    static int[] apportion(long[] pop, int seats, boolean log) {
        int n = pop.length;
        int[] rep = new int[n];
        java.util.Arrays.fill(rep, 1); // every state gets its first representative
        for (int seat = n + 1; seat <= seats; seat++) {
            int best = 0; // EXTRACTMAX by linear scan (ties -> lowest index)
            for (int s = 1; s < n; s++) if (priority(pop[s], rep[s]) > priority(pop[best], rep[best])) best = s;
            if (log) System.out.printf("  seat %2d -> %-8s priority %d%n", seat, STATES[best], (long) Math.floor(priority(pop[best], rep[best])));
            rep[best]++;
        }
        return rep;
    }

    public static void main(String[] args) {
        int seats = args.length > 0 ? Integer.parseInt(args[0]) : 30;
        System.out.println("Huntington-Hill apportionment of " + seats + " seats");
        int[] rep = apportion(POP, seats, true);
        long total = 0;
        for (long p : POP) total += p;
        for (int i = 0; i < STATES.length; i++) {
            long quota = POP[i] * seats * 1000 / total; // exact quota x 1000
            System.out.printf("%-8s pop %9d quota %d.%03d seats %d%n", STATES[i], POP[i], quota / 1000, quota % 1000, rep[i]);
        }
    }
}
