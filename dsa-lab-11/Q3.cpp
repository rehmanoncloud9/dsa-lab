// Name: Abdul Rehman
// Reg No: 576841
// Section: 15E
// Lab 11 Task 3: Max-heap priority queue for Job records

#include <iostream>
using namespace std;

const int CAPACITY = 20;

struct Job {
    int id;
    int priority;
};

void swapJob(Job& a, Job& b) {
    Job temp = a;
    a = b;
    b = temp;
}

void maxHeapifyJob(Job heap[], int size, int i) {
    if (size <= 1 || i < 0 || i >= size) {
        return;
    }

    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < size && heap[left].priority > heap[largest].priority) {
        largest = left;
    }
    if (right < size && heap[right].priority > heap[largest].priority) {
        largest = right;
    }

    if (largest != i) {
        swapJob(heap[i], heap[largest]);
        maxHeapifyJob(heap, size, largest);
    }
}

bool insertJob(Job heap[], int& size, int capacity, Job item) {
    if (size >= capacity) {
        return false;
    }

    int i = size;
    heap[i] = item;
    size++;

    // bubble up while priority beats parent
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (heap[i].priority > heap[parent].priority) {
            swapJob(heap[i], heap[parent]);
            i = parent;
        } else {
            break;
        }
    }
    return true;
}

bool peekJob(const Job heap[], int size, Job& item) {
    if (size <= 0) {
        return false;
    }
    item = heap[0];
    return true;
}

bool removeJob(Job heap[], int& size, Job& item) {
    if (size <= 0) {
        return false;
    }

    item = heap[0];
    heap[0] = heap[size - 1];
    size--;

    if (size > 1) {
        maxHeapifyJob(heap, size, 0);
    }
    return true;
}

void displayHeap(const Job heap[], int size) {
    if (size <= 0) {
        cout << "Queue is empty." << endl;
        return;
    }
    cout << "Jobs (heap order, not service order):" << endl;
    for (int i = 0; i < size; i++) {
        cout << "  [" << i << "] Job ID: " << heap[i].id
             << ", Priority: " << heap[i].priority << endl;
    }
}

void runAutomatedTests() {
    cout << "=== Automated Test Sequence ===" << endl;
    Job heap[CAPACITY];
    int size = 0;
    Job out;

    // empty checks
    cout << "Peek on empty ok: " << (!peekJob(heap, size, out) ? "yes" : "no") << endl;
    cout << "Remove on empty ok: " << (!removeJob(heap, size, out) ? "yes" : "no") << endl;

    Job initial[] = {{101, 3}, {102, 5}, {103, 1}, {104, 4}};
    for (int i = 0; i < 4; i++) {
        insertJob(heap, size, CAPACITY, initial[i]);
    }
    displayHeap(heap, size);

    int sizeBeforePeek = size;
    if (peekJob(heap, size, out)) {
        cout << "Peek -> Job " << out.id << " (priority " << out.priority << ")" << endl;
    }
    cout << "Size unchanged after peek: " << (size == sizeBeforePeek ? "yes" : "no") << endl;

    if (removeJob(heap, size, out)) {
        cout << "Removed -> Job " << out.id << " (priority " << out.priority << ")" << endl;
    }

    insertJob(heap, size, CAPACITY, {105, 6});
    cout << "Inserted Job 105 (priority 6)" << endl;
    displayHeap(heap, size);

    cout << "Removing remaining jobs in service order:" << endl;
    while (removeJob(heap, size, out)) {
        cout << "  Served Job " << out.id << " (priority " << out.priority << ")" << endl;
    }

    // capacity overflow test
    for (int i = 0; i < CAPACITY; i++) {
        insertJob(heap, size, CAPACITY, {200 + i, i + 1});
    }
    bool extraOk = insertJob(heap, size, CAPACITY, {999, 99});
    cout << "Insert beyond capacity rejected: " << (!extraOk ? "yes" : "no") << endl;
    cout << endl;
}

void insertOption(Job heap[], int& size) {
    Job j;
    cout << "Enter job ID: ";
    cin >> j.id;
    cout << "Enter priority: ";
    cin >> j.priority;

    if (insertJob(heap, size, CAPACITY, j)) {
        cout << "Inserted Job " << j.id << " (priority " << j.priority << ")." << endl;
    } else {
        cout << "Error: queue is full (capacity " << CAPACITY << ")." << endl;
    }
}

void peekOption(const Job heap[], int size) {
    Job j;
    if (peekJob(heap, size, j)) {
        cout << "Top job -> ID: " << j.id << ", Priority: " << j.priority << endl;
    } else {
        cout << "Error: queue is empty." << endl;
    }
}

void removeOption(Job heap[], int& size) {
    Job j;
    if (removeJob(heap, size, j)) {
        cout << "Removed job -> ID: " << j.id << ", Priority: " << j.priority << endl;
    } else {
        cout << "Error: queue is empty." << endl;
    }
}

int main() {
    runAutomatedTests();

    Job heap[CAPACITY];
    int size = 0;
    int choice = 0;

    do {
        cout << "===== Lab Job Priority Queue =====" << endl;
        cout << "1. Insert" << endl;
        cout << "2. Peek" << endl;
        cout << "3. Remove" << endl;
        cout << "4. Display" << endl;
        cout << "5. Exit" << endl;
        cout << "Choice: ";

        if (!(cin >> choice)) {
            break;
        }

        switch (choice) {
            case 1:
                insertOption(heap, size);
                break;
            case 2:
                peekOption(heap, size);
                break;
            case 3:
                removeOption(heap, size);
                break;
            case 4:
                displayHeap(heap, size);
                break;
            case 5:
                cout << "Exiting." << endl;
                break;
            default:
                cout << "Invalid choice." << endl;
                break;
        }
        cout << endl;
    } while (choice != 5);

    return 0;
}