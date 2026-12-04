
#include <iostream>
using namespace std;

template <class T>
class BST {
private:
    struct Node {
        T data;
        Node* left;
        Node* right;

        Node(T value) {
            data = value;
            left = right = nullptr;
        }
    };

    Node* root;

    Node* insert(Node* node, T value) {
        if (node == nullptr)
            return new Node(value);

        if (value < node->data)
            node->left = insert(node->left, value);
        else if (value > node->data)
            node->right = insert(node->right, value);

        return node;
    }

    bool search(Node* node, T value) {
        if (node == nullptr)
            return false;

        if (node->data == value)
            return true;

        if (value < node->data)
            return search(node->left, value);

        return search(node->right, value);
    }

    Node* findMin(Node* node) {
        while (node && node->left)
            node = node->left;

        return node;
    }

    Node* deleteNode(Node* node, T value) {
        if (node == nullptr)
            return nullptr;

        if (value < node->data) {
            node->left = deleteNode(node->left, value);
        }
        else if (value > node->data) {
            node->right = deleteNode(node->right, value);
        }
        else {
            if (node->left == nullptr) {
                Node* temp = node->right;
                delete node;
                return temp;
            }
            else if (node->right == nullptr) {
                Node* temp = node->left;
                delete node;
                return temp;
            }

            Node* temp = findMin(node->right);
            node->data = temp->data;
            node->right = deleteNode(node->right, temp->data);
        }

        return node;
    }

    void inorder(Node* node) {
        if (node == nullptr)
            return;

        inorder(node->left);
        cout << node->data << " ";
        inorder(node->right);
    }

    void preorder(Node* node) {
        if (node == nullptr)
            return;

        cout << node->data << " ";
        preorder(node->left);
        preorder(node->right);
    }

    void postorder(Node* node) {
        if (node == nullptr)
            return;

        postorder(node->left);
        postorder(node->right);
        cout << node->data << " ";
    }

    void destroy(Node* node) {
        if (node == nullptr)
            return;

        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    BST() {
        root = nullptr;
    }

    ~BST() {
        destroy(root);
    }

    void insert(T value) {
        root = insert(root, value);
    }

    bool search(T value) {
        return search(root, value);
    }

    void remove(T value) {
        root = deleteNode(root, value);
    }

    void inorderTraversal() {
        cout << "In-Order: ";
        inorder(root);
        cout << endl;
    }

    void preorderTraversal() {
        cout << "Pre-Order: ";
        preorder(root);
        cout << endl;
    }

    void postorderTraversal() {
        cout << "Post-Order: ";
        postorder(root);
        cout << endl;
    }
};

int main() {
    BST<int> tree;
    int choice, value;

    do {
        cout << "\n===== BINARY SEARCH TREE =====\n";
        cout << "1. Insert Node\n";
        cout << "2. Search Node\n";
        cout << "3. Delete Node\n";
        cout << "4. In-Order Traversal\n";
        cout << "5. Pre-Order Traversal\n";
        cout << "6. Post-Order Traversal\n";
        cout << "7. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter value: ";
            cin >> value;
            tree.insert(value);
            cout << "Node inserted successfully.\n";
            break;

        case 2:
            cout << "Enter value to search: ";
            cin >> value;

            if (tree.search(value))
                cout << "Value found.\n";
            else
                cout << "Value not found.\n";
            break;

        case 3:
            cout << "Enter value to delete: ";
            cin >> value;
            tree.remove(value);
            cout << "Delete operation completed.\n";
            break;

        case 4:
            tree.inorderTraversal();
            break;

        case 5:
            tree.preorderTraversal();
            break;

        case 6:
            tree.postorderTraversal();
            break;

        case 7:
            cout << "Program ended.\n";
            break;

        default:
            cout << "Invalid choice.\n";
        }

    } while (choice != 7);

    return 0;
}
