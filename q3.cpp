#include <iostream>
using namespace std;

class Node {
public:
    int key;
    int height;
    Node* left;
    Node* right;

    Node(int k) {
        key = k;
        height = 1;
        left = right = NULL;
    }
};

int getHeight(Node* n) {
    if (n == NULL) {
        return 0;
    }
    return n->height;
}

int getBalance(Node* n) {
    if (n == NULL) {
        return 0;
    }
    return getHeight(n->left) - getHeight(n->right);
}

int maxVal(int a, int b) {
    return (a > b) ? a : b;
}

Node* rightRotate(Node* z) {
    Node* y = z->left;
    Node* t2 = y->right;

    y->right = z;
    z->left = t2;

    z->height = 1 + maxVal(getHeight(z->left), getHeight(z->right));
    y->height = 1 + maxVal(getHeight(y->left), getHeight(y->right));

    return y;
}

Node* leftRotate(Node* z) {
    Node* y = z->right;
    Node* t2 = y->left;

    y->left = z;
    z->right = t2;

    z->height = 1 + maxVal(getHeight(z->left), getHeight(z->right));
    y->height = 1 + maxVal(getHeight(y->left), getHeight(y->right));

    return y;
}

class AVLTree {
public:
    Node* root;

    AVLTree() {
        root = NULL;
    }

    Node* insert(Node* node, int key) {
        if (node == NULL) {
            return new Node(key);
        }

        if (key < node->key) {
            node->left = insert(node->left, key);
        }
        else if (key > node->key) {
            node->right = insert(node->right, key);
        }
        else {
            return node;
        }

        node->height = 1 + maxVal(getHeight(node->left), getHeight(node->right));

        int balance = getBalance(node);

        if (balance > 1 && key < node->left->key) {
            return rightRotate(node);
        }
        if (balance < -1 && key > node->right->key) {
            return leftRotate(node);
        }
        if (balance > 1 && key > node->left->key) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }
        if (balance < -1 && key < node->right->key) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    void insert(int key) {
        root = insert(root, key);
    }

    void rotateRootLeft() {
        if (root != NULL) {
            root = leftRotate(root);
        }
    }

    void preorder(Node* node) {
        if (node == NULL) {
            return;
        }
        cout << node->key << " ";
        preorder(node->left);
        preorder(node->right);
    }

    void printPreorder() {
        preorder(root);
        cout << endl;
    }
};

int main() {
    AVLTree t;

    t.insert(50);
    t.insert(30);
    t.insert(70);
    t.insert(20);
    t.insert(40);
    t.insert(60);
    t.insert(80);

    t.insert(55);

    cout << "Preorder before left rotation at root: ";
    t.printPreorder();

    t.rotateRootLeft();

    cout << "Preorder after left rotation at root: ";
    t.printPreorder();

    return 0;
}
