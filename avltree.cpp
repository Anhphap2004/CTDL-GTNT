#include <iostream>
#include <queue>
using namespace std;

struct Node {
    int key;
    Node *left;
    Node *right;
    int height;
};

int height(Node* n) {
    if (n == NULL) return 0;
    return n->height;
}

int getBalance(Node* n) {
    if (n == NULL) return 0;
    return height(n->left) - height(n->right);
}

Node* newNode(int key) {
    Node* node = new Node();
    node->key = key;
    node->left = NULL;
    node->right = NULL;
    node->height = 1;
    return node;
}



Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = max(height(y->left), height(y->right)) + 1;
    x->height = max(height(x->left), height(x->right)) + 1;

    return x;
}

Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = max(height(x->left), height(x->right)) + 1;
    y->height = max(height(y->left), height(y->right)) + 1;

    return y;
}



Node* insert(Node* node, int key) {

    if (node == NULL)
        return newNode(key);

    if (key < node->key)
        node->left = insert(node->left, key);
    else if (key > node->key)
        node->right = insert(node->right, key);
    else
        return node;

    node->height = 1 + max(height(node->left),
                           height(node->right));

    int balance = getBalance(node);

    // LL
    if (balance > 1 && key < node->left->key)
        return rightRotate(node);

    // RR
    if (balance < -1 && key > node->right->key)
        return leftRotate(node);

    // LR
    if (balance > 1 && key > node->left->key) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    // RL
    if (balance < -1 && key < node->right->key) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}



bool search(Node* root, int key) {
    if (root == NULL) return false;
    if (root->key == key) return true;

    if (key < root->key)
        return search(root->left, key);
    else
        return search(root->right, key);
}


void printTree(Node* root, int space = 0, int height = 10) {
    if (root == NULL)
        return;

    space += height;

    printTree(root->right, space);

    cout << endl;
    for (int i = height; i < space; i++)
        cout << " ";
    cout << root->key << "\n";

    printTree(root->left, space);
}



int main() {

    Node* root = NULL;

    int arr[] = {10, 20, 30, 40, 50, 25};

    for (int i = 0; i < 6; i++) {
        root = insert(root, arr[i]);
        cout << "Sau khi chen " << arr[i] << ":\n";
        printTree(root);
        cout << "------------------\n";
    }

    cout << "Tim kiem 25: ";
    if (search(root, 25))
        cout << "Tim thay\n";
    else
        cout << "Khong tim thay\n";

    cout << "Tim kiem 100: ";
    if (search(root, 100))
        cout << "Tim thay\n";
    else
        cout << "Khong tim thay\n";

    return 0;
}