#include <iostream>
#include <climits>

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

struct TreeNode {
    int data;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int d) {
        data = d;
        left = nullptr;
        right = nullptr;
    }
};

TreeNode* insertBST(TreeNode* root, int v) {
    if (root == nullptr) {
        return new TreeNode(v);
    }
    if (v < root->data) {
        root->left = insertBST(root->left, v);
    } else if (v > root->data) {
        root->right = insertBST(root->right, v);
    }
    // duplicate is ignored
    return root;
}

void inorder(const TreeNode* root) {
    if (root == nullptr) {
        return;
    }
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

void preorder(const TreeNode* root) {
    if (root == nullptr) {
        return;
    }
    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
}

void postorder(const TreeNode* root) {
    if (root == nullptr) {
        return;
    }
    postorder(root->left);
    postorder(root->right);
    cout << root->data << " ";
}

int countNodes(const TreeNode* root) {
    if (root == nullptr) {
        return 0;
    }
    return 1 + countNodes(root->left) + countNodes(root->right);
}

int height(const TreeNode* root) {
    if (root == nullptr) {
        return -1;
    }
    int lh = height(root->left);
    int rh = height(root->right);
    return 1 + (lh > rh ? lh : rh);
}

int countLeaves(const TreeNode* root) {
    if (root == nullptr) {
        return 0;
    }
    if (root->left == nullptr && root->right == nullptr) {
        return 1;
    }
    return countLeaves(root->left) + countLeaves(root->right);
}

const TreeNode* lca(const TreeNode* root, int a, int b) {
    if (root == nullptr) {
        return nullptr;
    }
    if (a < root->data && b < root->data) {
        return lca(root->left, a, b);
    }
    if (a > root->data && b > root->data) {
        return lca(root->right, a, b);
    }
    // root lies between a and b (or equals one of them)
    return root;
}

// every node must be strictly inside (low, high)
bool isBSTHelper(const TreeNode* root, long low, long high) {
    if (root == nullptr) {
        return true;
    }
    if (root->data <= low || root->data >= high) {
        return false;
    }
    return isBSTHelper(root->left, low, root->data) &&
           isBSTHelper(root->right, root->data, high);
}

bool isBST(const TreeNode* root) {
    return isBSTHelper(root, (long)INT_MIN - 1, (long)INT_MAX + 1);
}

void printLevels(const TreeNode* root) {
    if (root == nullptr) {
        cout << "(empty tree)" << endl;
        return;
    }
    Queue<const TreeNode*> q(countNodes(root));
    q.enqueue(root);
    int level = 0;
    while (!q.isEmpty()) {
        int levelSize = q.size();
        cout << "Level " << level << ":";
        for (int i = 0; i < levelSize; i++) {
            const TreeNode* cur;
            q.dequeue(cur);
            cout << " " << cur->data;
            if (cur->left != nullptr) {
                q.enqueue(cur->left);
            }
            if (cur->right != nullptr) {
                q.enqueue(cur->right);
            }
        }
        cout << endl;
        level++;
    }
}

void deleteTree(TreeNode* root) {
    if (root == nullptr) {
        return;
    }
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

int main() {
    TreeNode* root = nullptr;
    int values[] = {50, 30, 70, 20, 40, 60, 80, 45, 40};
    for (int i = 0; i < 9; i++) {
        root = insertBST(root, values[i]);
    }

    cout << "Inorder:   ";
    inorder(root);
    cout << endl;
    cout << "Preorder:  ";
    preorder(root);
    cout << endl;
    cout << "Postorder: ";
    postorder(root);
    cout << endl;

    printLevels(root);
    cout << "Height: " << height(root) << ", leaves: " << countLeaves(root) << endl;

    cout << "LCA(45, 20) = " << lca(root, 45, 20)->data << endl;
    cout << "LCA(45, 60) = " << lca(root, 45, 60)->data << endl;
    cout << "LCA(60, 80) = " << lca(root, 60, 80)->data << endl;
    cout << "LCA(30, 45) = " << lca(root, 30, 45)->data << endl;
    cout << "isBST: " << (isBST(root) ? "yes" : "no") << endl;

    // Hand-made tree: 10 with left child 5, and 15 as right child of 5
    TreeNode* bad = new TreeNode(10);
    bad->left = new TreeNode(5);
    bad->left->right = new TreeNode(15);
    cout << "Hand-made tree (10, left 5, right child of 5 is 15): isBST: "
         << (isBST(bad) ? "yes" : "no") << endl;

    TreeNode* empty = nullptr;
    cout << "Empty tree: ";
    printLevels(empty);
    cout << "Empty tree: height " << height(empty) << ", leaves " << countLeaves(empty)
         << ", isBST " << (isBST(empty) ? "yes" : "no") << endl;

    // Extra tests from the testing guide
    cout << "\nExtra tests:" << endl;
    TreeNode* single = insertBST(nullptr, 5);
    cout << "One node: ";
    printLevels(single);
    cout << "One node: height " << height(single) << ", leaves " << countLeaves(single) << endl;

    TreeNode* chain = nullptr;
    for (int i = 1; i <= 4; i++) {
        chain = insertBST(chain, i);
    }
    cout << "Right chain 1 2 3 4, nodes " << countNodes(chain) << ":" << endl;
    printLevels(chain);
    cout << "Height " << height(chain) << ", isBST " << (isBST(chain) ? "yes" : "no") << endl;

    deleteTree(root);
    deleteTree(bad);
    deleteTree(single);
    deleteTree(chain);
    return 0;
}
