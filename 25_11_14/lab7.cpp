#include <iostream>
using namespace std;

class BST {
private:
    struct Node {
        int data;
        Node* left;
        Node* right;
        Node(int value) : data(value), left(nullptr), right(nullptr) {}
    };

    Node* root;

    // Helper for insertion
    Node* insert(Node* node, int value) {
        if (!node) return new Node(value);
        if (value < node->data)
            node->left = insert(node->left, value);
        else if (value > node->data)
            node->right = insert(node->right, value);
        // duplicate values are ignored
        return node;
    }

    // Helper for deletion
    Node* deleteNode(Node* node, int value) {
        if (!node) return nullptr;
        if (value < node->data)
            node->left = deleteNode(node->left, value);
        else if (value > node->data)
            node->right = deleteNode(node->right, value);
        else {
            // Node found
            if (!node->left && !node->right) { // no children
                delete node;
                return nullptr;
            }
            else if (!node->left) { // only right child
                Node* temp = node->right;
                delete node;
                return temp;
            }
            else if (!node->right) { // only left child
                Node* temp = node->left;
                delete node;
                return temp;
            }
            else { // two children
                Node* succParent = node;
                Node* succ = node->right;
                while (succ->left) {
                    succParent = succ;
                    succ = succ->left;
                }
                node->data = succ->data;
                node->right = deleteNode(node->right, succ->data);
            }
        }
        return node;
    }

    // Helper for traversals
    void inorder(Node* node) {
        if (!node) return;
        inorder(node->left);
        cout << node->data << " ";
        inorder(node->right);
    }

    void preorder(Node* node) {
        if (!node) return;
        cout << node->data << " ";
        preorder(node->left);
        preorder(node->right);
    }

    void postorder(Node* node) {
        if (!node) return;
        postorder(node->left);
        postorder(node->right);
        cout << node->data << " ";
    }

    // Free memory
    void freeTree(Node* node) {
        if (!node) return;
        freeTree(node->left);
        freeTree(node->right);
        delete node;
    }

public:
    BST() : root(nullptr) {}
    ~BST() { freeTree(root); }

    void insert(int value) { root = insert(root, value); }

    void deleteValue(int value) { root = deleteNode(root, value); }

    // Safe update: delete old value and insert new one
    void update(int oldValue, int newValue) {
        root = deleteNode(root, oldValue);
        root = insert(root, newValue);
    }

    void displayInorder() {
        inorder(root);
        cout << endl;
    }

    void displayPreorder() {
        preorder(root);
        cout << endl;
    }

    void displayPostorder() {
        postorder(root);
        cout << endl;
    }

    bool isEmpty() { return root == nullptr; }
};

int main() {
    BST tree;
    int choice, value, oldValue, newValue;

    while (true) {
        cout << "\n===== BST MENU =====\n";
        cout << "1. Insert\n2. Delete\n3. Update\n4. Inorder Traversal\n";
        cout << "5. Preorder Traversal\n6. Postorder Traversal\n7. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter values to insert (-1 to stop): ";
            while (true) {
                cin >> value;
                if (value == -1) break;
                tree.insert(value);
            }
            break;
        case 2:
            cout << "Enter value to delete: ";
            cin >> value;
            tree.deleteValue(value);
            break;
        case 3:
            cout << "Enter value to update: ";
            cin >> oldValue;
            cout << "Enter new value: ";
            cin >> newValue;
            tree.update(oldValue, newValue);
            break;
        case 4:
            if (tree.isEmpty()) cout << "Tree is empty.\n";
            else { cout << "Inorder: "; tree.displayInorder(); }
            break;
        case 5:
            if (tree.isEmpty()) cout << "Tree is empty.\n";
            else { cout << "Preorder: "; tree.displayPreorder(); }
            break;
        case 6:
            if (tree.isEmpty()) cout << "Tree is empty.\n";
            else { cout << "Postorder: "; tree.displayPostorder(); }
            break;
        case 7:
            cout << "Exiting...\n";
            return 0;
        default:
            cout << "Invalid choice!\n";
        }
    }
}
