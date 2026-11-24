// Name: Abdul Rehman
// Reg No: 576841
// Section: 15E
// Lab 11 Task 5: Selection sort and operation count comparison with bubble sort

#include <iostream>
using namespace std;

struct Stats {
    int comparisons;
    int swaps;
};

void swapInt(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}

void printArray(const int arr[], int n) {
    cout << "[ ";
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << "]" << endl;
}

void copyArray(const int src[], int dst[], int n) {
    for (int i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

Stats selectionSortCount(int arr[], int n, bool verbose) {
    Stats st = {0, 0};

    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            st.comparisons++;
            if (arr[j] < arr[minIdx]) {
                minIdx = j;
            }
        }
        // only swap when a smaller value is found elsewhere
        if (minIdx != i) {
            swapInt(arr[i], arr[minIdx]);
            st.swaps++;
        }
        if (verbose) {
            cout << "  Pass " << (i + 1) << ": ";
            printArray(arr, n);
        }
    }
    return st;
}

void selectionSort(int arr[], int n) {
    Stats st = selectionSortCount(arr, n, true);
    cout << "  Comparisons: " << st.comparisons << ", Swaps: " << st.swaps << endl;
}

Stats bubbleSortCount(int arr[], int n) {
    Stats st = {0, 0};
    for (int pass = 0; pass < n - 1; pass++) {
        for (int j = 0; j < n - 1 - pass; j++) {
            st.comparisons++;
            if (arr[j] > arr[j + 1]) {
                swapInt(arr[j], arr[j + 1]);
                st.swaps++;
            }
        }
    }
    return st;
}

Stats bubbleSortOptCount(int arr[], int n) {
    Stats st = {0, 0};
    for (int pass = 0; pass < n - 1; pass++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - pass; j++) {
            st.comparisons++;
            if (arr[j] > arr[j + 1]) {
                swapInt(arr[j], arr[j + 1]);
                st.swaps++;
                swapped = true;
            }
        }
        if (!swapped) {
            break;
        }
    }
    return st;
}

void runSelectionCase(const char* label, const int input[], int n) {
    int temp[20];
    copyArray(input, temp, n);

    cout << "=== " << label << " ===" << endl;
    cout << "Input: ";
    printArray(input, n);
    selectionSort(temp, n);
    cout << endl;
}

void printComparisonRow(const char* name, const int input[], int n) {
    int a[20], b[20], c[20];
    copyArray(input, a, n);
    copyArray(input, b, n);
    copyArray(input, c, n);

    Stats bub = bubbleSortCount(a, n);
    Stats opt = bubbleSortOptCount(b, n);
    Stats sel = selectionSortCount(c, n, false);

    cout << name << endl;
    cout << "  Bubble (normal):    comparisons = " << bub.comparisons
         << ", swaps = " << bub.swaps << endl;
    cout << "  Bubble (optimized): comparisons = " << opt.comparisons
         << ", swaps = " << opt.swaps << endl;
    cout << "  Selection sort:     comparisons = " << sel.comparisons
         << ", swaps = " << sel.swaps << endl;
}

int main() {
    int arr1[] = {5, 1, 4, 2, 8};
    int arr2[] = {1, 2, 4, 5, 8};
    int arr3[] = {8, 5, 4, 2, 1};
    int arr4[] = {4, 2, 4, 1, 2};
    int emptyArr[1] = {0};
    int singleArr[] = {9};

    runSelectionCase("Unsorted {5, 1, 4, 2, 8}", arr1, 5);
    runSelectionCase("Already sorted {1, 2, 4, 5, 8}", arr2, 5);
    runSelectionCase("Reverse sorted {8, 5, 4, 2, 1}", arr3, 5);
    runSelectionCase("Repeated values {4, 2, 4, 1, 2}", arr4, 5);
    runSelectionCase("Edge case: empty (n = 0)", emptyArr, 0);
    runSelectionCase("Edge case: single element (n = 1)", singleArr, 1);

    cout << "=== Summary Comparison (Bubble vs Optimized Bubble vs Selection) ===" << endl;
    printComparisonRow("Unsorted {5, 1, 4, 2, 8}:", arr1, 5);
    printComparisonRow("Already sorted {1, 2, 4, 5, 8}:", arr2, 5);
    printComparisonRow("Reverse sorted {8, 5, 4, 2, 1}:", arr3, 5);

    return 0;
}