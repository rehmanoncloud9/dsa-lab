// Name: Abdul Rehman
// Registration No: 576841
// Section: BSCS-15E
// Lab 12 Task 3: Insertion Sort

#include <iostream>
using namespace std;

long long comparisons = 0;
long long shifts = 0;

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

void insertionSort(int arr[], int n) {
    comparisons = 0;
    shifts = 0;
    if (n <= 1) return;

    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;

        // Check j >= 0 before accessing arr[j]; count data value comparisons only.
        while (j >= 0) {
            comparisons++;
            if (arr[j] > key) {
                arr[j + 1] = arr[j];
                shifts++;
                j--;
            } else {
                break;
            }
        }
        arr[j + 1] = key;

        cout << "  After inserting key " << key << " (i=" << i << "): ";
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

    insertionSort(a, n);
    cout << "Result: ";
    printArray(a, n);
    cout << " | Comparisons: " << comparisons << ", Shifts: " << shifts << "\n";
}

int main() {
    int mixed[] = {6, 2, 4, 5, 1};
    int sorted[] = {1, 2, 4, 5, 6};
    int reversed[] = {6, 5, 4, 2, 1};
    int nearlySorted[] = {1, 2, 4, 3, 5};
    int repeatedNeg[] = {4, -1, 4, 2, -1};
    int single[] = {7};
    int emptyArr[1] = {0}; // valid allocated array, passed with logical size n = 0

    runTest("Mixed order", mixed, 5);
    runTest("Already sorted", sorted, 5);
    runTest("Reverse sorted", reversed, 5);
    runTest("Nearly sorted", nearlySorted, 5);
    runTest("Repeated and negative", repeatedNeg, 5);
    runTest("Single element", single, 1);
    runTest("Empty array", emptyArr, 0);

    return 0;
}
