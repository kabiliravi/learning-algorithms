// Text segmentation by dynamic programming (Erickson, Algorithms, Section 3.3).
// Usage: java Main.java [TEXT]   -- splits TEXT into words of the built-in dictionary.
import java.util.ArrayList;
import java.util.List;
import java.util.Set;

public class Main {
    static final Set<String> WORDS = Set.of("a", "and", "art", "at", "bot", "both", "ear", "earth", "hand", "hands",
        "he", "hear", "heart", "pin", "sat", "saturn", "spin", "than", "turn", "urn", "urns");

    public static void main(String[] args) {
        System.out.println("Text segmentation (dynamic programming)");
        String[] texts = args.length > 0 ? new String[] {args[0]}
            : new String[] {"bothearthandsaturnspin", "heartsatspin", "earthurnsx", "", "heart".repeat(12)};
        for (String s : texts) {
            int n = s.length();
            boolean[] split = new boolean[n + 1];
            long[] count = new long[n + 1];
            split[n] = true;
            count[n] = 1;
            for (int i = n - 1; i >= 0; i--) { // each entry depends only on entries to its right
                for (int j = i + 1; j <= n; j++) {
                    if (WORDS.contains(s.substring(i, j))) { split[i] |= split[j]; count[i] += count[j]; }
                }
            }
            String shown = "not splittable";
            if (split[0]) {
                List<String> words = new ArrayList<>();
                for (int i = 0; i < n;) { // reconstruct: shortest valid first word
                    int j = i + 1;
                    while (!(WORDS.contains(s.substring(i, j)) && split[j])) j++;
                    words.add(s.substring(i, j));
                    i = j;
                }
                shown = String.join(" ", words);
            }
            System.out.println("\"" + s + "\": " + shown + " (" + (split[0] ? count[0] : 0) + " segmentations)");
        }
    }
}
