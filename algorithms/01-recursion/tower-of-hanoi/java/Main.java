// Tower of Hanoi (Erickson, Algorithms, Section 1.3).
// Usage: java Main.java [N]   -- prints the moves for N disks (default 3).
import java.util.ArrayList;
import java.util.List;

public class Main {
    record Move(int disk, char src, char dst) {}

    static void hanoi(int n, char src, char dst, char tmp, List<Move> moves) {
        if (n > 0) {
            hanoi(n - 1, src, tmp, dst, moves); // move the n-1 smaller disks out of the way
            moves.add(new Move(n, src, dst));   // move the largest disk
            hanoi(n - 1, tmp, dst, src, moves); // move the smaller disks back on top
        }
    }

    public static void main(String[] args) {
        int n = args.length > 0 ? Integer.parseInt(args[0]) : 3;
        List<Move> moves = new ArrayList<>();
        hanoi(n, 'A', 'C', 'B', moves);
        System.out.println("Tower of Hanoi with " + n + " disks: " + moves.size() + " moves");
        for (int i = 0; i < moves.size() && i < 32; i++) {
            Move m = moves.get(i);
            System.out.println("  move disk " + m.disk() + " from " + m.src() + " to " + m.dst());
        }
        if (moves.size() > 32) System.out.println("  ...");
        for (int k = 1; k <= 10; k++) {
            List<Move> m = new ArrayList<>();
            hanoi(k, 'A', 'C', 'B', m);
            System.out.println("T(" + k + ") = " + m.size() + " = 2^" + k + " - 1");
        }
    }
}
