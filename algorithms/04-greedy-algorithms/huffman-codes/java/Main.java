// Huffman codes: optimal prefix-free binary codes (Erickson, Algorithms, Section 4.4).
// Usage: java Main.java [TEXT]
// Ties are broken by node id (leaves in sorted symbol order, then merged nodes in creation order).
import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;
import java.util.Map;
import java.util.TreeMap;

public class Main {
    static List<int[]> nodes = new ArrayList<>(); // {frequency, left, right}
    static List<Character> symbols = new ArrayList<>();
    static Map<Character, String> codes = new HashMap<>();

    static int extractMin(List<Integer> active) {
        int best = 0;
        for (int k = 1; k < active.size(); k++) {
            int v = active.get(k), b = active.get(best);
            if (nodes.get(v)[0] < nodes.get(b)[0] || (nodes.get(v)[0] == nodes.get(b)[0] && v < b)) best = k;
        }
        return active.remove(best);
    }

    static void assign(int v, String prefix) {
        int[] nd = nodes.get(v);
        if (nd[1] == -1) codes.put(symbols.get(v), prefix.isEmpty() ? "0" : prefix);
        else { assign(nd[1], prefix + "0"); assign(nd[2], prefix + "1"); }
    }

    public static void main(String[] args) {
        String text = args.length > 0 ? args[0] : "she sells sea shells by the sea shore";
        TreeMap<Character, Integer> count = new TreeMap<>();
        for (char c : text.toCharArray()) count.merge(c, 1, Integer::sum);
        List<Integer> active = new ArrayList<>();
        for (Map.Entry<Character, Integer> e : count.entrySet()) {
            symbols.add(e.getKey());
            nodes.add(new int[] {e.getValue(), -1, -1});
            active.add(nodes.size() - 1);
        }
        while (active.size() > 1) { // merge the two least frequent subtrees
            int x = extractMin(active), y = extractMin(active);
            nodes.add(new int[] {nodes.get(x)[0] + nodes.get(y)[0], x, y});
            active.add(nodes.size() - 1);
        }
        if (!nodes.isEmpty()) assign(active.get(0), "");
        System.out.println("Huffman code for \"" + text + "\"");
        for (int i = 0; i < symbols.size(); i++)
            System.out.printf("  '%c' freq %2d code %s%n", symbols.get(i), nodes.get(i)[0], codes.get(symbols.get(i)));
        StringBuilder bits = new StringBuilder();
        for (char c : text.toCharArray()) bits.append(codes.get(c));
        int width = Math.max(1, 32 - Integer.numberOfLeadingZeros(Math.max(0, symbols.size() - 1)));
        System.out.println("encoded length " + bits.length() + " bits (fixed-length code: " + width * text.length() + " bits)");
        System.out.println("first bits " + bits.substring(0, Math.min(48, bits.length())));
        Map<String, Character> inverse = new HashMap<>();
        codes.forEach((s, c) -> inverse.put(c, s));
        StringBuilder out = new StringBuilder();
        String cur = "";
        for (char b : bits.toString().toCharArray()) {
            cur += b;
            if (inverse.containsKey(cur)) { out.append(inverse.get(cur)); cur = ""; } // prefix-free
        }
        System.out.println("decodes correctly: " + (out.toString().equals(text) ? "yes" : "no"));
    }
}
