#include <iostream>

using namespace std;

class MinHeap {
private:
    int* arr;
    int count;
    int capacity;

    void heapifyUp(int i) {
        while (i > 0) {
            int parent = (i - 1) / 2;
            if (arr[i] >= arr[parent]) {
                break;
            }
            int temp = arr[i];
            arr[i] = arr[parent];
            arr[parent] = temp;
            i = parent;
        }
    }

    void heapifyDown(int i) {
        while (true) {
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            int smallest = i;
            if (left < count && arr[left] < arr[smallest]) {
                smallest = left;
            }
            if (right < count && arr[right] < arr[smallest]) {
                smallest = right;
            }
            if (smallest == i) {
                break;
            }
            int temp = arr[i];
            arr[i] = arr[smallest];
            arr[smallest] = temp;
            i = smallest;
        }
    }

public:
    MinHeap(int cap) {
        capacity = (cap < 1) ? 1 : cap;
        arr = new int[capacity];
        count = 0;
    }

    ~MinHeap() {
        delete[] arr;
    }

    bool insert(int v) {
        if (isFull()) {
            return false;
        }
        arr[count] = v;
        count++;
        heapifyUp(count - 1);
        return true;
    }

    bool removeMin(int& out) {
        if (isEmpty()) {
            return false;
        }
        out = arr[0];
        arr[0] = arr[count - 1];
        count--;
        heapifyDown(0);
        return true;
    }

    bool peekMin(int& out) const {
        if (isEmpty()) {
            return false;
        }
        out = arr[0];
        return true;
    }

    int size() const { return count; }
    bool isEmpty() const { return count == 0; }
    bool isFull() const { return count == capacity; }
};

class IntList {
private:
    struct Node { int data; Node* next; };
    Node* head;

    // ----- recursive helpers, each returns the new head of its part -----
    Node* appendHelper(Node* n, int v) {
        if (n == nullptr) {
            Node* newNode = new Node;
            newNode->data = v;
            newNode->next = nullptr;
            return newNode;
        }
        n->next = appendHelper(n->next, v);
        return n;
    }

    Node* insertSortedHelper(Node* n, int v) {
        // stop before the first value that is larger, so v goes after equal values
        if (n == nullptr || v < n->data) {
            Node* newNode = new Node;
            newNode->data = v;
            newNode->next = n;
            return newNode;
        }
        n->next = insertSortedHelper(n->next, v);
        return n;
    }

    Node* removeAllHelper(Node* n, int v, int& removed) {
        if (n == nullptr) {
            return nullptr;
        }
        Node* rest = removeAllHelper(n->next, v, removed);
        if (n->data == v) {
            delete n;
            removed++;
            return rest;
        }
        n->next = rest;
        return n;
    }

    Node* reverseHelper(Node* n) {
        if (n == nullptr || n->next == nullptr) {
            return n;
        }
        Node* newHead = reverseHelper(n->next);
        n->next->next = n;   // the node after n now points back to n
        n->next = nullptr;
        return newHead;
    }

    int length() const {
        int len = 0;
        for (Node* cur = head; cur != nullptr; cur = cur->next) {
            len++;
        }
        return len;
    }

public:
    IntList() {
        head = nullptr;
    }

    ~IntList() {
        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }

    void append(int v) {
        head = appendHelper(head, v);
    }

    void insertSorted(int v) {
        head = insertSortedHelper(head, v);
    }

    int removeAll(int v) {
        int removed = 0;
        head = removeAllHelper(head, v, removed);
        return removed;
    }

    void reverse() {
        head = reverseHelper(head);
    }

    bool middle(int& out) const {
        if (head == nullptr) {
            return false;
        }
        Node* slow = head;
        Node* fast = head;
        while (fast != nullptr && fast->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;
        }
        out = slow->data;
        return true;
    }

    void heapSort() {
        int n = length();
        if (n < 2) {
            return;
        }
        MinHeap heap(n);
        for (Node* cur = head; cur != nullptr; cur = cur->next) {
            heap.insert(cur->data);
        }
        for (Node* cur = head; cur != nullptr; cur = cur->next) {
            heap.removeMin(cur->data);
        }
    }

    void printKLargest(int k) const {
        if (k < 1 || k > length()) {
            cout << "Invalid k" << endl;
            return;
        }
        // the heap always holds the k largest values seen so far
        MinHeap heap(k);
        for (Node* cur = head; cur != nullptr; cur = cur->next) {
            if (!heap.isFull()) {
                heap.insert(cur->data);
            } else {
                int smallest;
                heap.peekMin(smallest);
                if (cur->data > smallest) {
                    heap.removeMin(smallest);
                    heap.insert(cur->data);
                }
            }
        }
        int v;
        bool first = true;
        while (heap.removeMin(v)) {
            if (!first) {
                cout << " ";
            }
            cout << v;
            first = false;
        }
        cout << endl;
    }

    void print() const {
        if (head == nullptr) {
            cout << "(empty)" << endl;
            return;
        }
        for (Node* cur = head; cur != nullptr; cur = cur->next) {
            cout << cur->data;
            if (cur->next != nullptr) {
                cout << " -> ";
            }
        }
        cout << endl;
    }
};

int main() {
    IntList list;
    list.insertSorted(8);
    list.insertSorted(3);
    list.insertSorted(12);
    list.insertSorted(3);
    list.insertSorted(20);
    cout << "After insertSorted of 8, 3, 12, 3, 20: ";
    list.print();

    int mid;
    if (list.middle(mid)) {
        cout << "Middle: " << mid << endl;
    }

    int removed = list.removeAll(3);
    cout << "removeAll(3) removed " << removed << " nodes: ";
    list.print();

    list.insertSorted(15);
    cout << "After insertSorted(15): ";
    list.print();

    if (list.middle(mid)) {
        cout << "Middle: " << mid << endl;
    }

    list.reverse();
    cout << "After reverse: ";
    list.print();

    removed = list.removeAll(99);
    cout << "removeAll(99) removed " << removed << " nodes" << endl;

    IntList list2;
    int values[] = {7, 2, 9, 4, 12, 1, 8};
    for (int i = 0; i < 7; i++) {
        list2.append(values[i]);
    }
    cout << "Appended list: ";
    list2.print();

    cout << "3 largest: ";
    list2.printKLargest(3);
    cout << "1 largest: ";
    list2.printKLargest(1);
    cout << "7 largest: ";
    list2.printKLargest(7);
    cout << "k = 0: ";
    list2.printKLargest(0);

    list2.heapSort();
    cout << "After heapSort: ";
    list2.print();

    IntList empty;
    cout << "Empty list: ";
    empty.print();
    cout << "Middle of empty list: ";
    if (empty.middle(mid)) {
        cout << mid << endl;
    } else {
        cout << "none" << endl;
    }

    // Extra tests from the testing guide
    cout << "\nExtra tests:" << endl;
    IntList list3;
    for (int i = 1; i <= 5; i++) {
        list3.append(i);
    }
    list3.removeAll(1);
    cout << "Remove first (1): ";
    list3.print();
    list3.removeAll(3);
    cout << "Remove middle (3): ";
    list3.print();
    list3.removeAll(5);
    cout << "Remove last (5): ";
    list3.print();
    list3.removeAll(2);
    list3.removeAll(4);
    cout << "Remove every node: ";
    list3.print();

    IntList sorted, rev, same;
    for (int i = 1; i <= 5; i++) {
        sorted.append(i);
        rev.append(6 - i);
        same.append(4);
    }
    sorted.heapSort();
    rev.heapSort();
    same.heapSort();
    cout << "heapSort already sorted: ";
    sorted.print();
    cout << "heapSort reverse order: ";
    rev.print();
    cout << "heapSort equal values: ";
    same.print();
    cout << "k = 5 (list size): ";
    rev.printKLargest(5);
    cout << "k = 6: ";
    rev.printKLargest(6);

    return 0;
}
