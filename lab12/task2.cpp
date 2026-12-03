#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

enum State { EMPTY, OCCUPIED, DELETED };

class QuadraticProbingTable {
private:
    struct Slot {
        int id;
        string owner;
        State state;
    };
    Slot* table;
    int tableSize;
    int count;
    int tombstones;
    mutable int probes;
    int totalInsertProbes;
    int insertCount;

    int hash1(int id) const {
        return id % tableSize;
    }

    int probe(int id, int i) const {
        return (hash1(id) + i * i) % tableSize;
    }

    int findSlot(int id) const {
        probes = 0;
        for (int i = 0; i < tableSize; i++) {
            int idx = probe(id, i);
            probes++;
            // An EMPTY slot ends the search. DELETED slots are skipped, so keys
            // placed after a removed record are still found.
            if (table[idx].state == EMPTY) {
                return -1;
            }
            if (table[idx].state == OCCUPIED && table[idx].id == id) {
                return idx;
            }
        }
        return -1;
    }

public:
    QuadraticProbingTable(int size) {
        tableSize = (size < 1) ? 1 : size;
        table = new Slot[tableSize];
        clear();
    }

    ~QuadraticProbingTable() {
        delete[] table;
    }

    bool insert(int id, const string& owner) {
        if (findSlot(id) != -1) {
            return false;
        }
        int attempts = 0;
        for (int i = 0; i < tableSize; i++) {
            int idx = probe(id, i);
            attempts++;
            // Use the first slot that is EMPTY or DELETED (a DELETED slot is reused).
            if (table[idx].state != OCCUPIED) {
                if (table[idx].state == DELETED) {
                    tombstones--;
                }
                table[idx].id = id;
                table[idx].owner = owner;
                table[idx].state = OCCUPIED;
                probes = attempts;
                totalInsertProbes += attempts;
                count++;
                insertCount++;
                return true;
            }
        }
        // A quadratic sequence visits only some slots, so the insert can fail
        // even though the table still has free slots.
        probes = tableSize;
        return false;
    }

    bool search(int id, string& owner) const {
        int idx = findSlot(id);
        if (idx != -1) {
            owner = table[idx].owner;
            return true;
        }
        return false;
    }

    bool update(int id, const string& newOwner) {
        int idx = findSlot(id);
        if (idx != -1) {
            table[idx].owner = newOwner;
            return true;
        }
        return false;
    }

    bool remove(int id) {
        int idx = findSlot(id);
        if (idx != -1) {
            table[idx].state = DELETED;
            count--;
            tombstones++;
            return true;
        }
        return false;
    }

    int size() const { return count; }
    double loadFactor() const { return (double)count / tableSize; }
    int deletedSlots() const { return tombstones; }
    int lastProbes() const { return probes; }
    double averageInsertProbes() const {
        return (insertCount == 0) ? 0.0 : (double)totalInsertProbes / insertCount;
    }

    void printTable() const {
        for (int i = 0; i < tableSize; i++) {
            cout << "[" << i << "] : ";
            if (table[i].state == EMPTY) cout << "(empty)\n";
            else if (table[i].state == DELETED) cout << "(deleted)\n";
            else cout << table[i].id << " " << table[i].owner << "\n";
        }
    }

    void printStats() const {
        cout << fixed << setprecision(2);
        cout << "Records: " << count << ", table size: " << tableSize
             << ", load factor: " << loadFactor() << "\n";
        cout << "Deleted slots: " << tombstones
             << ", average insert probes: " << averageInsertProbes() << "\n";
    }

    void clear() {
        for (int i = 0; i < tableSize; i++) {
            table[i].state = EMPTY;
        }
        count = 0;
        tombstones = 0;
        probes = 0;
        totalInsertProbes = 0;
        insertCount = 0;
    }
};

int main() {
    QuadraticProbingTable ht(11);
    int ids[] = {4226, 7279, 5896, 1354, 6918, 7798, 3720, 3388};
    string owners[] = {"Ali Raza", "Sara Khan", "Hamza Malik", "Noor Fatima",
                       "Bilal Ahmed", "Hira Tariq", "Usman Sheikh", "Zainab Iqbal"};

    cout << "===== Step 1: Insert =====\n";
    for (int i = 0; i < 8; i++) {
        ht.insert(ids[i], owners[i]);
        cout << "Insert " << ids[i] << ": home " << (ids[i] % 11)
             << ", probes " << ht.lastProbes() << "\n";
    }
    cout << "Insert 4226 again: " << (ht.insert(4226, "Ali Raza") ? "done" : "rejected (duplicate)") << "\n";
    ht.printTable();
    ht.printStats();

    cout << "===== Step 2: Search and update =====\n";
    string owner;
    if (ht.search(3388, owner))
        cout << "Search 3388: found, owner " << owner << " (probes: " << ht.lastProbes() << ")\n";
    if (!ht.search(1111, owner))
        cout << "Search 1111: not found (probes: " << ht.lastProbes() << ")\n";
    if (ht.update(6918, "Bilal Hussain"))
        cout << "Update 6918 to Bilal Hussain: done\n";
    if (ht.search(6918, owner))
        cout << "Search 6918: found, owner " << owner << " (probes: " << ht.lastProbes() << ")\n";

    // 7798 lies on the probe path of 3720, so 3720 must still be found after the remove.
    cout << "===== Step 3: Remove =====\n";
    cout << "Remove 7798: " << (ht.remove(7798) ? "removed" : "not found") << "\n";
    cout << "Remove 1234: " << (ht.remove(1234) ? "removed" : "not found") << "\n";
    if (ht.search(3720, owner))
        cout << "Search 3720: found, owner " << owner << " (probes: " << ht.lastProbes() << ")\n";
    ht.printTable();
    ht.printStats();

    cout << "===== Step 4: Insert after remove =====\n";
    if (ht.insert(1025, "Maryam Anwar"))
        cout << "Insert 1025 (Maryam Anwar): done, probes " << ht.lastProbes() << "\n";
    ht.printTable();
    ht.printStats();

    // 1011 has home slot 10. Its sequence (10 + i*i) % 11 visits only slots
    // 10, 0, 3, 8, 4 and 2, which are all occupied. Slots 5, 7 and 9 are free
    // but never reached, so the insert fails after 11 probes.
    cout << "===== Step 5: Probe sequence failure =====\n";
    if (!ht.insert(1011, "Imran Aslam"))
        cout << "Insert 1011 (Imran Aslam): failed, no free slot found after " << ht.lastProbes() << " probes\n";
    ht.printStats();

    return 0;
}
