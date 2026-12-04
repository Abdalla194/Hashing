
#include <iostream>
#include <string>
#include <stdexcept>
using namespace std;

class Node {
public:
    string key;
    string value;
    Node* next;

    Node(string k, string v) : key(k), value(v), next(nullptr) {}
};

class HashTable {
    int size;
    Node** table;

public:
    HashTable(int size) {
        this->size = size;
        table = new Node*[size];

        for (int i = 0; i < size; i++) {
            table[i] = nullptr;
        }
    }

    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;

    int hashFunction(const string& key) const {
        unsigned long hashValue = 0;

        for (char c : key) {
            hashValue = hashValue * 31 + static_cast<unsigned char>(c);
        }

        return hashValue % size;
    }

    void insert(const string& key, const string& value) {
        int index = hashFunction(key);
        Node* current = table[index];

        while (current != nullptr) {
            if (current->key == key) {
                current->value = value;
                return;
            }

            current = current->next;
        }

        Node* newNode = new Node(key, value);
        newNode->next = table[index];
        table[index] = newNode;
    }

    string& operator[](const string& key) {
        int index = hashFunction(key);
        Node* current = table[index];

        while (current != nullptr) {
            if (current->key == key) {
                return current->value;
            }

            current = current->next;
        }

        Node* newNode = new Node(key, "");
        newNode->next = table[index];
        table[index] = newNode;

        return newNode->value;
    }

    string operator[](const string& key) const {
        int index = hashFunction(key);
        Node* current = table[index];

        while (current != nullptr) {
            if (current->key == key) {
                return current->value;
            }

            current = current->next;
        }

        throw out_of_range("Key not found: " + key);
    }

    string search(const string& key) const {
        int index = hashFunction(key);
        Node* current = table[index];

        while (current != nullptr) {
            if (current->key == key) {
                return current->value;
            }

            current = current->next;
        }

        throw out_of_range("Key not found: " + key);
    }

    bool remove(const string& key) {
        int index = hashFunction(key);
        Node* current = table[index];
        Node* previous = nullptr;

        while (current != nullptr) {
            if (current->key == key) {
                if (previous == nullptr) {
                    table[index] = current->next;
                } else {
                    previous->next = current->next;
                }

                delete current;
                return true;
            }

            previous = current;
            current = current->next;
        }

        return false;
    }

    void display() const {
        for (int i = 0; i < size; i++) {
            cout << "Index " << i << ": ";

            Node* current = table[i];

            while (current != nullptr) {
                cout << current->key << ":" << current->value << " -> ";
                current = current->next;
            }

            cout << "NULL" << endl;
        }
    }

    ~HashTable() {
        for (int i = 0; i < size; i++) {
            Node* current = table[i];

            while (current != nullptr) {
                Node* temp = current;
                current = current->next;
                delete temp;
            }
        }

        delete[] table;
    }
};

int main() {
    HashTable dict(10);

    dict["name"] = "Jerry";
    dict["age"] = "22";
    dict["city"] = "Cairo";
    dict["language"] = "C++";

    cout << "Name: " << dict["name"] << endl;
    cout << "Age: " << dict["age"] << endl;

    dict["name"] = "Ali";
    dict["age"] = "25";

    cout << "\nAfter updating:" << endl;
    cout << "Name: " << dict["name"] << endl;
    cout << "Age: " << dict["age"] << endl;

    dict.insert("country", "Egypt");

    cout << "\nSearching:" << endl;
    cout << dict.search("city") << endl;

    dict.remove("language");

    cout << "\nFinal Dictionary:" << endl;
    dict.display();

    return 0;
}
