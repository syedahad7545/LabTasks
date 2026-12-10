#include <iostream>

using namespace std;

// LinkedStack template copied from Task 1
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

class Graph {
private:
    struct Edge { int to; Edge* next; };
    Edge** adj;               // adj[v] is the list of neighbours of v
    int V;

    bool validVertex(int v) const {
        return v >= 0 && v < V;
    }

    bool hasEdge(int u, int v) const {
        for (Edge* e = adj[u]; e != nullptr; e = e->next) {
            if (e->to == v) {
                return true;
            }
        }
        return false;
    }

    // inserts v into the list of u so the list stays in ascending order
    void insertSorted(int u, int v) {
        Edge* newEdge = new Edge;
        newEdge->to = v;
        if (adj[u] == nullptr || v < adj[u]->to) {
            newEdge->next = adj[u];
            adj[u] = newEdge;
            return;
        }
        Edge* cur = adj[u];
        while (cur->next != nullptr && cur->next->to < v) {
            cur = cur->next;
        }
        newEdge->next = cur->next;
        cur->next = newEdge;
    }

    // recursive DFS helper: visits v, then every unvisited neighbour
    void dfsHelper(int v, bool visited[], bool print) const {
        visited[v] = true;
        if (print) {
            cout << " " << v;
        }
        for (Edge* e = adj[v]; e != nullptr; e = e->next) {
            if (!visited[e->to]) {
                dfsHelper(e->to, visited, print);
            }
        }
    }

    // goes to the end of the list first, then pushes on the way back,
    // so the smallest neighbour ends up on top of the stack
    void pushNeighbours(Edge* e, LinkedStack<int>& s, const bool visited[]) const {
        if (e == nullptr) {
            return;
        }
        pushNeighbours(e->next, s, visited);
        if (!visited[e->to]) {
            s.push(e->to);
        }
    }

public:
    Graph(int vertices) {
        V = (vertices < 0) ? 0 : vertices;
        adj = new Edge*[V];
        for (int i = 0; i < V; i++) {
            adj[i] = nullptr;
        }
    }

    ~Graph() {
        for (int i = 0; i < V; i++) {
            while (adj[i] != nullptr) {
                Edge* temp = adj[i];
                adj[i] = adj[i]->next;
                delete temp;
            }
        }
        delete[] adj;
    }

    bool addEdge(int u, int v) {
        if (!validVertex(u) || !validVertex(v) || u == v || hasEdge(u, v)) {
            return false;
        }
        insertSorted(u, v);
        insertSorted(v, u);
        return true;
    }

    void printAdjacency() const {
        for (int i = 0; i < V; i++) {
            cout << i << ":";
            if (adj[i] == nullptr) {
                cout << " (none)";
            }
            for (Edge* e = adj[i]; e != nullptr; e = e->next) {
                cout << " " << e->to;
            }
            cout << endl;
        }
    }

    void bfs(int start) const {
        cout << "BFS from " << start << ":";
        if (!validVertex(start)) {
            cout << " invalid vertex" << endl;
            return;
        }
        bool* visited = new bool[V];
        for (int i = 0; i < V; i++) {
            visited[i] = false;
        }
        Queue<int> q(V);
        visited[start] = true;
        q.enqueue(start);
        while (!q.isEmpty()) {
            int v;
            q.dequeue(v);
            cout << " " << v;
            for (Edge* e = adj[v]; e != nullptr; e = e->next) {
                if (!visited[e->to]) {
                    visited[e->to] = true;
                    q.enqueue(e->to);
                }
            }
        }
        cout << endl;
        delete[] visited;
    }

    void dfs(int start) const {
        cout << "DFS from " << start << " (recursive):";
        if (!validVertex(start)) {
            cout << " invalid vertex" << endl;
            return;
        }
        bool* visited = new bool[V];
        for (int i = 0; i < V; i++) {
            visited[i] = false;
        }
        dfsHelper(start, visited, true);
        cout << endl;
        delete[] visited;
    }

    void dfsWithStack(int start) const {
        cout << "DFS from " << start << " (stack):";
        if (!validVertex(start)) {
            cout << " invalid vertex" << endl;
            return;
        }
        bool* visited = new bool[V];
        for (int i = 0; i < V; i++) {
            visited[i] = false;
        }
        LinkedStack<int> s;
        s.push(start);
        int v;
        while (s.pop(v)) {
            if (visited[v]) {
                continue;
            }
            visited[v] = true;
            cout << " " << v;
            pushNeighbours(adj[v], s, visited);
        }
        cout << endl;
        delete[] visited;
    }

    int shortestPath(int u, int v) const {
        if (!validVertex(u) || !validVertex(v)) {
            return -1;
        }
        int* dist = new int[V];
        for (int i = 0; i < V; i++) {
            dist[i] = -1;    // -1 means not reached yet
        }
        Queue<int> q(V);
        dist[u] = 0;
        q.enqueue(u);
        while (!q.isEmpty()) {
            int cur;
            q.dequeue(cur);
            for (Edge* e = adj[cur]; e != nullptr; e = e->next) {
                if (dist[e->to] == -1) {
                    dist[e->to] = dist[cur] + 1;
                    q.enqueue(e->to);
                }
            }
        }
        int result = dist[v];
        delete[] dist;
        return result;
    }

    bool hasPath(int u, int v) const {
        return shortestPath(u, v) != -1;
    }

    int countComponents() const {
        bool* visited = new bool[V];
        for (int i = 0; i < V; i++) {
            visited[i] = false;
        }
        int components = 0;
        for (int i = 0; i < V; i++) {
            if (!visited[i]) {
                dfsHelper(i, visited, false);
                components++;
            }
        }
        delete[] visited;
        return components;
    }
};

int main() {
    Graph g(8);
    g.addEdge(0, 1);
    g.addEdge(0, 2);
    g.addEdge(1, 3);
    g.addEdge(2, 3);
    g.addEdge(2, 4);
    g.addEdge(3, 5);
    g.addEdge(4, 5);
    g.addEdge(6, 7);

    cout << "addEdge(1, 0) again: " << (g.addEdge(1, 0) ? "added" : "rejected") << endl;
    cout << "addEdge(3, 9): " << (g.addEdge(3, 9) ? "added" : "rejected") << endl;
    cout << "addEdge(4, 4): " << (g.addEdge(4, 4) ? "added" : "rejected") << endl;

    g.printAdjacency();
    g.bfs(0);
    g.dfs(0);
    g.dfsWithStack(0);
    g.bfs(6);
    g.dfsWithStack(6);
    g.dfsWithStack(9);

    cout << "shortestPath(0, 5) = " << g.shortestPath(0, 5) << endl;
    cout << "shortestPath(0, 4) = " << g.shortestPath(0, 4) << endl;
    cout << "shortestPath(5, 5) = " << g.shortestPath(5, 5) << endl;
    cout << "shortestPath(0, 7) = " << g.shortestPath(0, 7) << endl;
    cout << "hasPath(6, 7): " << (g.hasPath(6, 7) ? "yes" : "no") << endl;
    cout << "hasPath(0, 6): " << (g.hasPath(0, 6) ? "yes" : "no") << endl;
    cout << "Connected components: " << g.countComponents() << endl;

    g.addEdge(5, 6);
    cout << "After addEdge(5, 6), connected components: " << g.countComponents() << endl;
    g.dfs(0);
    g.dfsWithStack(0);

    // Extra tests from the testing guide
    cout << "\nExtra tests:" << endl;
    Graph g2(4);
    g2.addEdge(0, 1);
    g2.addEdge(1, 2);
    g2.printAdjacency();     // vertex 3 has no edges
    cout << "shortestPath(0, 3) = " << g2.shortestPath(0, 3) << endl;
    g2.bfs(-1);
    g2.dfs(4);
    for (int v = 0; v < 4; v++) {
        g2.dfs(v);
        g2.dfsWithStack(v);
    }
    cout << "Connected components: " << g2.countComponents() << endl;

    return 0;
}
