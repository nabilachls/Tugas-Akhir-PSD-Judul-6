#include <iostream>
using namespace std;

const int SIZE = 10;

struct Node {
    int NIM;
    float IPK;
    Node* next;
};

void initTable(Node* table[]) {
    for (int i = 0; i < SIZE; i++) {
        table[i] = nullptr;
    }
}

int hashFunction(int NIM) {
    return (NIM % SIZE + SIZE) % SIZE;
}

void insert(Node* table[], int NIM, float IPK) {
    int index = hashFunction(NIM);
    Node* cur = table[index];
    while (cur != nullptr) {
        if (cur->NIM == NIM) {
            cur->IPK = IPK; 
            return;
        }
        cur = cur->next;
    }
    Node* baru = new Node;
    baru->NIM = NIM;
    baru->IPK = IPK;
    baru->next = table[index];
    table[index] = baru;
}

Node* search(Node* table[], int NIM) {
    int index = hashFunction(NIM);
    Node* cur = table[index];
    while (cur != nullptr) {
        if (cur->NIM == NIM) {
            return cur;
        }
        cur = cur->next;
    }
    return nullptr;
}

void removeKey(Node* table[], int NIM) {
    int index = hashFunction(NIM);
    Node* cur = table[index];
    Node* prev = nullptr;
    while (cur != nullptr) {
        if (cur->NIM == NIM) {
            if (prev == nullptr) {
                table[index] = cur->next;
            } else {
                prev->next = cur->next;
            }
            delete cur;
            return;
        }
        prev = cur;
        cur = cur->next;
    }
}

void display(Node* table[]) {
    cout << "\nIsi Hash Table:\n";
    for (int i = 0; i < SIZE; i++) {
        cout << i << ": ";
        Node* tmp = table[i];
        while (tmp != nullptr) {
            cout << "(" << tmp->NIM << ", " << tmp->IPK << ") -> ";
            tmp = tmp->next;
        }
        cout << "NULL\n";
    }
}

int main() {
    Node* table[SIZE];
    initTable(table);

    insert(table, 23001, 3.50);
    insert(table, 23011, 3.75);
    insert(table, 23021, 2.90);
    insert(table, 23002, 3.20);

    display(table);

    Node* hasil = search(table, 23011);
    if (hasil != nullptr) {
        cout << "\nKey 23011 ditemukan dengan value = " << hasil->IPK << endl;
    } else {
        cout << "\nKey 23011 tidak ditemukan\n";
    }

    removeKey(table, 23011);
    cout << "\nSetelah menghapus key 23011:\n";
    display(table);

    return 0;
}
