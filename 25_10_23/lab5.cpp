#include <iostream>
#include <string>
using namespace std;

struct Node {
    string data;
    Node* next;
};

class Stack {
private:
    Node* head;
    int size;
    int capacity;

public:
    // Constructor
    Stack(int maxCapacity) : head(nullptr), size(0), capacity(maxCapacity) {}

    // Destructor to free memory
    ~Stack() {
        while (head) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }

    // Push operation
    void push(const string& value) {
        if (isFull()) {
            cout << "Stack overflow! Cannot push.\n";
            return;
        }
        Node* newNode = new Node{ value, head };
        head = newNode;
        size++;
        cout << "Pushed: " << value << endl;
    }

    // Pop operation
    void pop() {
        if (isEmpty()) {
            cout << "Stack underflow! Cannot pop.\n";
            return;
        }
        Node* temp = head;
        cout << "Popped: " << temp->data << endl;
        head = head->next;
        delete temp;
        size--;
    }

    // Peek top element
    void peek() const {
        if (isEmpty()) {
            cout << "Stack is empty!\n";
            return;
        }
        cout << "Top element: " << head->data << endl;
    }

    // Display all elements
    void display() const {
        if (isEmpty()) {
            cout << "Stack is empty!\n";
            return;
        }
        cout << "Stack elements (top to bottom):\n";
        Node* current = head;
        while (current) {
            cout << current->data << endl;
            current = current->next;
        }
    }

    bool isFull() const { return size >= capacity; }
    bool isEmpty() const { return size == 0; }
    int getCurrentSize() const { return size; }
    int getMaxSize() const { return capacity; }
};

int main() {
    int stackSize;
    cout << "Enter Stack size: ";
    cin >> stackSize;
    cin.ignore(); // clear newline for getline
    Stack myStack(stackSize);

    int option = 0;
    while (option != 7) {
        cout << "\n1. Push\n2. Pop\n3. Peek\n4. Check if full\n5. Check if empty\n"
            << "6. Display Stack\n7. EXIT\nEnter option: ";
        cin >> option;
        cin.ignore(); // clear newline

        switch (option) {
        case 1: {
            string value;
            cout << "Enter value to push: ";
            getline(cin, value);
            myStack.push(value);
            break;
        }
        case 2:
            myStack.pop();
            break;
        case 3:
            myStack.peek();
            break;
        case 4:
            cout << (myStack.isFull() ? "Stack is FULL" : "Stack is NOT full")
                << "\nCurrent size: " << myStack.getCurrentSize()
                << ", Max capacity: " << myStack.getMaxSize() << endl;
            break;
        case 5:
            cout << (myStack.isEmpty() ? "Stack is EMPTY" : "Stack is NOT empty")
                << "\nCurrent size: " << myStack.getCurrentSize()
                << ", Max capacity: " << myStack.getMaxSize() << endl;
            break;
        case 6:
            myStack.display();
            break;
        case 7:
            cout << "Exiting...\n";
            break;
        default:
            cout << "Invalid option!\n";
        }
    }

    return 0;
}
