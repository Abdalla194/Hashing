
#include <iostream>
using namespace std;

class Node {
public:
    int key;
    Node* next;

    Node(int key) {
        this->key = key;
        next = NULL;
    }
};

class HashTable {
    int size;
    Node** table;

public:
    HashTable(int size) {
        this->size = size;
        table = new Node*[size];

        for (int i = 0; i < size; i++) {
            table[i] = NULL;
        }
    }

    int hashFunction(int key) {
        return key % size;
    }

    void insert(int key) {
        int index = hashFunction(key);

        Node* newNode = new Node(key);
        newNode->next = table[index];
        table[index] = newNode;
    }

    bool search(int key) {
        int index = hashFunction(key);
        Node* current = table[index];

        while (current != NULL) {
            if (current->key == key) {
                return true;
            }

            current = current->next;
        }

        return false;
    }

    void display() {
        for (int i = 0; i < size; i++) {
            Node* current = table[i];

            cout << "Index " << i << ": ";

            while (current != NULL) {
                cout << current->key << " --> ";
                current = current->next;
            }

            cout << "NULL" << endl;
        }
    }

    ~HashTable() {
        for (int i = 0; i < size; i++) {
            Node* current = table[i];

            while (current != NULL) {
                Node* temp = current;
                current = current->next;
                delete temp;
            }
        }

        delete[] table;
    }
};

int main() {
    HashTable ht(7);

    ht.insert(10);
    ht.insert(20);
    ht.insert(15);
    ht.insert(22);
    ht.insert(29);
    ht.insert(36);
    ht.insert(43);

    cout << "Searching for keys:" << endl;

    int keys[] = {15, 29, 43, 50, 100};

    for (int key : keys) {
        cout << key << ": ";

        if (ht.search(key)) {
            cout << "Found" << endl;
        } else {
            cout << "Not Found" << endl;
        }
    }

    cout << "\nHash Table:" << endl;
    ht.display();

    return 0;
}
