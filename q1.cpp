#include <iostream>
using namespace std;

class Node {
public:
    int key;
    Node* left;
    Node* right;

    Node(int k) {
        key = k;
        left = right = NULL;
    }
};

Node* rightRotate(Node* z) {
    Node* y = z->left;
    Node* t2 = y->right;

    y->right = z;
    z->left = t2;

    return y;
}

Node* leftRotate(Node* z) {
    Node* y = z->right;
    Node* t2 = y->left;

    y->left = z;
    z->right = t2;

    return y;
}

Node* makeTreeA() {
    Node* root = new Node(10);
    root->left = new Node(6);
    root->left->left = new Node(4);
    root->left->right = new Node(8);
    return root;
}

Node* makeTreeB() {
    Node* root = new Node(10);
    root->right = new Node(16);
    root->right->left = new Node(12);
    root->right->right = new Node(18);
    return root;
}

Node* convertAtoAVL(Node* root) {
    root = rightRotate(root);
    return root;
}

Node* convertBtoAVL(Node* root) {
    root = leftRotate(root);
    return root;
}

void inorder(Node* node) {
    if (node == NULL) {
        return;
    }
    inorder(node->left);
    cout << node->key << " ";
    inorder(node->right);
}

int main() {
    Node* rootA = makeTreeA();
    Node* rootB = makeTreeB();

    cout << "BST A (inorder): ";
    inorder(rootA);
    cout << endl;

    cout << "BST B (inorder): ";
    inorder(rootB);
    cout << endl;

    rootA = convertAtoAVL(rootA);
    rootB = convertBtoAVL(rootB);

    cout << "AVL A (inorder): ";
    inorder(rootA);
    cout << endl;

    cout << "AVL B (inorder): ";
    inorder(rootB);
    cout << endl;

    return 0;
}
