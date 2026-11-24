// Name: Abdul Rehman
// Reg No: 576841
// Section: 15E
// Lab 11 Task 1: Max-heap construction using maxHeapify and buildMaxHeap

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
    // start from last non-leaf node and work up to root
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

// prints array level by level as a complete binary tree
void printTree(const int arr[], int n) {
    if (n <= 0) {
        cout << "(empty tree)" << endl;
        return;
    }
    int levelStart = 0;
    int levelCount = 1;
    int level = 0;
    while (levelStart < n) {
        cout << "Level " << level << ": ";
        int levelEnd = levelStart + levelCount;
        if (levelEnd > n) {
            levelEnd = n;
        }
        for (int i = levelStart; i < levelEnd; i++) {
            cout << arr[i] << " ";
        }
        cout << endl;
        levelStart = levelEnd;
        levelCount *= 2;
        level++;
    }
}

bool verifyMaxHeap(const int arr[], int n) {
    for (int i = 0; i < n / 2; i++) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        if (left < n && arr[i] < arr[left]) {
            return false;
        }
        if (right < n && arr[i] < arr[right]) {
            return false;
        }
    }
    return true;
}

void runCase(const char* label, int arr[], int n, bool showTree) {
    cout << "=== " << label << " ===" << endl;
    cout << "Before: ";
    printArray(arr, n);
    if (showTree) {
        cout << "Tree before:" << endl;
        printTree(arr, n);
    }

    buildMaxHeap(arr, n);

    cout << "After:  ";
    printArray(arr, n);
    if (showTree) {
        cout << "Tree after:" << endl;
        printTree(arr, n);
    }
    cout << "Max-heap property ok: " << (verifyMaxHeap(arr, n) ? "yes" : "no") << endl;
    cout << endl;
}

int main() {
    int mainArr[] = {35, 12, 43, 8, 51, 27, 19};
    int mainSize = sizeof(mainArr) / sizeof(mainArr[0]);
    runCase("Main test: {35, 12, 43, 8, 51, 27, 19}", mainArr, mainSize, true);

    int emptyArr[1] = {0};
    runCase("Edge case: empty array (n = 0)", emptyArr, 0, false);

    int singleArr[] = {42};
    runCase("Edge case: single element (n = 1)", singleArr, 1, false);

    int dupArr[] = {15, 30, 15, 30, 10, 30, 15};
    int dupSize = sizeof(dupArr) / sizeof(dupArr[0]);
    runCase("Edge case: repeated values", dupArr, dupSize, false);

    return 0;
}