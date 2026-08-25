import java.util.Random;
import java.util.Scanner;

public class Experiment2Driver {

    private static Random rand = new Random();

    public static void main(String[] args) {
        Scanner in = new Scanner(System.in);

        System.out.println("Experiment 2: Input size vs. #comparisons");
        System.out.println("Select algorithm:");
        System.out.println("  s = selection-sort");
        System.out.println("  m = merge-sort");
        System.out.println("  h = heap-sort");
        System.out.println("  q = quick-sort-fp (first pivot)");
        System.out.println("  r = quick-sort-rp (random pivot)");
        System.out.print("Enter algorithm: ");
        String alg = in.nextLine().trim().toLowerCase();

        System.out.print("Enter input size n: ");
        int n = in.nextInt();

        System.out.print("Enter number of trials to average (e.g., 5 or 10): ");
        int trials = in.nextInt();

        long totalComparisons = 0;

        for (int t = 0; t < trials; t++) {
            int[] arr = generateRandomArray(n);
            long comps = 0;

            switch (alg) {
                case "s":
                    comps = Sorting.selectionSort(arr);
                    break;
                case "m":
                    comps = Sorting.mergeSort(arr);
                    break;
                case "h":
                    comps = Sorting.heapSort(arr);
                    break;
                case "q":
                    comps = Sorting.quickSortFirstPivot(arr);
                    break;
                case "r":
                    comps = Sorting.quickSortRandomPivot(arr);
                    break;
                default:
                    System.out.println("Unknown algorithm choice: " + alg);
                    in.close();
                    return;
            }

            totalComparisons += comps;
        }

        in.close();

        double average = (double) totalComparisons / trials;
        System.out.println("-----------------------------");
        System.out.println("Algorithm: " + algToName(alg));
        System.out.println("n = " + n);
        System.out.println("trials = " + trials);
        System.out.println("Average comparisons = " + (long) average);
    }

    private static int[] generateRandomArray(int n) {
        int[] arr = new int[n];
        for (int i = 0; i < n; i++) {
            arr[i] = rand.nextInt(1_000_001);
        }
        return arr;
    }

    private static String algToName(String alg) {
        switch (alg) {
            case "s": return "selection-sort";
            case "m": return "merge-sort";
            case "h": return "heap-sort";
            case "q": return "quick-sort-fp";
            case "r": return "quick-sort-rp";
            default:  return "unknown";
        }
    }
}
