#include <iostream>

using namespace std;

template <typename T>
class LinkedStack {            // top is the head of the list
private:
    struct Node { T data; Node* next; };
    Node* topNode;
    int count;

public:
    LinkedStack() {
        topNode = nullptr;
        count = 0;
    }

    ~LinkedStack() {
        while (topNode != nullptr) {
            Node* temp = topNode;
            topNode = topNode->next;
            delete temp;
        }
    }

    void push(const T& v) {
        Node* n = new Node;
        n->data = v;
        n->next = topNode;
        topNode = n;
        count++;
    }

    bool pop(T& out) {
        if (topNode == nullptr) {
            return false;
        }
        Node* temp = topNode;
        out = temp->data;
        topNode = topNode->next;
        delete temp;
        count--;
        return true;
    }

    bool peek(T& out) const {
        if (topNode == nullptr) {
            return false;
        }
        out = topNode->data;
        return true;
    }

    bool isEmpty() const { return topNode == nullptr; }
    int size() const { return count; }
};

template <typename T>
class Queue {                  // circular array
private:
    T* arr;
    int frontIdx;
    int count;
    int capacity;

public:
    Queue(int cap) {
        capacity = (cap < 1) ? 1 : cap;
        arr = new T[capacity];
        frontIdx = 0;
        count = 0;
    }

    ~Queue() {
        delete[] arr;
    }

    bool enqueue(const T& v) {
        if (isFull()) {
            return false;
        }
        int rear = (frontIdx + count) % capacity;
        arr[rear] = v;
        count++;
        return true;
    }

    bool dequeue(T& out) {
        if (isEmpty()) {
            return false;
        }
        out = arr[frontIdx];
        frontIdx = (frontIdx + 1) % capacity;
        count--;
        return true;
    }

    bool peekFront(T& out) const {
        if (isEmpty()) {
            return false;
        }
        out = arr[frontIdx];
        return true;
    }

    bool isEmpty() const { return count == 0; }
    bool isFull() const { return count == capacity; }
    int size() const { return count; }

    void print() const {
        cout << "Queue (front to rear):";
        if (isEmpty()) {
            cout << " (empty)" << endl;
            return;
        }
        for (int i = 0; i < count; i++) {
            cout << " " << arr[(frontIdx + i) % capacity];
        }
        cout << endl;
    }
};

// ---------- Recursive functions (no loops) ----------

void insertAtBottom(LinkedStack<int>& s, int v) {
    if (s.isEmpty()) {
        s.push(v);
        return;
    }
    int top;
    s.pop(top);
    insertAtBottom(s, v);
    s.push(top);
}

void reverseStack(LinkedStack<int>& s) {
    if (s.isEmpty()) {
        return;
    }
    int top;
    s.pop(top);
    reverseStack(s);
    insertAtBottom(s, top);
}

void sortedInsert(LinkedStack<int>& s, int v) {
    int top;
    // smallest value stays on top
    if (!s.peek(top) || v <= top) {
        s.push(v);
        return;
    }
    s.pop(top);
    sortedInsert(s, v);
    s.push(top);
}

void sortStack(LinkedStack<int>& s) {
    if (s.isEmpty()) {
        return;
    }
    int top;
    s.pop(top);
    sortStack(s);
    sortedInsert(s, top);
}

void reverseQueue(Queue<int>& q) {
    if (q.isEmpty()) {
        return;
    }
    int front;
    q.dequeue(front);
    reverseQueue(q);
    q.enqueue(front);
}

void stackToQueue(LinkedStack<int>& s, Queue<int>& q) {
    if (s.isEmpty()) {
        return;
    }
    int top;
    s.pop(top);
    q.enqueue(top);
    stackToQueue(s, q);
}

// private helper for printStack: prints values and pushes them back
static void printStackHelper(LinkedStack<int>& s) {
    if (s.isEmpty()) {
        return;
    }
    int top;
    s.pop(top);
    cout << " " << top;
    printStackHelper(s);
    s.push(top);
}

void printStack(LinkedStack<int>& s) {
    cout << "Stack (top to bottom):";
    if (s.isEmpty()) {
        cout << " (empty)" << endl;
        return;
    }
    printStackHelper(s);
    cout << endl;
}

int main() {
    LinkedStack<int> s;
    s.push(4);
    s.push(1);
    s.push(3);
    s.push(2);
    cout << "Pushed 4, 1, 3, 2" << endl;
    printStack(s);

    cout << "After reverseStack:" << endl;
    reverseStack(s);
    printStack(s);

    cout << "After sortStack:" << endl;
    sortStack(s);
    printStack(s);

    Queue<int> q(10);
    cout << "After stackToQueue:" << endl;
    stackToQueue(s, q);
    printStack(s);
    q.print();

    cout << "After reverseQueue:" << endl;
    reverseQueue(q);
    q.print();

    LinkedStack<int> s2;
    s2.push(3);
    s2.push(1);
    s2.push(3);
    s2.push(2);
    sortStack(s2);
    cout << "Stack with duplicates 3, 1, 3, 2 after sortStack:" << endl;
    printStack(s2);

    cout << "Empty structures:" << endl;
    LinkedStack<int> es;
    Queue<int> eq(5);
    reverseStack(es);
    sortStack(es);
    stackToQueue(es, eq);
    reverseQueue(eq);
    printStack(es);
    eq.print();

    // Extra tests from the testing guide
    cout << "\nExtra tests:" << endl;
    LinkedStack<int> one;
    one.push(7);
    reverseStack(one);
    sortStack(one);
    cout << "One value, printed twice:" << endl;
    printStack(one);
    printStack(one);

    Queue<int> cq(4);
    cq.enqueue(1);
    cq.enqueue(2);
    cq.enqueue(3);
    cq.enqueue(4);
    cout << "Enqueue 5 on full queue: " << (cq.enqueue(5) ? "accepted" : "rejected") << endl;
    int x;
    cq.dequeue(x);
    cq.dequeue(x);
    cq.enqueue(5);
    cq.enqueue(6);   // rear wraps around to the start of the array
    cout << "After removing 2 values and adding 5, 6 (wrap around):" << endl;
    cq.print();

    return 0;
}

/*
Written question: calls of reverseStack for the stack 1, 2, 3 (3 on top)

reverseStack([3 2 1])        holds 3, waits for reverseStack([2 1])
  reverseStack([2 1])        holds 2, waits for reverseStack([1])
    reverseStack([1])        holds 1, waits for reverseStack([])
      reverseStack([])       base case, returns
    insertAtBottom(1)        stack: 1
  insertAtBottom(2)          stack: 1 2        (1 on top)
insertAtBottom(3)            stack: 1 2 3      (1 on top)

Result: 1 is on top and 3 is at the bottom, so the stack is reversed.
*/
