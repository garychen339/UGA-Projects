import java.util.Random;

public class Sorting {

    private static final Random rand = new Random();

    // Helper class for partition results
    private static class PartitionResult {
        int pivotIndex;
        long comparisons;
    }

    // Selection Sort
    public static long selectionSort(int[] a) {
        long comparisons = 0;
        int n = a.length;

        for (int i = 0; i < n - 1; i++) {
            int minIndex = i;
            for (int j = i + 1; j < n; j++) {
                comparisons++;
                if (a[j] < a[minIndex]) {
                    minIndex = j;
                }
            }
            if (minIndex != i) {
                int temp = a[i];
                a[i] = a[minIndex];
                a[minIndex] = temp;
            }
        }
        return comparisons;
    }

    // Merge Sort
    public static long mergeSort(int[] a) {
        if (a.length <= 1) return 0;
        int[] temp = new int[a.length];
        return mergeSortRec(a, temp, 0, a.length - 1);
    }

    private static long mergeSortRec(int[] a, int[] temp, int left, int right) {
        if (left >= right) return 0;

        int mid = (left + right) / 2;
        long comparisons = 0;

        comparisons += mergeSortRec(a, temp, left, mid);
        comparisons += mergeSortRec(a, temp, mid + 1, right);
        comparisons += merge(a, temp, left, mid, right);

        return comparisons;
    }

    private static long merge(int[] a, int[] temp, int left, int mid, int right) {
        int i = left;
        int j = mid + 1;
        int k = left;
        long comparisons = 0;

        while (i <= mid && j <= right) {
            comparisons++;
            if (a[i] <= a[j]) {
                temp[k++] = a[i++];
            } else {
                temp[k++] = a[j++];
            }
        }
        while (i <= mid) temp[k++] = a[i++];
        while (j <= right) temp[k++] = a[j++];

        for (int idx = left; idx <= right; idx++) {
            a[idx] = temp[idx];
        }

        return comparisons;
    }

    // Heap Sort
    public static long heapSort(int[] a) {
        long comparisons = 0;
        int n = a.length;

        for (int i = n / 2 - 1; i >= 0; i--) {
            comparisons += heapify(a, n, i);
        }

        for (int i = n - 1; i > 0; i--) {
            int temp = a[0];
            a[0] = a[i];
            a[i] = temp;

            comparisons += heapify(a, i, 0);
        }

        return comparisons;
    }

    private static long heapify(int[] a, int n, int i) {
        long comparisons = 0;

        while (true) {
            int largest = i;
            int left = 2 * i + 1;
            int right = 2 * i + 2;

            if (left < n) {
                comparisons++;
                if (a[left] > a[largest]) largest = left;
            }
            if (right < n) {
                comparisons++;
                if (a[right] > a[largest]) largest = right;
            }

            if (largest != i) {
                int temp = a[i];
                a[i] = a[largest];
                a[largest] = temp;
                i = largest;
            } else break;
        }

        return comparisons;
    }

    // QuickSort First-Pivot
    public static long quickSortFirstPivot(int[] a) {
        return quickSortFirstPivotRec(a, 0, a.length - 1);
    }

    private static long quickSortFirstPivotRec(int[] a, int low, int high) {
        long comparisons = 0;

        while (low < high) {
            PartitionResult pr = partition(a, low, high, low);
            int p = pr.pivotIndex;
            comparisons += pr.comparisons;

            if (p - low < high - p) {
                comparisons += quickSortFirstPivotRec(a, low, p - 1);
                low = p + 1;
            } else {
                comparisons += quickSortFirstPivotRec(a, p + 1, high);
                high = p - 1;
            }
        }

        return comparisons;
    }

    // QuickSort Random-Pivot
    public static long quickSortRandomPivot(int[] a) {
        return quickSortRandomPivotRec(a, 0, a.length - 1);
    }

    private static long quickSortRandomPivotRec(int[] a, int low, int high) {
        long comparisons = 0;

        while (low < high) {
            int pivotIndex = low + rand.nextInt(high - low + 1);
            PartitionResult pr = partition(a, low, high, pivotIndex);
            int p = pr.pivotIndex;
            comparisons += pr.comparisons;

            if (p - low < high - p) {
                comparisons += quickSortRandomPivotRec(a, low, p - 1);
                low = p + 1;
            } else {
                comparisons += quickSortRandomPivotRec(a, p + 1, high);
                high = p - 1;
            }
        }

        return comparisons;
    }

    // Partition
    private static PartitionResult partition(int[] a, int low, int high, int pivotIndex) {
        int temp = a[low];
        a[low] = a[pivotIndex];
        a[pivotIndex] = temp;

        int pivotValue = a[low];
        int i = low + 1;
        long comparisons = 0;

        for (int j = low + 1; j <= high; j++) {
            comparisons++;
            if (a[j] < pivotValue) {
                int t = a[i];
                a[i] = a[j];
                a[j] = t;
                i++;
            }
        }

        int finalPivot = i - 1;
        int t2 = a[low];
        a[low] = a[finalPivot];
        a[finalPivot] = t2;

        PartitionResult pr = new PartitionResult();
        pr.pivotIndex = finalPivot;
        pr.comparisons = comparisons;
        return pr;
    }
}
