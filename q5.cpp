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

int maxVal(int a, int b) {
    return (a > b) ? a : b;
}

int getBalance(Node* n) {
    if (n == NULL) {
        return 0;
    }
    return getHeight(n->left) - getHeight(n->right);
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

    bool kthsmallest(Node* node, int &k, int &result) {
        if (node == NULL) {
            return false;
        }

        if (kthsmallest(node->left, k, result)) {
            return true;
        }

        k--;
        if (k == 0) {
            result = node->key;
            return true;
        }

        return kthsmallest(node->right, k, result);
    }

    bool kthlargest(Node* node, int &k, int &result) {
        if (node == NULL) {
            return false;
        }

        if (kthlargest(node->right, k, result)) {
            return true;
        }

        k--;
        if (k == 0) {
            result = node->key;
            return true;
        }

        return kthlargest(node->left, k, result);
    }

    bool kthSmallest(int k, int &value) {
        return kthsmallest(root, k, value);
    }

    bool kthLargest(int k, int &value) {
        return kthlargest(root, k, value);
    }

    void printRootHeights() {
        if (root == NULL) {
            cout << "Tree is empty." << endl;
            return;
        }
        int leftH = getHeight(root->left);
        int rightH = getHeight(root->right);
        cout << "Left height " << leftH << endl;
        cout << "Right height " << rightH << endl;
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

    int k;
    cout << "Enter k: ";
    cin >> k;

    int kthSmall, kthLarge;

    if (t.kthSmallest(k, kthSmall)) {
        cout << "kth smallest key: " << kthSmall << endl;
    }
    else {
        cout << "k is larger than number of nodes." << endl;
    }

    if (t.kthLargest(k, kthLarge)) {
        cout << "kth largest key: " << kthLarge << endl;
    }
    else {
        cout << "k is larger than number of nodes." << endl;
    }

    t.printRootHeights();

    return 0;
}
