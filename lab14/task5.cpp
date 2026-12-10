#include <iostream>
#include <string>

using namespace std;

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

struct HNode {
    char symbol;           // '*' for an internal node
    int freq;
    HNode* left;
    HNode* right;
    HNode(char s, int f) {
        symbol = s;
        freq = f;
        left = nullptr;
        right = nullptr;
    }
};

class PriorityQueue {      // smallest freq leaves first (min-heap array)
private:
    HNode** arr;
    int count;
    int capacity;

    void swapNodes(int i, int j) {
        HNode* temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }

    void heapifyUp(int i) {
        while (i > 0) {
            int parent = (i - 1) / 2;
            if (!(arr[i]->freq < arr[parent]->freq)) {
                break;
            }
            swapNodes(i, parent);
            i = parent;
        }
    }

    void heapifyDown(int i) {
        while (true) {
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            int smallest = i;
            if (left < count && arr[left]->freq < arr[smallest]->freq) {
                smallest = left;
            }
            if (right < count && arr[right]->freq < arr[smallest]->freq) {
                smallest = right;
            }
            if (smallest == i) {
                break;
            }
            swapNodes(i, smallest);
            i = smallest;
        }
    }

public:
    PriorityQueue(int cap) {
        capacity = (cap < 1) ? 1 : cap;
        arr = new HNode*[capacity];
        count = 0;
    }

    ~PriorityQueue() {
        delete[] arr;      // frees only the array, never the nodes
    }

    bool insert(HNode* n) {
        if (count == capacity) {
            return false;
        }
        arr[count] = n;
        count++;
        heapifyUp(count - 1);
        return true;
    }

    HNode* removeMin() {
        if (count == 0) {
            return nullptr;
        }
        HNode* minNode = arr[0];
        arr[0] = arr[count - 1];
        count--;
        heapifyDown(0);
        return minNode;
    }

    HNode* peekMin() const {
        if (count == 0) {
            return nullptr;
        }
        return arr[0];
    }

    int size() const { return count; }
    bool isEmpty() const { return count == 0; }
};

HNode* buildHuffman(const char symbols[], const int freq[], int n) {
    if (n <= 0) {
        return nullptr;
    }
    PriorityQueue pq(n);
    for (int i = 0; i < n; i++) {
        pq.insert(new HNode(symbols[i], freq[i]));
    }
    while (pq.size() > 1) {
        HNode* first = pq.removeMin();
        HNode* second = pq.removeMin();
        HNode* parent = new HNode('*', first->freq + second->freq);
        parent->left = first;
        parent->right = second;
        pq.insert(parent);
    }
    return pq.removeMin();
}

bool isLeaf(const HNode* n) {
    return n->left == nullptr && n->right == nullptr;
}

void printCodes(const HNode* root, const string& code) {
    if (root == nullptr) {
        return;
    }
    if (isLeaf(root)) {
        // a tree with a single leaf gets the code 0
        cout << "Symbol: " << root->symbol << " | Code: " << (code.empty() ? "0" : code)
             << " | Frequency: " << root->freq << endl;
        return;
    }
    printCodes(root->left, code + "0");
    printCodes(root->right, code + "1");
}

int totalBits(const HNode* root, int depth) {
    if (root == nullptr) {
        return 0;
    }
    if (isLeaf(root)) {
        int length = (depth == 0) ? 1 : depth;
        return root->freq * length;
    }
    return totalBits(root->left, depth + 1) + totalBits(root->right, depth + 1);
}

// recursive helper: builds the path to the leaf of c, removes the last bit on a wrong branch
bool findCode(const HNode* node, char c, string& path) {
    if (node == nullptr) {
        return false;
    }
    if (isLeaf(node)) {
        return node->symbol == c;
    }
    path.push_back('0');
    if (findCode(node->left, c, path)) {
        return true;
    }
    path.pop_back();
    path.push_back('1');
    if (findCode(node->right, c, path)) {
        return true;
    }
    path.pop_back();
    return false;
}

string encode(const HNode* root, const string& text) {
    if (root == nullptr) {
        return "";
    }
    string result = "";
    for (int i = 0; i < (int)text.size(); i++) {
        string path = "";
        if (!findCode(root, text[i], path)) {
            return "";
        }
        if (path.empty()) {
            path = "0";   // single leaf tree
        }
        result += path;
    }
    return result;
}

string decode(const HNode* root, const string& bits) {
    string result = "";
    if (root == nullptr) {
        return result;
    }
    if (isLeaf(root)) {
        for (int i = 0; i < (int)bits.size(); i++) {
            result += root->symbol;
        }
        return result;
    }
    const HNode* cur = root;
    for (int i = 0; i < (int)bits.size(); i++) {
        if (bits[i] == '0') {
            cur = cur->left;
        } else {
            cur = cur->right;
        }
        if (isLeaf(cur)) {
            result += cur->symbol;
            cur = root;
        }
    }
    return result;
}

int countHNodes(const HNode* root) {
    if (root == nullptr) {
        return 0;
    }
    return 1 + countHNodes(root->left) + countHNodes(root->right);
}

void printLevelFreq(const HNode* root) {
    cout << "Level order (frequencies):";
    if (root == nullptr) {
        cout << " (empty tree)" << endl;
        return;
    }
    Queue<const HNode*> q(countHNodes(root));
    q.enqueue(root);
    while (!q.isEmpty()) {
        const HNode* cur;
        q.dequeue(cur);
        cout << " " << cur->freq;
        if (cur->left != nullptr) {
            q.enqueue(cur->left);
        }
        if (cur->right != nullptr) {
            q.enqueue(cur->right);
        }
    }
    cout << endl;
}

void deleteHuffman(HNode* root) {
    if (root == nullptr) {
        return;
    }
    deleteHuffman(root->left);
    deleteHuffman(root->right);
    delete root;
}

int main() {
    char symbols[] = {'a', 'b', 'c', 'd', 'e', 'f'};
    int freq[] = {5, 9, 12, 13, 16, 45};
    HNode* root = buildHuffman(symbols, freq, 6);

    cout << "Root frequency: " << root->freq << endl;
    printCodes(root, "");
    printLevelFreq(root);
    cout << "Total bits: " << totalBits(root, 0) << endl;

    string bits = encode(root, "fade");
    cout << "Encode fade: " << bits << " (" << bits.size() << " bits)" << endl;
    cout << "Decode " << bits << ": " << decode(root, bits) << endl;
    cout << "Decode 1111110100: " << decode(root, "1111110100") << endl;
    cout << "Encode fax (x is not in the tree): \"" << encode(root, "fax") << "\"" << endl;

    char single[] = {'x'};
    int singleFreq[] = {9};
    HNode* one = buildHuffman(single, singleFreq, 1);
    cout << "Single symbol: ";
    printCodes(one, "");
    cout << "Encode xxx: " << encode(one, "xxx") << endl;

    HNode* none = buildHuffman(symbols, freq, 0);
    cout << "n = 0 returns null: " << (none == nullptr ? "yes" : "no") << endl;

    // Extra tests from the testing guide
    cout << "\nExtra tests:" << endl;
    char two[] = {'p', 'q'};
    int twoFreq[] = {3, 7};
    HNode* twoTree = buildHuffman(two, twoFreq, 2);
    cout << "Two symbols:" << endl;
    printCodes(twoTree, "");
    string enc = encode(root, "cabbed");
    cout << "Encode cabbed: " << enc << ", decode back: " << decode(root, enc) << endl;

    int ascending[] = {1, 2, 3, 4, 5};
    int descending[] = {50, 40, 30, 20, 10};
    int mixed[] = {7, 2, 9, 1, 5};
    int* tests[] = {ascending, descending, mixed};
    const char* names[] = {"ascending", "descending", "mixed"};
    for (int t = 0; t < 3; t++) {
        PriorityQueue pq(5);
        for (int i = 0; i < 5; i++) {
            pq.insert(new HNode('?', tests[t][i]));
        }
        cout << "PriorityQueue " << names[t] << " -> removeMin order:";
        HNode* n;
        while ((n = pq.removeMin()) != nullptr) {
            cout << " " << n->freq;
            delete n;
        }
        cout << ", empty removeMin is nullptr: " << (pq.removeMin() == nullptr ? "yes" : "no") << endl;
    }

    deleteHuffman(root);
    deleteHuffman(one);
    deleteHuffman(twoTree);
    return 0;
}
