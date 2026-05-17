#include<iostream>
using namespace std;

class Node {
public:
    string name;
    int score, height;
    Node *left, *right;

    Node(string n, int s) {
        name = n;
        score = s;
        height = 1;
        left = right = NULL;
    }
};

int height(Node* r) {
    if(r == NULL)
        return 0;

    return r->height;
}

int balance(Node* r) {

    if(r == NULL)
        return 0;

    return height(r->left) - height(r->right);
}

int max(int a, int b) {
    return (a > b) ? a : b;
}

Node* rightRotate(Node* y) {

    Node* x = y->left;

    y->left = x->right;
    x->right = y;

    y->height = max(height(y->left), height(y->right)) + 1;
    x->height = max(height(x->left), height(x->right)) + 1;

    return x;
}

Node* leftRotate(Node* x) {

    Node* y = x->right;

    x->right = y->left;
    y->left = x;

    x->height = max(height(x->left), height(x->right)) + 1;
    y->height = max(height(y->left), height(y->right)) + 1;

    return y;
}

Node* insert(Node* root, string name, int score) {

    if(root == NULL)
        return new Node(name, score);

    if(score < root->score)
        root->left = insert(root->left, name, score);

    else
        root->right = insert(root->right, name, score);

    root->height = max(height(root->left),
                       height(root->right)) + 1;

    int bf = balance(root);

    // LL
    if(bf > 1 && score < root->left->score)
        return rightRotate(root);

    // RR
    if(bf < -1 && score > root->right->score)
        return leftRotate(root);

    // LR
    if(bf > 1 && score > root->left->score) {

        root->left = leftRotate(root->left);

        return rightRotate(root);
    }

    // RL
    if(bf < -1 && score < root->right->score) {

        root->right = rightRotate(root->right);

        return leftRotate(root);
    }

    return root;
}

void display(Node* root) {

    if(root != NULL) {

        display(root->right);

        cout << root->name
             << " : "
             << root->score << endl;

        display(root->left);
    }
}

int main() {

    Node* root = NULL;

    int n, score;
    string name;

    cout << "Enter number of players: ";
    cin >> n;

    for(int i = 0; i < n; i++) {

        cout << "\nEnter player name: ";
        cin >> name;

        cout << "Enter score: ";
        cin >> score;

        root = insert(root, name, score);
    }

    cout << "\nLeaderboard:\n";

    display(root);

    return 0;
}