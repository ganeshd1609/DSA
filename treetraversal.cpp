#include<iostream>
using namespace std;

class Node {
public:
    string name;
    Node *left, *right;

    Node(string n) {
        name = n;
        left = right = NULL;
    }
};

Node* createTree() {

    string name;
    cout << "Enter member name: ";
    cin >> name;

    Node* root = new Node(name);

    char choice;

    cout << "Does " << name << " have left child? (y/n): ";
    cin >> choice;

    if(choice == 'y' || choice == 'Y') {
        root->left = createTree();
    }

    cout << "Does " << name << " have right child? (y/n): ";
    cin >> choice;

    if(choice == 'y' || choice == 'Y') {
        root->right = createTree();
    }

    return root;
}

void preorder(Node* root) {

    if(root != NULL) {

        cout << root->name << " ";

        preorder(root->left);
        preorder(root->right);
    }
}

void inorder(Node* root) {

    if(root != NULL) {

        inorder(root->left);

        cout << root->name << " ";

        inorder(root->right);
    }
}

void postorder(Node* root) {

    if(root != NULL) {

        postorder(root->left);
        postorder(root->right);

        cout << root->name << " ";
    }
}

int main() {

    cout << "Create Family Tree\n";

    Node* root = createTree();

    cout << "\nPreorder Traversal:\n";
    preorder(root);

    cout << "\n\nInorder Traversal:\n";
    inorder(root);

    cout << "\n\nPostorder Traversal:\n";
    postorder(root);

    return 0;
}