#include <iostream>
#include <string>

using namespace std;

class TextClass {
public:
    string id;
    int freq;
    TextClass(const string& s = "", int f = 0) : id(s), freq(f) {}
};

struct Node {
    string id;
    int freq;
    Node* left;
    Node* right;
    Node(const string& id, int freq);
};

Node::Node(const string& id, int freq) : id(id), freq(freq), left(nullptr), right(nullptr) {}

class SinglyListPQ {
private:
    struct Item {
        Node* data;
        Item* next;
    };
    Item* head;
    int count;
public:
    SinglyListPQ();
    ~SinglyListPQ();
    bool insert(Node* n);
    Node* removeMin();
    int size() const;
    bool isEmpty() const;
};

SinglyListPQ::SinglyListPQ() : head(nullptr), count(0) {}

SinglyListPQ::~SinglyListPQ() {
    while (head != nullptr) {
        Item* temp = head;
        head = head->next;
        delete temp;
    }
}

bool SinglyListPQ::insert(Node* n) {
    Item* item = new Item{n, nullptr};
    if (head == nullptr || n->freq < head->data->freq) {
        item->next = head;
        head = item;
    } else {
        Item* curr = head;
        while (curr->next != nullptr && curr->next->data->freq <= n->freq) {
            curr = curr->next;
        }
        item->next = curr->next;
        curr->next = item;
    }
    count++;
    return true;
}

Node* SinglyListPQ::removeMin() {
    if (head == nullptr) {
        return nullptr;
    }
    Item* temp = head;
    Node* n = temp->data;
    head = head->next;
    delete temp;
    count--;
    return n;
}

int SinglyListPQ::size() const {
    return count;
}

bool SinglyListPQ::isEmpty() const {
    return count == 0;
}

class DoublyListPQ {
private:
    struct Item {
        Node* data;
        Item* prev;
        Item* next;
    };
    Item* head;
    Item* tail;
    int count;
public:
    DoublyListPQ();
    ~DoublyListPQ();
    bool insert(Node* n);
    Node* removeMin();
    int size() const;
    bool isEmpty() const;
};

DoublyListPQ::DoublyListPQ() : head(nullptr), tail(nullptr), count(0) {}

DoublyListPQ::~DoublyListPQ() {
    while (head != nullptr) {
        Item* temp = head;
        head = head->next;
        delete temp;
    }
}

bool DoublyListPQ::insert(Node* n) {
    Item* item = new Item{n, nullptr, nullptr};
    Item* curr = tail;
    while (curr != nullptr && curr->data->freq > n->freq) {
        curr = curr->prev;
    }
    if (curr == nullptr) {
        item->next = head;
        if (head != nullptr) {
            head->prev = item;
        } else {
            tail = item;
        }
        head = item;
    } else {
        item->prev = curr;
        item->next = curr->next;
        if (curr->next != nullptr) {
            curr->next->prev = item;
        } else {
            tail = item;
        }
        curr->next = item;
    }
    count++;
    return true;
}

Node* DoublyListPQ::removeMin() {
    if (head == nullptr) {
        return nullptr;
    }
    Item* temp = head;
    Node* n = temp->data;
    head = head->next;
    if (head != nullptr) {
        head->prev = nullptr;
    } else {
        tail = nullptr;
    }
    delete temp;
    count--;
    return n;
}

int DoublyListPQ::size() const {
    return count;
}

bool DoublyListPQ::isEmpty() const {
    return count == 0;
}

class HeapPQ {
private:
    Node** arr;
    int count;
    int capacity;
    void heapifyUp(int index);
    void heapifyDown(int index);
public:
    HeapPQ(int capacity);
    ~HeapPQ();
    bool insert(Node* n);
    Node* removeMin();
    int size() const;
    bool isEmpty() const;
};

HeapPQ::HeapPQ(int capacity) : count(0), capacity(capacity) {
    arr = new Node*[capacity];
}

HeapPQ::~HeapPQ() {
    delete[] arr;
}

void HeapPQ::heapifyUp(int index) {
    while (index > 0 && arr[index]->freq < arr[(index - 1) / 2]->freq) {
        int parent = (index - 1) / 2;
        Node* temp = arr[index];
        arr[index] = arr[parent];
        arr[parent] = temp;
        index = parent;
    }
}

void HeapPQ::heapifyDown(int index) {
    while (true) {
        int l = 2 * index + 1;
        int r = 2 * index + 2;
        int smallest = index;
        if (l < count && arr[l]->freq < arr[smallest]->freq) {
            smallest = l;
        }
        if (r < count && arr[r]->freq < arr[smallest]->freq) {
            smallest = r;
        }
        if (smallest == index) {
            break;
        }
        Node* temp = arr[index];
        arr[index] = arr[smallest];
        arr[smallest] = temp;
        index = smallest;
    }
}

bool HeapPQ::insert(Node* n) {
    if (count == capacity) {
        return false;
    }
    arr[count] = n;
    heapifyUp(count);
    count++;
    return true;
}

Node* HeapPQ::removeMin() {
    if (count == 0) {
        return nullptr;
    }
    Node* n = arr[0];
    arr[0] = arr[count - 1];
    count--;
    heapifyDown(0);
    return n;
}

int HeapPQ::size() const {
    return count;
}

bool HeapPQ::isEmpty() const {
    return count == 0;
}

template<typename PQ>
Node* buildBottomUp(const TextClass arr[], int n, PQ& pq) {
    if (n <= 0) {
        return nullptr;
    }
    for (int i = 0; i < n; i++) {
        pq.insert(new Node(arr[i].id, arr[i].freq));
    }
    while (pq.size() > 1) {
        Node* first = pq.removeMin();
        Node* second = pq.removeMin();
        Node* parent = new Node("", first->freq + second->freq);
        parent->left = first;
        parent->right = second;
        pq.insert(parent);
    }
    return pq.removeMin();
}

void sortDescending(TextClass arr[], int n) {
    for (int i = 1; i < n; i++) {
        TextClass key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j].freq < key.freq) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

Node* buildTopDown(const TextClass arr[], int lo, int hi) {
    if (lo > hi) {
        return nullptr;
    }
    if (lo == hi) {
        return new Node(arr[lo].id, arr[lo].freq);
    }
    int total = 0;
    for (int i = lo; i <= hi; i++) {
        total += arr[i].freq;
    }
    int k = lo;
    int bestDiff = -1;
    int leftSum = 0;
    for (int i = lo; i < hi; i++) {
        leftSum += arr[i].freq;
        int diff = leftSum - (total - leftSum);
        if (diff < 0) {
            diff = -diff;
        }
        if (bestDiff == -1 || diff < bestDiff) {
            bestDiff = diff;
            k = i;
        }
    }
    Node* root = new Node("", total);
    root->left = buildTopDown(arr, lo, k);
    root->right = buildTopDown(arr, k + 1, hi);
    return root;
}

void printCodes(Node* root, const string& code) {
    if (root == nullptr) {
        return;
    }
    if (root->left == nullptr && root->right == nullptr) {
        cout << "ID: " << root->id << " | Code: " << (code == "" ? "0" : code)
             << " | Frequency: " << root->freq << endl;
        return;
    }
    printCodes(root->left, code + "0");
    printCodes(root->right, code + "1");
}

int totalBits(const Node* root, int depth) {
    if (root == nullptr) {
        return 0;
    }
    if (root->left == nullptr && root->right == nullptr) {
        return root->freq * (depth == 0 ? 1 : depth);
    }
    return totalBits(root->left, depth + 1) + totalBits(root->right, depth + 1);
}

bool sameTree(const Node* a, const Node* b) {
    if (a == nullptr && b == nullptr) {
        return true;
    }
    if (a == nullptr || b == nullptr) {
        return false;
    }
    return a->id == b->id && a->freq == b->freq &&
           sameTree(a->left, b->left) && sameTree(a->right, b->right);
}

void deleteTree(Node* root) {
    if (root == nullptr) {
        return;
    }
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

int main() {
    const int n = 5;
    TextClass arr[n] = {TextClass("A", 10), TextClass("B", 26), TextClass("C", 8),
                        TextClass("D", 11), TextClass("E", 9)};

    cout << "Symbols:";
    for (int i = 0; i < n; i++) {
        cout << " " << arr[i].id << ":" << arr[i].freq;
    }
    cout << endl;

    SinglyListPQ singlyPQ;
    Node* singlyTree = buildBottomUp(arr, n, singlyPQ);
    cout << "Bottom-up with a singly linked list" << endl;
    printCodes(singlyTree, "");
    int bottomUpBits = totalBits(singlyTree, 0);
    cout << "Total bits: " << bottomUpBits << endl;

    DoublyListPQ doublyPQ;
    Node* doublyTree = buildBottomUp(arr, n, doublyPQ);
    cout << "Bottom-up with a doubly linked list" << endl;
    cout << "Total bits: " << totalBits(doublyTree, 0) << endl;
    cout << "Same tree as the singly linked list version: "
         << (sameTree(singlyTree, doublyTree) ? "yes" : "no") << endl;

    HeapPQ heapPQ(n);
    Node* heapTree = buildBottomUp(arr, n, heapPQ);
    cout << "Bottom-up with a heap" << endl;
    cout << "Total bits: " << totalBits(heapTree, 0) << endl;
    cout << "Same tree as the singly linked list version: "
         << (sameTree(singlyTree, heapTree) ? "yes" : "no") << endl;

    sortDescending(arr, n);
    Node* topDownTree = buildTopDown(arr, 0, n - 1);
    cout << "Top-down" << endl;
    printCodes(topDownTree, "");
    int topDownBits = totalBits(topDownTree, 0);
    cout << "Total bits: " << topDownBits << endl;

    cout << "Bottom-up: " << bottomUpBits << " bits, top-down: " << topDownBits << " bits" << endl;

    deleteTree(singlyTree);
    deleteTree(doublyTree);
    deleteTree(heapTree);
    deleteTree(topDownTree);

    return 0;
}
