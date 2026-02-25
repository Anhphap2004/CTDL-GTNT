#include <iostream>
using namespace std;

class BTreeNode {
public:
    int keys[3];       
    BTreeNode* C[4];  
    int n;
    bool leaf;

    BTreeNode(bool _leaf) {
        leaf = _leaf;
        n = 0;
        for (int i = 0; i < 4; i++)
            C[i] = NULL;
    }
};

class BTree {
    BTreeNode* root;

public:
    BTree() {
        root = NULL;
    }

    void splitChild(BTreeNode* parent, int i, BTreeNode* y) {
        BTreeNode* z = new BTreeNode(y->leaf);
        z->n = 1;

        z->keys[0] = y->keys[2];

        if (!y->leaf) {
            z->C[0] = y->C[2];
            z->C[1] = y->C[3];
        }

        y->n = 1;

        for (int j = parent->n; j >= i + 1; j--)
            parent->C[j + 1] = parent->C[j];

        parent->C[i + 1] = z;

        for (int j = parent->n - 1; j >= i; j--)
            parent->keys[j + 1] = parent->keys[j];

        parent->keys[i] = y->keys[1];
        parent->n++;
    }

    void insertNonFull(BTreeNode* node, int k) {
        int i = node->n - 1;

        if (node->leaf) {
            while (i >= 0 && node->keys[i] > k) {
                node->keys[i + 1] = node->keys[i];
                i--;
            }
            node->keys[i + 1] = k;
            node->n++;
        } else {
            while (i >= 0 && node->keys[i] > k)
                i--;

            if (node->C[i + 1]->n == 3) {
                splitChild(node, i + 1, node->C[i + 1]);
                if (node->keys[i + 1] < k)
                    i++;
            }
            insertNonFull(node->C[i + 1], k);
        }
    }

    void insert(int k) {
        if (root == NULL) {
            root = new BTreeNode(true);
            root->keys[0] = k;
            root->n = 1;
        } else {
            if (root->n == 3) {
                BTreeNode* s = new BTreeNode(false);
                s->C[0] = root;
                splitChild(s, 0, root);

                int i = 0;
                if (s->keys[0] < k)
                    i++;

                insertNonFull(s->C[i], k);
                root = s;
            } else {
                insertNonFull(root, k);
            }
        }
    }

    // ===== HIỂN THỊ XOAY NGANG GIỐNG AVL =====

    void printTree(BTreeNode* node, int space = 0, int height = 10) {
        if (node == NULL)
            return;

        space += height;

        // in nhánh phải trước
        printTree(node->C[node->n], space);

        cout << endl;
        for (int i = height; i < space; i++)
            cout << " ";

        cout << "[";
        for (int i = 0; i < node->n; i++) {
            cout << node->keys[i];
            if (i != node->n - 1) cout << " ";
        }
        cout << "]\n";

        // in các nhánh còn lại
        for (int i = node->n - 1; i >= 0; i--)
            printTree(node->C[i], space);
    }

    void show() {
        printTree(root);
    }
};

int main() {
    BTree t;

    int arr[] = {10, 20, 5, 6, 12, 30, 7, 17};

    for (int i = 0; i < 8; i++) {
        t.insert(arr[i]);
        cout << "\nSau khi chen " << arr[i] << ":\n";
        t.show();
        cout << "-------------------\n";
    }

    return 0;
}