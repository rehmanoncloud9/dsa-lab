is it hu# DSA Lab 12: Sorting Algorithms

**Name:** Abdul Rehman
**Registration Number:** 576841
**Section:** BSCS-15E

## What this lab covers

This lab covers four comparison-based sorting algorithms in C++ using zero-based integer arrays and standalone functions:

1. **Bubble Sort and Optimized Bubble Sort (`Q1.cpp`):** Compares adjacent elements and swaps out-of-order pairs across `n - 1` passes. The optimized version uses a `swapped` flag to stop early when a pass finishes with no swaps.
2. **Selection Sort (`Q2.cpp`):** Scans the unsorted portion in each pass to find the minimum index and swaps it into position only when `minIdx != i`.
3. **Insertion Sort (`Q3.cpp`):** Saves `arr[i]` as `key`, checks `j >= 0` before accessing `arr[j]`, shifts larger elements right (`arr[j] > key`), and places `key` into the gap.
4. **Quick Sort with Lomuto Partitioning (`Q4.cpp`):** Uses `arr[high]` as the pivot, partitions elements `<= pivot` to the left, places the pivot at `i + 1`, and recursively sorts `[low..p - 1]` and `[p + 1..high]`.

## Tasks

- **Q1.cpp (Bubble Sort Revision):** Implements `bubbleSort(int arr[], int n)` and `bubbleSortOptimized(int arr[], int n)`, prints each pass, counts data comparisons and swaps, and tests mixed, sorted, reverse-sorted, repeated/negative, single-element, and empty (`n = 0`) cases.
- **Q2.cpp (Selection Sort Revision):** Implements `selectionSort(int arr[], int n)` with conditional swapping (`minIdx != i`), prints each pass, counts comparisons and swaps, and runs the full test suite.
- **Q3.cpp (Insertion Sort):** Implements `insertionSort(int arr[], int n)` using `key` and right shifts, counts data value comparisons (including the stopping comparison) and shifts separately, and tests mixed, sorted, reverse-sorted, nearly sorted (`{1, 2, 4, 3, 5}`), repeated/negative, single-element, and empty cases.
- **Q4.cpp (Quick Sort with Lomuto Partitioning):** Implements `partition(int arr[], int low, int high)` and `quickSort(int arr[], int low, int high)`, prints the array with the pivot marked (`*val*`), pivot index, and recursive ranges after every partition, and tests `{6, 2, 4, 5, 3}`, sorted, reverse-sorted, all-equal (`{3, 3, 3, 3, 3}`), repeated/negative, single-element, and `low = 0, high = -1` empty cases.

## Comparison Counts Summary (n = 5)

| Algorithm | Mixed `{6,2,4,5,1}` | Sorted `{1,2,4,5,6}` | Reverse `{6,5,4,2,1}` |
|---|---|---|---|
| Normal Bubble Sort | 10 comparisons, 7 swaps | 10 comparisons, 0 swaps | 10 comparisons, 10 swaps |
| Optimized Bubble Sort | 10 comparisons, 7 swaps | 4 comparisons, 0 swaps | 10 comparisons, 10 swaps |
| Selection Sort | 10 comparisons, 1 swap | 10 comparisons, 0 swaps | 10 comparisons, 2 swaps |
| Insertion Sort | 9 comparisons, 7 shifts | 4 comparisons, 0 shifts | 10 comparisons, 10 shifts |
| Quick Sort (Lomuto) | 10 comparisons, 10 swaps | 10 comparisons, 14 swaps | 10 comparisons, 8 swaps |
