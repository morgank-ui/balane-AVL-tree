
#include <iostream>
#include <algorithm>
using namespace std;

// Structure of an AVL tree node
struct Node {
    int data;
    Node* left;
    Node* right;
    int height;
};

// Get height of a node
int height(Node* node) {
    if (node == NULL)
        return 0;

    return node->height;
}

// Create a new node
Node* createNode(int value) {
    Node* node = new Node();

    node->data = value;
    node->left = NULL;
    node->right = NULL;
    node->height = 1;

    return node;
}

// Calculate balance factor
int getBalance(Node* node) {
    if (node == NULL)
        return 0;

    return height(node->left) - height(node->right);
}

// Right rotation
Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = 1 + max(height(y->left),
                        height(y->right));

    x->height = 1 + max(height(x->left),
                        height(x->right));

    return x;
}

// Left rotation
Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = 1 + max(height(x->left),
                        height(x->right));

    y->height = 1 + max(height(y->left),
                        height(y->right));

    return y;
}

// Insert a node into AVL tree
Node* insert(Node* node, int value) {

    // Normal BST insertion
    if (node == NULL)
        return createNode(value);

    if (value < node->data)
        node->left = insert(node->left, value);

    else if (value > node->data)
        node->right = insert(node->right, value);

    else
        return node;

    // Update height
    node->height = 1 + max(height(node->left),
                           height(node->right));

    // Get balance factor
    int balance = getBalance(node);

    // LL Case
    if (balance > 1 &&
        value < node->left->data)
        return rightRotate(node);

    // RR Case
    if (balance < -1 &&
        value > node->right->data)
        return leftRotate(node);

    // LR Case
    if (balance > 1 &&
        value > node->left->data) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    // RL Case
    if (balance < -1 &&
        value < node->right->data) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

// Display tree using inorder traversal
void inorder(Node* root) {
    if (root != NULL) {
        inorder(root->left);
        cout << root->data << " ";
        inorder(root->right);
    }
}

// Display tree structure
void displayTree(Node* root, int space = 0) {
    if (root == NULL)
        return;

    space += 5;

    displayTree(root->right, space);

    cout << endl;

    for (int i = 5; i < space; i++)
        cout << " ";

    cout << root->data << endl;

    displayTree(root->left, space);
}

// Main function
int main() {

    Node* root = NULL;

    int values[] = {
        40, 30, 50, 20, 60, 35,
        45, 46, 41, 70, 44
    };

    int n = sizeof(values) / sizeof(values[0]);

    // Insert elements
    for (int i = 0; i < n; i++) {
        root = insert(root, values[i]);
    }

    cout << "AVL TREE STRUCTURE:" << endl;

    displayTree(root);

    cout << "\nInorder Traversal: ";
    inorder(root);

    cout << endl;

    return 0;
}
