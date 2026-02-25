#include <iostream>
using namespace std;

enum Color { RED, BLACK };

struct Node {
    int data;
    Color color;
    Node *left, *right, *parent;

    Node(int data) {
        this->data = data;
        left = right = parent = NULL;
        color = RED;
    }
};

class RedBlackTree {
private:
    Node* root;

    void rotateLeft(Node*& root, Node*& pt) {
        Node* right_child = pt->right;
        pt->right = right_child->left;

        if (pt->right != NULL)
            pt->right->parent = pt;

        right_child->parent = pt->parent;

        if (pt->parent == NULL)
            root = right_child;
        else if (pt == pt->parent->left)
            pt->parent->left = right_child;
        else
            pt->parent->right = right_child;

        right_child->left = pt;
        pt->parent = right_child;
    }

    void rotateRight(Node*& root, Node*& pt) {
        Node* left_child = pt->left;
        pt->left = left_child->right;

        if (pt->left != NULL)
            pt->left->parent = pt;

        left_child->parent = pt->parent;

        if (pt->parent == NULL)
            root = left_child;
        else if (pt == pt->parent->left)
            pt->parent->left = left_child;
        else
            pt->parent->right = left_child;

        left_child->right = pt;
        pt->parent = left_child;
    }

    void fixInsert(Node*& root, Node*& pt) {
        Node* parent_pt = NULL;
        Node* grand_parent_pt = NULL;

        while ((pt != root) && (pt->color != BLACK) &&
               (pt->parent->color == RED)) {

            parent_pt = pt->parent;
            grand_parent_pt = pt->parent->parent;

            // Parent là con trái
            if (parent_pt == grand_parent_pt->left) {
                Node* uncle_pt = grand_parent_pt->right;

                if (uncle_pt != NULL && uncle_pt->color == RED) {
                    grand_parent_pt->color = RED;
                    parent_pt->color = BLACK;
                    uncle_pt->color = BLACK;
                    pt = grand_parent_pt;
                }
                else {
                    if (pt == parent_pt->right) {
                        rotateLeft(root, parent_pt);
                        pt = parent_pt;
                        parent_pt = pt->parent;
                    }
                    rotateRight(root, grand_parent_pt);
                    swap(parent_pt->color, grand_parent_pt->color);
                    pt = parent_pt;
                }
            }
            else {
                Node* uncle_pt = grand_parent_pt->left;

                if (uncle_pt != NULL && uncle_pt->color == RED) {
                    grand_parent_pt->color = RED;
                    parent_pt->color = BLACK;
                    uncle_pt->color = BLACK;
                    pt = grand_parent_pt;
                }
                else {
                    if (pt == parent_pt->left) {
                        rotateRight(root, parent_pt);
                        pt = parent_pt;
                        parent_pt = pt->parent;
                    }
                    rotateLeft(root, grand_parent_pt);
                    swap(parent_pt->color, grand_parent_pt->color);
                    pt = parent_pt;
                }
            }
        }
        root->color = BLACK;
    }

    void inorderHelper(Node* root) {
        if (root == NULL) return;
        inorderHelper(root->left);
        cout << root->data << "(" 
             << (root->color == RED ? "R" : "B") << ") ";
        inorderHelper(root->right);
    }

    Node* searchHelper(Node* root, int key) {
        if (root == NULL || root->data == key)
            return root;

        if (key < root->data)
            return searchHelper(root->left, key);

        return searchHelper(root->right, key);
    }

public:
    RedBlackTree() { root = NULL; }

    void insert(int data) {
        Node* pt = new Node(data);
        Node* parent = NULL;
        Node* current = root;

        while (current != NULL) {
            parent = current;
            if (pt->data < current->data)
                current = current->left;
            else
                current = current->right;
        }

        pt->parent = parent;

        if (parent == NULL)
            root = pt;
        else if (pt->data < parent->data)
            parent->left = pt;
        else
            parent->right = pt;

        fixInsert(root, pt);
    }

    void inorder() {
        inorderHelper(root);
        cout << endl;
    }

    void search(int key) {
        Node* result = searchHelper(root, key);
        if (result != NULL)
            cout << "Tim thay " << key << endl;
        else
            cout << "Khong tim thay " << key << endl;
    }
};

int main() {
    RedBlackTree tree;

    int arr[] = {10, 20, 30, 15, 25, 5};
    for (int i = 0; i < 6; i++) {
        cout << "Chen " << arr[i] << endl;
        tree.insert(arr[i]);
        tree.inorder();
        cout << "-----------------\n";
    }

    tree.search(15);
    tree.search(100);

    return 0;
}