// Name: Abdul Rehman
// Registration No: 576841
// Section: BSCS-15E
// Lab 12 Task 4: Quick Sort with Lomuto Partitioning

#include <iostream>
using namespace std;

long long comparisons = 0;
long long swaps = 0;
int totalSize = 0;

void swapInts(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}

void printArrayMarked(const int arr[], int n, int pivotIdx) {
    cout << "[";
    for (int i = 0; i < n; i++) {
        if (i == pivotIdx) {
            cout << "*" << arr[i] << "*";
        } else {
            cout << arr[i];
        }
        if (i + 1 < n) cout << ", ";
    }
    cout << "]";
}

void printArray(const int arr[], int n) {
    printArrayMarked(arr, n, -1);
}

void copyArray(const int src[], int dest[], int n) {
    for (int i = 0; i < n; i++) {
        dest[i] = src[i];
    }
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j <= high - 1; j++) {
        comparisons++;
        if (arr[j] <= pivot) {
            i++;
            swapInts(arr[i], arr[j]);
            swaps++;
        }
    }
    swapInts(arr[i + 1], arr[high]);
    swaps++;
    int p = i + 1;

    cout << "  Partition(low=" << low << ", high=" << high << "): ";
    printArrayMarked(arr, totalSize, p);
    cout << " | pivot=" << pivot << ", p=" << p
         << " | left=[" << low << ".." << (p - 1) << "]"
         << ", right=[" << (p + 1) << ".." << high << "]\n";

    return p;
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int p = partition(arr, low, high);
        quickSort(arr, low, p - 1);
        quickSort(arr, p + 1, high);
    }
}

void runTest(const char* label, const int input[], int n) {
    int a[20];
    copyArray(input, a, n);
    comparisons = 0;
    swaps = 0;
    totalSize = n;

    cout << "\n=== " << label << " (n = " << n << ") ===\n";
    cout << "Input: ";
    printArray(input, n);
    cout << "\n";

    quickSort(a, 0, n - 1);

    cout << "Result: ";
    printArray(a, n);
    cout << " | Comparisons: " << comparisons << ", Swaps: " << swaps << "\n";
}

int main() {
    int traceArr[] = {6, 2, 4, 5, 3};
    int mixed[] = {6, 2, 4, 5, 1};
    int sorted5[] = {1, 2, 3, 4, 5};
    int sortedGap[] = {1, 2, 4, 5, 6};
    int rev5[] = {5, 4, 3, 2, 1};
    int revGap[] = {6, 5, 4, 2, 1};
    int allEqual[] = {3, 3, 3, 3, 3};
    int repeatedNeg[] = {4, -1, 4, 2, -1};
    int single[] = {7};
    int emptyArr[1] = {0}; // valid allocated array, passed with low = 0, high = -1

    runTest("Lab trace input", traceArr, 5);
    runTest("Mixed order", mixed, 5);
    runTest("Sorted 1..5", sorted5, 5);
    runTest("Already sorted", sortedGap, 5);
    runTest("Reverse 5..1", rev5, 5);
    runTest("Reverse sorted", revGap, 5);
    runTest("All equal", allEqual, 5);
    runTest("Repeated and negative", repeatedNeg, 5);
    runTest("Single element", single, 1);
    runTest("Empty array", emptyArr, 0);

    return 0;
}
