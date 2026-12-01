// Name: Abdul Rehman
// Registration No: 576841
// Section: BSCS-15E
// Lab 12 Task 2: Selection Sort

#include <iostream>
using namespace std;

long long comparisons = 0;
long long swaps = 0;

void swapInts(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}

void printArray(const int arr[], int n) {
    cout << "[";
    for (int i = 0; i < n; i++) {
        cout << arr[i];
        if (i + 1 < n) cout << ", ";
    }
    cout << "]";
}

void copyArray(const int src[], int dest[], int n) {
    for (int i = 0; i < n; i++) {
        dest[i] = src[i];
    }
}

void selectionSort(int arr[], int n) {
    comparisons = 0;
    swaps = 0;
    if (n <= 1) return;

    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            comparisons++;
            if (arr[j] < arr[minIdx]) {
                minIdx = j;
            }
        }
        if (minIdx != i) {
            swapInts(arr[i], arr[minIdx]);
            swaps++;
        }
        cout << "  Pass " << (i + 1) << ": ";
        printArray(arr, n);
        cout << "\n";
    }
}

void runTest(const char* label, const int input[], int n) {
    int a[20];
    copyArray(input, a, n);

    cout << "\n=== " << label << " (n = " << n << ") ===\n";
    cout << "Input: ";
    printArray(input, n);
    cout << "\n";

    selectionSort(a, n);
    cout << "Result: ";
    printArray(a, n);
    cout << " | Comparisons: " << comparisons << ", Swaps: " << swaps << "\n";
}

int main() {
    int mixed[] = {6, 2, 4, 5, 1};
    int sorted[] = {1, 2, 4, 5, 6};
    int reversed[] = {6, 5, 4, 2, 1};
    int repeatedNeg[] = {4, -1, 4, 2, -1};
    int single[] = {7};
    int emptyArr[1] = {0}; // valid allocated array, passed with logical size n = 0

    runTest("Mixed order", mixed, 5);
    runTest("Already sorted", sorted, 5);
    runTest("Reverse sorted", reversed, 5);
    runTest("Repeated and negative", repeatedNeg, 5);
    runTest("Single element", single, 1);
    runTest("Empty array", emptyArr, 0);

    return 0;
}
