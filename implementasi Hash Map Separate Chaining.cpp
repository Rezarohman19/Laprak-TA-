#include <iostream>
#include <list>
#include <vector>
using namespace std;

const int SIZE = 10;

class HashMapSeparateChaining {
private:
    vector<list<pair<int, int>>> table;

    int hashFunction(int key) {
        return key % SIZE;
    }

public:
    HashMapSeparateChaining() {
        table.resize(SIZE);
    }

    void insert(int key, int value) {
        int index = hashFunction(key);
        for (auto &pair : table[index]) {
            if (pair.first == key) {
                pair.second = value; // update jika key sudah ada
                return;
            }
        }
        table[index].push_back({key, value});
    }

    bool removeKey(int key) {
        int index = hashFunction(key);
        for (auto it = table[index].begin(); it != table[index].end(); ++it) {
            if (it->first == key) {
                table[index].erase(it);
                return true;
            }
        }
        return false;
    }

    int search(int key) {
        int index = hashFunction(key);
        for (auto &pair : table[index]) {
            if (pair.first == key)
                return pair.second;
        }
        return -1; // tidak ditemukan
    }

    void display() {
        cout << "\nIsi Hash Table (Separate Chaining):\n";
        for (int i = 0; i < SIZE; ++i) {
            cout << i << ": ";
            for (auto &pair : table[i]) {
                cout << "(" << pair.first << "," << pair.second << ") -> ";
            }
            cout << "NULL\n";
        }
    }
};

int main() {
    HashMapSeparateChaining map;
    map.insert(1, 30);
    map.insert(11, 40);
    map.insert(21, 50);
    map.insert(2, 90);

    map.display();

    int key = 11;
    int result = map.search(key);
    if (result != -1)
        cout << "\nKey " << key << " ditemukan dengan value = " << result << endl;
    else
        cout << "\nKey " << key << " tidak ditemukan\n";

    map.removeKey(11);
    cout << "\nSetelah menghapus key 11:\n";
    map.display();

    return 0;
}
