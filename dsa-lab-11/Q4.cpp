// Name: Abdul Rehman
// Reg No: 576841
// Section: 15E
// Lab 11 Task 4: Normal and optimized bubble sort with operation counts

#include <iostream>
using namespace std;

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

void bubbleSort(int arr[], int n) {
    int comparisons = 0;
    int swaps = 0;

    for (int pass = 0; pass < n - 1; pass++) {
        for (int j = 0; j < n - 1 - pass; j++) {
            comparisons++;
            if (arr[j] > arr[j + 1]) {
                swapInt(arr[j], arr[j + 1]);
                swaps++;
            }
        }
        cout << "  Pass " << (pass + 1) << ": ";
        printArray(arr, n);
    }

    cout << "  Comparisons: " << comparisons << ", Swaps: " << swaps << endl;
}

void bubbleSortOptimized(int arr[], int n) {
    int comparisons = 0;
    int swaps = 0;

    for (int pass = 0; pass < n - 1; pass++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - pass; j++) {
            comparisons++;
            if (arr[j] > arr[j + 1]) {
                swapInt(arr[j], arr[j + 1]);
                swaps++;
                swapped = true;
            }
        }
        cout << "  Pass " << (pass + 1) << ": ";
        printArray(arr, n);

        // no swap means array is already sorted
        if (!swapped) {
            break;
        }
    }

    cout << "  Comparisons: " << comparisons << ", Swaps: " << swaps << endl;
}

void testBoth(const char* label, const int input[], int n) {
    int a[20];
    int b[20];
    copyArray(input, a, n);
    copyArray(input, b, n);

    cout << "=== " << label << " ===" << endl;
    cout << "Input: ";
    printArray(input, n);

    cout << "Normal bubble sort:" << endl;
    bubbleSort(a, n);

    cout << "Optimized bubble sort:" << endl;
    bubbleSortOptimized(b, n);
    cout << endl;
}

int main() {
    int arr1[] = {5, 1, 4, 2, 8};
    testBoth("Unsorted {5, 1, 4, 2, 8}", arr1, 5);

    int arr2[] = {1, 2, 4, 5, 8};
    testBoth("Already sorted {1, 2, 4, 5, 8}", arr2, 5);

    int arr3[] = {8, 5, 4, 2, 1};
    testBoth("Reverse sorted {8, 5, 4, 2, 1}", arr3, 5);

    int arr4[] = {4, 2, 4, 1, 2};
    testBoth("Repeated values {4, 2, 4, 1, 2}", arr4, 5);

    int emptyArr[1] = {0};
    testBoth("Edge case: empty (n = 0)", emptyArr, 0);

    int singleArr[] = {7};
    testBoth("Edge case: single element (n = 1)", singleArr, 1);

    return 0;
}