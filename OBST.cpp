#include<iostream>
using namespace std;

class Node {
public:
    int id, freq;
    string name;
    Node *left, *right;

    Node(int i, string n, int f) {
        id = i;
        name = n;
        freq = f;
        left = right = NULL;
    }
};

Node* insert(Node* root, int id, string name, int freq) {

    if(root == NULL)
        return new Node(id, name, freq);

    // Higher frequency goes left
    if(freq > root->freq)
        root->left = insert(root->left, id, name, freq);

    else
        root->right = insert(root->right, id, name, freq);

    return root;
}

Node* minValue(Node* root) {

    while(root->left != NULL)
        root = root->left;

    return root;
}

Node* deleteNode(Node* root, int freq) {

    if(root == NULL)
        return root;

    if(freq > root->freq)
        root->left = deleteNode(root->left, freq);

    else if(freq < root->freq)
        root->right = deleteNode(root->right, freq);

    else {

        if(root->left == NULL)
            return root->right;

        else if(root->right == NULL)
            return root->left;

        Node* temp = minValue(root->right);

        root->id = temp->id;
        root->name = temp->name;
        root->freq = temp->freq;

        root->right = deleteNode(root->right,
                                 temp->freq);
    }

    return root;
}

void display(Node* root) {

    if(root != NULL) {

        display(root->left);

        cout << "ID: " << root->id
             << " Name: " << root->name
             << " Frequency: " << root->freq
             << endl;

        display(root->right);
    }
}

int main() {

    Node* root = NULL;

    int n, id, freq, choice;
    string name;

    cout << "Enter number of products: ";
    cin >> n;

    for(int i = 0; i < n; i++) {

        cout << "\nEnter Product ID: ";
        cin >> id;

        cout << "Enter Product Name: ";
        cin >> name;

        cout << "Enter Frequency: ";
        cin >> freq;

        root = insert(root, id, name, freq);
    }

    cout << "\nProducts in Inventory:\n";
    display(root);

    cout << "\nEnter frequency to delete product: ";
    cin >> freq;

    root = deleteNode(root, freq);

    cout << "\nUpdated Inventory:\n";
    display(root);

    return 0;
}