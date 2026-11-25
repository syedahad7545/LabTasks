#include <iostream>

using namespace std;

template<typename T>
class MinHeap {
private:
    T* arr;          // allocated with new[]
    int currSize;
    int capacity;    // max size

    inline int parent(int i) const { return (i - 1) / 2; }
    inline int left(int i) const { return 2 * i + 1; }
    inline int right(int i) const { return 2 * i + 2; }

    void heapifyUp(int idx) {
        while (idx > 0 && arr[idx] < arr[parent(idx)]) {
            T temp = arr[idx];
            arr[idx] = arr[parent(idx)];
            arr[parent(idx)] = temp;
            idx = parent(idx);
        }
    }

    void heapifyDown(int idx) {
        while (true) {
            int l = left(idx);
            int r = right(idx);
            int smallest = idx;

            if (l < currSize && arr[l] < arr[smallest]) {
                smallest = l;
            }
            if (r < currSize && arr[r] < arr[smallest]) {
                smallest = r;
            }

            if (smallest != idx) {
                T temp = arr[idx];
                arr[idx] = arr[smallest];
                arr[smallest] = temp;
                idx = smallest;
            }
            else {
                break;
            }
        }
    }

public:
    MinHeap(int capacity) {
        this->capacity = capacity;
        this->currSize = 0;
        this->arr = new T[capacity];
    }

    ~MinHeap() {
        delete[] arr;
    }

    bool isEmpty() const {
        return currSize == 0;
    }

    bool isFull() const {
        return currSize == capacity;
    }

    int size() const {
        return currSize;
    }

    bool insert(const T& value) {
        if (isFull()) {
            return false;
        }
        arr[currSize] = value;
        heapifyUp(currSize);
        currSize++;
        return true;
    }

    bool removeMin(T& out) {
        if (isEmpty()) {
            return false;
        }
        out = arr[0];
        arr[0] = arr[currSize - 1];
        currSize--;
        if (!isEmpty()) {
            heapifyDown(0);
        }
        return true;
    }

    void buildHeap(const T arr_in[], int n) {
        for (int i = 0; i < n; i++) {
            arr[i] = arr_in[i];
        }
        currSize = n;
        for (int i = parent(currSize - 1); i >= 0; i--) {
            heapifyDown(i);
        }
    }

    void heapify(int i) {
        heapifyDown(i);
    }
};

template<typename T>
void heapSort(T arr[], int n) {
    if (n <= 1) {
        return;
    }
    MinHeap<T> heap(n);
    heap.buildHeap(arr, n);
    for (int i = 0; i < n; i++) {
        heap.removeMin(arr[i]);
    }
}

class Student {
public:
    int rollNo;
    double cgpa;
    Student(int r = 0, double g = 0.0) : rollNo(r), cgpa(g) {}
    bool operator<(const Student& other) const {
        return cgpa < other.cgpa;
    }
};

int main() {
    cout << "===== MinHeap of Students =====" << endl;
    MinHeap<Student> h(6);
    cout << "Created a MinHeap with capacity 6" << endl;

    Student list[] = {
        Student(21, 3.40),
        Student(5, 2.90),
        Student(17, 3.85),
        Student(9, 2.35),
        Student(33, 3.10),
        Student(12, 3.65)
    };

    for (int i = 0; i < 6; i++) {
        h.insert(list[i]);
    }
    cout << "Inserted 6 students. Size: " << h.size() << endl;
    cout << "Heap full: " << (h.isFull() ? "yes" : "no") << endl;

    if (!h.insert(Student(40, 3.00))) {
        cout << "Insert (40, 3.00): rejected, heap is full" << endl;
    }

    cout << "Removing students in order:" << endl;
    Student s;
    while (h.removeMin(s)) {
        cout << "(" << s.rollNo << ", " << s.cgpa << ")" << endl;
    }

    cout << "Heap empty: " << (h.isEmpty() ? "yes" : "no") << endl;
    if (!h.removeMin(s)) {
        cout << "removeMin on an empty heap: returned false" << endl;
    }

    cout << "\nBuilding a heap from an array of 6 students" << endl;
    h.buildHeap(list, 6);
    cout << "Size after buildHeap: " << h.size() << endl;
    h.removeMin(s);
    cout << "removeMin: (" << s.rollNo << ", " << s.cgpa << ")" << endl;
    cout << "Size after removeMin: " << h.size() << endl;

    cout << "\n===== Heap sort: integers =====" << endl;
    int nums[] = { 9, 4, 7, 1, 8, 2, 4 };
    cout << "Before: ";
    for (int i = 0; i < 7; i++) cout << nums[i] << " ";
    cout << endl;

    heapSort(nums, 7);
    cout << "After: ";
    for (int i = 0; i < 7; i++) cout << nums[i] << " ";
    cout << endl;

    cout << "===== Heap sort: students =====" << endl;
    cout << "Before: ";
    for (int i = 0; i < 6; i++) cout << "(" << list[i].rollNo << ", " << list[i].cgpa << ") ";
    cout << endl;

    heapSort(list, 6);
    cout << "After: ";
    for (int i = 0; i < 6; i++) cout << "(" << list[i].rollNo << ", " << list[i].cgpa << ") ";
    cout << endl;

    int single[] = { 5 };
    heapSort(single, 1);
    cout << "Single element array: " << single[0] << endl;
    heapSort(single, 0);

    return 0;
}
