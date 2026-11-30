
#include <iostream>
#include <algorithm>
using namespace std;

// Structure of an AVL Tree node
struct Node {
    int data;
    Node* left;
    Node* right;
    int height;
};

// Get height of a node
int getHeight(Node* node) {
    if (node == NULL)
        return 0;

    return node->height;
}

// Calculate balance factor
int getBalance(Node* node) {
    if (node == NULL)
        return 0;

    return getHeight(node->left) -
           getHeight(node->right);
}

// Create a new node
Node* createNode(int value) {
    Node* newNode = new Node();

    newNode->data = value;
    newNode->left = NULL;
    newNode->right = NULL;
    newNode->height = 1;

    return newNode;
}

// RIGHT ROTATION (LL CASE)
Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = 1 + max(getHeight(y->left),
                        getHeight(y->right));

    x->height = 1 + max(getHeight(x->left),
                        getHeight(x->right));

    return x;
}

// LEFT ROTATION (RR CASE)
Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = 1 + max(getHeight(x->left),
                        getHeight(x->right));

    y->height = 1 + max(getHeight(y->left),
                        getHeight(y->right));

    return y;
}

// INSERTION AND BALANCING
Node* insert(Node* node, int value) {

    // Step 1: Normal BST insertion
    if (node == NULL)
        return createNode(value);

    if (value < node->data)
        node->left = insert(node->left, value);

    else if (value > node->data)
        node->right = insert(node->right, value);

    else
        return node;

    // Step 2: Update height
    node->height = 1 + max(getHeight(node->left),
                           getHeight(node->right));

    // Step 3: Calculate balance factor
    int balance = getBalance(node);

    // Step 4: Check and correct imbalance

    // LL CASE
    if (balance > 1 &&
        value < node->left->data) {

        cout << "LL Rotation at " << node->data << endl;
        return rightRotate(node);
    }

    // RR CASE
    if (balance < -1 &&
        value > node->right->data) {

        cout << "RR Rotation at " << node->data << endl;
        return leftRotate(node);
    }

    // LR CASE
    if (balance > 1 &&
        value > node->left->data) {

        cout << "LR Rotation at " << node->data << endl;

        node->left = leftRotate(node->left);

        return rightRotate(node);
    }

    // RL CASE
    if (balance < -1 &&
        value < node->right->data) {

        cout << "RL Rotation at " << node->data << endl;

        node->right = rightRotate(node->right);

        return leftRotate(node);
    }

    // Step 5: Return balanced node
    return node;
}

// Display AVL tree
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

// Inorder traversal
void inorder(Node* root) {

    if (root != NULL) {

        inorder(root->left);

        cout << root->data << " ";

        inorder(root->right);
    }
}

// MAIN FUNCTION
int main() {

    Node* root = NULL;

    int elements[] = {
        40, 30, 50, 20, 60, 35,
        45, 46, 41, 70, 44
    };

    int n = sizeof(elements) / sizeof(elements[0]);

    cout << "AVL TREE INSERTION" << endl;

    // Insert elements one by one
    for (int i = 0; i < n; i++) {

        cout << "\nInserting: " << elements[i] << endl;

        root = insert(root, elements[i]);
    }

    // Display final AVL tree
    cout << "\n\nFINAL AVL TREE:" << endl;

    displayTree(root);

    // Display inorder traversal
    cout << "\nInorder Traversal: ";

    inorder(root);

    cout << endl;

    return 0;
}
