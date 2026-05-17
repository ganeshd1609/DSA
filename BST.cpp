#include<iostream>
using namespace std;

class Node {
public:
    int data;
    Node *left, *right;

    Node(int value) {
        data = value;
        left = right = NULL;
    }
};

Node* insert(Node* root, int value) {

    if(root == NULL) {
        return new Node(value);
    }

    if(value < root->data) {
        root->left = insert(root->left, value);
    }
    else {
        root->right = insert(root->right, value);
    }

    return root;
}

Node* findMin(Node* root) {

    while(root->left != NULL) {
        root = root->left;
    }

    return root;
}

Node* deleteNode(Node* root, int value) {

    if(root == NULL) {
        return root;
    }

    if(value < root->data) {
        root->left = deleteNode(root->left, value);
    }

    else if(value > root->data) {
        root->right = deleteNode(root->right, value);
    }

    else {

        if(root->left == NULL) {
            Node* temp = root->right;
            delete root;
            return temp;
        }

        else if(root->right == NULL) {
            Node* temp = root->left;
            delete root;
            return temp;
        }

        Node* temp = findMin(root->right);

        root->data = temp->data;

        root->right = deleteNode(root->right, temp->data);
    }

    return root;
}

bool search(Node* root, int value) {

    if(root == NULL) {
        return false;
    }

    if(root->data == value) {
        return true;
    }

    if(value < root->data) {
        return search(root->left, value);
    }

    return search(root->right, value);
}

int countNodes(Node* root) {

    if(root == NULL) {
        return 0;
    }

    return 1 + countNodes(root->left) + countNodes(root->right);
}

void inorder(Node* root) {

    if(root != NULL) {

        inorder(root->left);

        cout << root->data << " ";

        inorder(root->right);
    }
}

int main() {

    Node* root = NULL;
    int choice, value;

    do {

        cout << "\n--- BST Operations ---";
        cout << "\n1. Insert";
        cout << "\n2. Delete";
        cout << "\n3. Search";
        cout << "\n4. Count Nodes";
        cout << "\n5. Display Inorder";
        cout << "\n6. Exit";

        cout << "\nEnter choice: ";
        cin >> choice;

        switch(choice) {

            case 1:
                cout << "Enter value: ";
                cin >> value;

                root = insert(root, value);
                break;

            case 2:
                cout << "Enter value to delete: ";
                cin >> value;

                root = deleteNode(root, value);
                break;

            case 3:
                cout << "Enter value to search: ";
                cin >> value;

                if(search(root, value)) {
                    cout << "Element found";
                }
                else {
                    cout << "Element not found";
                }

                break;

            case 4:
                cout << "Total nodes = " << countNodes(root);
                break;

            case 5:
                cout << "Inorder Traversal: ";
                inorder(root);
                break;

            case 6:
                cout << "Program Ended";
                break;

            default:
                cout << "Invalid Choice";
        }

    } while(choice != 6);

    return 0;
}