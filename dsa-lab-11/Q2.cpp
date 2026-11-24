// Name: Abdul Rehman
// Reg No: 576841
// Section: 15E
// Lab 11 Task 2: Ascending heap sort with active heap / sorted suffix trace

#include <iostream>
using namespace std;

void swapInt(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}

void maxHeapify(int arr[], int n, int i) {
    if (n <= 1 || i < 0 || i >= n) {
        return;
    }

    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left] > arr[largest]) {
        largest = left;
    }
    if (right < n && arr[right] > arr[largest]) {
        largest = right;
    }

    if (largest != i) {
        swapInt(arr[i], arr[largest]);
        maxHeapify(arr, n, largest);
    }
}

void buildMaxHeap(int arr[], int n) {
    if (n <= 1) {
        return;
    }
    for (int i = n / 2 - 1; i >= 0; i--) {
        maxHeapify(arr, n, i);
    }
}

void printArray(const int arr[], int n) {
    cout << "[ ";
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << "]" << endl;
}

// marks boundary between active heap [0..activeSize-1] and sorted suffix [activeSize..n-1]
void printHeapState(const int arr[], int n, int activeSize) {
    cout << "[ ";
    for (int i = 0; i < n; i++) {
        if (i == activeSize) {
            cout << "| ";
        }
        cout << arr[i] << " ";
    }
    if (activeSize == n) {
        cout << "| ";
    }
    cout << "]" << endl;
}

bool isSorted(const int arr[], int n) {
    for (int i = 1; i < n; i++) {
        if (arr[i] < arr[i - 1]) {
            return false;
        }
    }
    return true;
}

void heapSort(int arr[], int n) {
    if (n <= 1) {
        return;
    }

    buildMaxHeap(arr, n);
    cout << "Initial max-heap: ";
    printHeapState(arr, n, n);

    for (int end = n - 1; end > 0; end--) {
        swapInt(arr[0], arr[end]);
        cout << "Step " << (n - end) << " swap root: ";
        printHeapState(arr, n, end);

        // only repair active heap [0..end-1]
        maxHeapify(arr, end, 0);
        cout << "Step " << (n - end) << " heapify:   ";
        printHeapState(arr, n, end);
    }
}

void runCase(const char* label, int arr[], int n) {
    cout << "=== " << label << " ===" << endl;
    cout << "Before: ";
    printArray(arr, n);

    heapSort(arr, n);

    cout << "Final:  ";
    printArray(arr, n);
    cout << "Sorted ok: " << (isSorted(arr, n) ? "yes" : "no") << endl;
    cout << endl;
}

int main() {
    int mainArr[] = {35, 12, 43, 8, 51, 27, 19};
    runCase("Main test: {35, 12, 43, 8, 51, 27, 19}", mainArr, 7);

    int sortedArr[] = {4, 9, 15, 22, 31};
    runCase("Already sorted", sortedArr, 5);

    int revArr[] = {50, 40, 30, 20, 10};
    runCase("Reverse sorted", revArr, 5);

    int dupArr[] = {14, 7, 14, 3, 7, 14};
    runCase("Repeated values", dupArr, 6);

    int emptyArr[1] = {0};
    runCase("Edge case: empty (n = 0)", emptyArr, 0);

    int singleArr[] = {11};
    runCase("Edge case: single element (n = 1)", singleArr, 1);

    return 0;
}