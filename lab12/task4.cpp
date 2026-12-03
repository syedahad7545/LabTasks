#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

class ChainedHashTable {
private:
    struct Node {
        int id;
        string owner;
        Node* next;
        Node(int i, const string& o, Node* n = nullptr) : id(i), owner(o), next(n) {}
    };
    Node** table;
    int tableSize;
    int count;
    mutable int probes;

    int hashOf(int id) const {
        return id % tableSize;
    }

public:
    ChainedHashTable(int size) {
        tableSize = (size < 1) ? 1 : size;
        table = new Node*[tableSize];
        for (int i = 0; i < tableSize; i++) {
            table[i] = nullptr;
        }
        count = 0;
        probes = 0;
    }

    ~ChainedHashTable() {
        clear();
        delete[] table;
    }

    bool insert(int id, const string& owner) {
        int idx = hashOf(id);
        Node* curr = table[idx];
        while (curr != nullptr) {
            if (curr->id == id) return false;
            curr = curr->next;
        }
        // New node goes at the front of the chain.
        table[idx] = new Node(id, owner, table[idx]);
        count++;
        return true;
    }

    bool search(int id, string& owner) const {
        int idx = hashOf(id);
        probes = 0;
        Node* curr = table[idx];
        while (curr != nullptr) {
            probes++;
            if (curr->id == id) {
                owner = curr->owner;
                return true;
            }
            curr = curr->next;
        }
        return false;
    }

    bool update(int id, const string& newOwner) {
        int idx = hashOf(id);
        Node* curr = table[idx];
        while (curr != nullptr) {
            if (curr->id == id) {
                curr->owner = newOwner;
                return true;
            }
            curr = curr->next;
        }
        return false;
    }

    bool remove(int id) {
        int idx = hashOf(id);
        Node* curr = table[idx];
        Node* prev = nullptr;
        while (curr != nullptr) {
            if (curr->id == id) {
                // First node: move the head. Otherwise link prev past curr.
                if (prev == nullptr) table[idx] = curr->next;
                else prev->next = curr->next;
                delete curr;
                count--;
                return true;
            }
            prev = curr;
            curr = curr->next;
        }
        return false;
    }

    int size() const { return count; }
    double loadFactor() const { return (double)count / tableSize; }
    int lastProbes() const { return probes; }

    int emptyBuckets() const {
        int empty = 0;
        for (int i = 0; i < tableSize; i++) {
            if (table[i] == nullptr) empty++;
        }
        return empty;
    }

    int longestChain() const {
        int longest = 0;
        for (int i = 0; i < tableSize; i++) {
            int len = 0;
            Node* curr = table[i];
            while (curr != nullptr) {
                len++;
                curr = curr->next;
            }
            if (len > longest) longest = len;
        }
        return longest;
    }

    int collisions() const {
        // Every record beyond the first one in its slot is a collision.
        int nonEmpty = tableSize - emptyBuckets();
        return count - nonEmpty;
    }

    void printTable() const {
        for (int i = 0; i < tableSize; i++) {
            cout << "[" << i << "] : ";
            if (table[i] == nullptr) {
                cout << "(empty)\n";
            } else {
                Node* curr = table[i];
                while (curr != nullptr) {
                    cout << curr->id;
                    if (curr->next != nullptr) cout << " -> ";
                    curr = curr->next;
                }
                cout << "\n";
            }
        }
    }

    void printStats() const {
        cout << fixed << setprecision(2);
        cout << "Records: " << count << ", table size: " << tableSize
             << ", load factor: " << loadFactor() << "\n";
        cout << "Empty buckets: " << emptyBuckets()
             << ", longest chain: " << longestChain()
             << ", collisions: " << collisions() << "\n";
    }

    void clear() {
        for (int i = 0; i < tableSize; i++) {
            Node* curr = table[i];
            while (curr != nullptr) {
                Node* temp = curr;
                curr = curr->next;
                delete temp;
            }
            table[i] = nullptr;
        }
        count = 0;
    }
};

int main() {
    ChainedHashTable ht(11);
    int ids[] = {4226, 7279, 5896, 1354, 6918, 7798, 3720, 3388};
    string owners[] = {"Ali Raza", "Sara Khan", "Hamza Malik", "Noor Fatima",
                       "Bilal Ahmed", "Hira Tariq", "Usman Sheikh", "Zainab Iqbal"};

    cout << "===== Step 1: Insert =====\n";
    for (int i = 0; i < 8; i++) {
        ht.insert(ids[i], owners[i]);
    }
    cout << "Insert 4226 again: " << (ht.insert(4226, "Ali Raza") ? "done" : "rejected (duplicate)") << "\n";
    ht.printTable();
    ht.printStats();

    cout << "===== Step 2: Search and update =====\n";
    string owner;
    if (ht.search(3388, owner))
        cout << "Search 3388: found, owner " << owner << " (nodes checked: " << ht.lastProbes() << ")\n";
    if (!ht.search(1111, owner))
        cout << "Search 1111: not found (nodes checked: " << ht.lastProbes() << ")\n";
    if (ht.update(6918, "Bilal Hussain"))
        cout << "Update 6918 to Bilal Hussain: done\n";
    if (ht.search(6918, owner))
        cout << "Search 6918: found, owner " << owner << " (nodes checked: " << ht.lastProbes() << ")\n";

    // 7798 is the first node of chain 10.
    cout << "===== Step 3: Remove =====\n";
    cout << "Remove 7798: " << (ht.remove(7798) ? "removed" : "not found") << "\n";
    cout << "Remove 1234: " << (ht.remove(1234) ? "removed" : "not found") << "\n";
    if (ht.search(3720, owner))
        cout << "Search 3720: found, owner " << owner << " (nodes checked: " << ht.lastProbes() << ")\n";
    ht.printTable();
    ht.printStats();

    cout << "===== Step 4: Insert after remove =====\n";
    if (ht.insert(1025, "Maryam Anwar"))
        cout << "Insert 1025 (Maryam Anwar): done\n";
    ht.printTable();
    ht.printStats();

    return 0;
}
