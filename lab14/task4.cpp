#include <iostream>

using namespace std;

// MinHeap and IntList copied from Task 3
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

// Queue template copied from Task 1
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
        arr[(frontIdx + count) % capacity] = v;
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

struct AVLNode {
    int key;
    int height;          // 0 for a leaf
    AVLNode* left;
    AVLNode* right;
    AVLNode(int k) {
        key = k;
        height = 0;
        left = nullptr;
        right = nullptr;
    }
};

int heightOf(const AVLNode* n) {
    if (n == nullptr) {
        return -1;
    }
    return n->height;
}

int balanceFactor(const AVLNode* n) {
    if (n == nullptr) {
        return 0;
    }
    return heightOf(n->left) - heightOf(n->right);
}

void updateHeight(AVLNode* n) {
    int lh = heightOf(n->left);
    int rh = heightOf(n->right);
    n->height = 1 + (lh > rh ? lh : rh);
}

AVLNode* rotateRight(AVLNode* y) {
    AVLNode* x = y->left;
    AVLNode* t2 = x->right;
    x->right = y;
    y->left = t2;
    updateHeight(y);   // lower node first
    updateHeight(x);
    return x;
}

AVLNode* rotateLeft(AVLNode* x) {
    AVLNode* y = x->right;
    AVLNode* t2 = y->left;
    y->left = x;
    x->right = t2;
    updateHeight(x);   // lower node first
    updateHeight(y);
    return y;
}

AVLNode* insertAVL(AVLNode* root, int key) {
    if (root == nullptr) {
        return new AVLNode(key);
    }
    if (key < root->key) {
        root->left = insertAVL(root->left, key);
    } else if (key > root->key) {
        root->right = insertAVL(root->right, key);
    } else {
        return root;   // duplicate is ignored
    }

    updateHeight(root);
    int bf = balanceFactor(root);

    if (bf == 2) {
        if (key < root->left->key) {
            cout << "Imbalance at " << root->key << ": LL case, right rotation performed." << endl;
            return rotateRight(root);
        }
        cout << "Imbalance at " << root->key << ": LR case, left then right rotation performed." << endl;
        root->left = rotateLeft(root->left);
        return rotateRight(root);
    }
    if (bf == -2) {
        if (key > root->right->key) {
            cout << "Imbalance at " << root->key << ": RR case, left rotation performed." << endl;
            return rotateLeft(root);
        }
        cout << "Imbalance at " << root->key << ": RL case, right then left rotation performed." << endl;
        root->right = rotateRight(root->right);
        return rotateLeft(root);
    }
    return root;
}

int countAVL(const AVLNode* root) {
    if (root == nullptr) {
        return 0;
    }
    return 1 + countAVL(root->left) + countAVL(root->right);
}

void printLevelOrder(const AVLNode* root) {
    cout << "Level order:";
    if (root == nullptr) {
        cout << " (empty tree)" << endl;
        return;
    }
    Queue<const AVLNode*> q(countAVL(root));
    q.enqueue(root);
    while (!q.isEmpty()) {
        const AVLNode* cur;
        q.dequeue(cur);
        cout << " " << cur->key;
        if (cur->left != nullptr) {
            q.enqueue(cur->left);
        }
        if (cur->right != nullptr) {
            q.enqueue(cur->right);
        }
    }
    cout << endl;
}

void toList(const AVLNode* root, IntList& list) {
    if (root == nullptr) {
        return;
    }
    toList(root->left, list);
    list.append(root->key);
    toList(root->right, list);
}

void deleteAVL(AVLNode* root) {
    if (root == nullptr) {
        return;
    }
    deleteAVL(root->left);
    deleteAVL(root->right);
    delete root;
}

int main() {
    AVLNode* root = nullptr;
    int keys[] = {35, 20, 25, 65, 80, 45, 10};
    for (int i = 0; i < 7; i++) {
        root = insertAVL(root, keys[i]);
    }
    printLevelOrder(root);
    IntList list;
    toList(root, list);
    cout << "Keys in a list: ";
    list.print();
    cout << "Height: " << heightOf(root) << ", balance factor of root: " << balanceFactor(root) << endl;

    cout << "Inserting 1 to 7 in order:" << endl;
    AVLNode* root2 = nullptr;
    for (int i = 1; i <= 7; i++) {
        root2 = insertAVL(root2, i);
    }
    printLevelOrder(root2);
    IntList list2;
    toList(root2, list2);
    cout << "Keys in a list: ";
    list2.print();
    cout << "Height: " << heightOf(root2) << endl;

    AVLNode* empty = nullptr;
    cout << "Empty tree: ";
    printLevelOrder(empty);

    // Extra test from the testing guide
    cout << "\nInserting 7 to 1 in order:" << endl;
    AVLNode* root3 = nullptr;
    for (int i = 7; i >= 1; i--) {
        root3 = insertAVL(root3, i);
    }
    root3 = insertAVL(root3, 4);   // duplicate, ignored
    printLevelOrder(root3);
    IntList list3;
    toList(root3, list3);
    cout << "Keys in a list: ";
    list3.print();
    cout << "Height: " << heightOf(root3) << endl;

    deleteAVL(root);
    deleteAVL(root2);
    deleteAVL(root3);
    return 0;
}
