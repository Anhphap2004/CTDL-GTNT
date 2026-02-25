#include <iostream>
#include <queue>
using namespace std;

class BTreeNode {
    int *keys;
    int t;
    BTreeNode **C;
    int n;
    bool leaf;

public:
    BTreeNode(int _t, bool _leaf);
    void traverse();
    BTreeNode* search(int k);
    void insertNonFull(int k);
    void splitChild(int i, BTreeNode *y);

    friend class BTree;
};

class BTree {
    BTreeNode *root;
    int t;

public:
    BTree(int _t) {
        root = NULL;
        t = _t;
    }

    void traverse() {
        if (root != NULL)
            root->traverse();
        cout << endl;
    }

    void insert(int k);
    void search(int k);
    void printTree();   
};


BTreeNode::BTreeNode(int _t, bool _leaf) {
    t = _t;
    leaf = _leaf;

    keys = new int[2*t - 1];
    C = new BTreeNode*[2*t];

    for (int i = 0; i < 2*t; i++)
        C[i] = NULL;

    n = 0;
}

void BTreeNode::traverse() {
    int i;
    for (i = 0; i < n; i++) {
        if (!leaf)
            C[i]->traverse();
        cout << keys[i] << " ";
    }
    if (!leaf)
        C[i]->traverse();
}

BTreeNode* BTreeNode::search(int k) {
    int i = 0;
    while (i < n && k > keys[i])
        i++;

    if (i < n && keys[i] == k)
        return this;

    if (leaf)
        return NULL;

    return C[i]->search(k);
}

void BTreeNode::insertNonFull(int k) {
    int i = n - 1;

    if (leaf) {
        while (i >= 0 && keys[i] > k) {
            keys[i+1] = keys[i];
            i--;
        }
        keys[i+1] = k;
        n++;
    }
    else {
        while (i >= 0 && keys[i] > k)
            i--;

        if (C[i+1]->n == 2*t - 1) {
            splitChild(i+1, C[i+1]);
            if (keys[i+1] < k)
                i++;
        }

        C[i+1]->insertNonFull(k);
    }
}

void BTreeNode::splitChild(int i, BTreeNode *y) {
    BTreeNode *z = new BTreeNode(y->t, y->leaf);
    z->n = t - 1;

    for (int j = 0; j < t - 1; j++)
        z->keys[j] = y->keys[j + t];

    if (!y->leaf) {
        for (int j = 0; j < t; j++)
            z->C[j] = y->C[j + t];
    }

    y->n = t - 1;

    for (int j = n; j >= i + 1; j--)
        C[j + 1] = C[j];

    C[i + 1] = z;

    for (int j = n - 1; j >= i; j--)
        keys[j + 1] = keys[j];

    keys[i] = y->keys[t - 1];
    n++;
}


void BTree::insert(int k) {

    if (root == NULL) {
        root = new BTreeNode(t, true);
        root->keys[0] = k;
        root->n = 1;
    }
    else {
        if (root->n == 2*t - 1) {

            BTreeNode *s = new BTreeNode(t, false);
            s->C[0] = root;

            s->splitChild(0, root);

            int i = 0;
            if (s->keys[0] < k)
                i++;

            s->C[i]->insertNonFull(k);
            root = s;
        }
        else {
            root->insertNonFull(k);
        }
    }

    cout << "Da chen " << k << " vao cay.\n";
    printTree();  
}

void BTree::search(int k) {
    if (root != NULL && root->search(k) != NULL)
        cout << "Tim thay " << k << endl;
    else
        cout << "Khong tim thay " << k << endl;
}


void BTree::printTree() {
    if (root == NULL) return;

    queue<BTreeNode*> q;
    q.push(root);

    cout << "Cau truc cay:\n";

    while (!q.empty()) {
        int size = q.size();

        while (size--) {
            BTreeNode* node = q.front();
            q.pop();

            cout << "[ ";
            for (int i = 0; i < node->n; i++)
                cout << node->keys[i] << " ";
            cout << "] ";

            if (!node->leaf) {
                for (int i = 0; i <= node->n; i++)
                    if (node->C[i] != NULL)
                        q.push(node->C[i]);
            }
        }
        cout << endl;
    }
}



int main() {

    BTree tree(2); 

    tree.insert(10);
    tree.insert(20);
    tree.insert(5);
    tree.insert(6);
    tree.insert(12);
    tree.insert(30);
    tree.insert(7);
    tree.insert(17);

    cout << "\nTim kiem 6:\n";
    tree.search(6);

    cout << "Tim kiem 15:\n";
    tree.search(15);

    return 0;
}