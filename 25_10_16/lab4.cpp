#include <iostream>
using namespace std;

struct Node {
    string data;
    Node* next;
};

class CircularSinglyLinkedList {
private:
    Node* tail; // points to last node
public:
    CircularSinglyLinkedList() { tail = nullptr; }

    // Append node to the list
    void append(const string& value) {
        Node* newNode = new Node{ value, nullptr };
        if (!tail) {
            // First node points to itself
            newNode->next = newNode;
            tail = newNode;
        }
        else {
            newNode->next = tail->next; // points to head
            tail->next = newNode;
            tail = newNode; // update tail
        }
    }

    // Traverse n steps
    void traverse(int n) {
        if (!tail) {
            cout << "List is empty!" << endl;
            return;
        }
        Node* current = tail->next; // start at head
        for (int i = 0; i < n; i++) {
            cout << current->data << " ";
            current = current->next;
        }
        cout << endl;
    }

    // Traverse one complete cycle
    void traverseCycle() {
        if (!tail) {
            cout << "List is empty!" << endl;
            return;
        }
        Node* start = tail->next; // head
        Node* current = start;
        do {
            cout << current->data << " ";
            current = current->next;
        } while (current != start);
        cout << endl;
    }

    // Delete node by value
    void deleteNode(const string& value) {
        if (!tail) return;

        Node* current = tail->next;
        Node* prev = tail;
        bool found = false;

        do {
            if (current->data == value) {
                found = true;
                break;
            }
            prev = current;
            current = current->next;
        } while (current != tail->next);

        if (!found) {
            cout << "Value not found!" << endl;
            return;
        }

        if (current == prev) {
            // Only one node
            delete current;
            tail = nullptr;
        }
        else {
            prev->next = current->next;
            if (current == tail) tail = prev; // update tail if deleting last
            delete current;
        }
    }

    ~CircularSinglyLinkedList() {
        if (!tail) return;
        Node* current = tail->next;
        Node* nextNode;
        do {
            nextNode = current->next;
            delete current;
            current = nextNode;
        } while (current != tail->next);
    }
};

int main() {
    CircularSinglyLinkedList csll;
    csll.append("test1");
    csll.append("test2");
    csll.append("test3");

    int n;
    cout << "How many steps to traverse? ";
    cin >> n;
    csll.traverse(n);

    cout << "One full cycle: ";
    csll.traverseCycle();

    cout << "Deleting node 'test2'..." << endl;
    csll.deleteNode("test2");

    cout << "Traverse one cycle after deletion: ";
    csll.traverseCycle();

    return 0;
}
