import java.io.File;
import java.io.FileNotFoundException;
import java.util.ArrayList;
import java.util.Scanner;

public class SortDriver {

    public static void main(String[] args) {
        if (args.length != 1) {
            System.out.println("Usage: java SortDriver <inputFile>");
            return;
        }

        String filename = args[0];
        int[] data;

        try {
            data = readInputFile(filename);
        } catch (FileNotFoundException e) {
            System.out.println("Error: could not open file " + filename);
            return;
        }

        Scanner in = new Scanner(System.in);

        System.out.println("selection-sort (s) merge-sort (m) heap-sort (h) quick-sort-fp (q)");
        System.out.println("quick-sort-rp (r)");
        System.out.print("Enter the algorithm: ");

        String choice = in.nextLine().trim().toLowerCase();
        in.close();

        int[] arr = data.clone();
        long comparisons = 0;

        switch (choice) {
            case "s":
                comparisons = Sorting.selectionSort(arr);
                printArray(arr);
                System.out.println("#Selection-sort comparisons: " + comparisons);
                break;
            case "m":
                comparisons = Sorting.mergeSort(arr);
                printArray(arr);
                System.out.println("#Merge-sort comparisons: " + comparisons);
                break;
            case "h":
                comparisons = Sorting.heapSort(arr);
                printArray(arr);
                System.out.println("#Heap-sort comparisons: " + comparisons);
                break;
            case "q":
                comparisons = Sorting.quickSortFirstPivot(arr);
                printArray(arr);
                System.out.println("#Quick-sort-fp comparisons: " + comparisons);
                break;
            case "r":
                comparisons = Sorting.quickSortRandomPivot(arr);
                printArray(arr);
                System.out.println("#Quick-sort-rp comparisons: " + comparisons);
                break;
            default:
                System.out.println("Unknown algorithm choice: " + choice);
        }

        // Program exits automatically after printing results
    }

    private static int[] readInputFile(String filename) throws FileNotFoundException {
        Scanner fileScanner = new Scanner(new File(filename));
        ArrayList<Integer> list = new ArrayList<>();

        while (fileScanner.hasNextInt()) {
            list.add(fileScanner.nextInt());
        }
        fileScanner.close();

        int[] arr = new int[list.size()];
        for (int i = 0; i < list.size(); i++) {
            arr[i] = list.get(i);
        }
        return arr;
    }

    private static void printArray(int[] arr) {
        // Print complete list
        for (int i = 0; i < arr.length; i++) {
            System.out.print(arr[i]);
            if (i < arr.length - 1) {
                System.out.print(" ");
            }
        }
        System.out.println();
    }
}
