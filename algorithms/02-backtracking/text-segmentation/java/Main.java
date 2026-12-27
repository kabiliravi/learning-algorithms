// Text segmentation (interpunctio verborum) by backtracking (Erickson, Algorithms, Section 2.5).
// Usage: java Main.java [TEXT]   -- splits TEXT into words of the built-in dictionary.
import java.util.ArrayList;
import java.util.List;
import java.util.Set;

public class Main {
    static final Set<String> WORDS = Set.of("a", "and", "art", "at", "bot", "both", "ear", "earth", "hand", "hands",
        "he", "hear", "heart", "pin", "sat", "saturn", "spin", "than", "turn", "urn", "urns");
    static long calls = 0;

    /** Return the words that spell s[i..], or null. Tries shorter first words first. */
    static List<String> splittable(String s, int i) {
        calls++;
        if (i == s.length()) return new ArrayList<>();
        for (int j = i + 1; j <= s.length(); j++) {
            if (WORDS.contains(s.substring(i, j))) {
                List<String> rest = splittable(s, j);
                if (rest != null) { rest.add(0, s.substring(i, j)); return rest; }
            }
        }
        return null;
    }

    /** Number of different ways to split s[i..] into words. */
    static long countSplits(String s, int i) {
        if (i == s.length()) return 1;
        long total = 0;
        for (int j = i + 1; j <= s.length(); j++) if (WORDS.contains(s.substring(i, j))) total += countSplits(s, j);
        return total;
    }

    public static void main(String[] args) {
        System.out.println("Text segmentation (backtracking)");
        String[] texts = args.length > 0 ? new String[] {args[0]} : new String[] {"bothearthandsaturnspin", "heartsatspin", "earthurnsx", ""};
        for (String s : texts) {
            calls = 0;
            List<String> w = splittable(s, 0);
            String shown = w == null ? "not splittable" : String.join(" ", w);
            System.out.println("\"" + s + "\": " + shown + " (" + calls + " calls, " + countSplits(s, 0) + " segmentations)");
        }
    }
}
