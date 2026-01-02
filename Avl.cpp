#include <iostream>
using namespace std;

struct Node
{
    int key;
    Node *left;
    Node *right;
    int height;

    Node(int k)
    {
        key = k;
        left = right = nullptr;
        height = 1;
    }
};

int h(Node *n)
{
    return (n == nullptr) ? 0 : n->height;
}

int max(int a, int b)
{
    return (a > b) ? a : b;
}

int balance(Node *n)
{
    if (n == nullptr)
        return 0;
    return h(n->right) - h(n->left);
}

Node *rotateLeft(Node *x)
{
    Node *y = x->right;
    Node *t = y->left;

    y->left = x;
    x->right = t;

    x->height = max(h(x->left), h(x->right)) + 1;
    y->height = max(h(y->left), h(y->right)) + 1;

    return y;
}

Node *rotateRight(Node *y)
{
    Node *x = y->left;
    Node *t = x->right;

    x->right = y;
    y->left = t;

    y->height = max(h(y->left), h(y->right)) + 1;
    x->height = max(h(x->left), h(x->right)) + 1;

    return x;
}

Node *insert(Node *root, int key)
{
    if (root == nullptr)
        return new Node(key);

    if (key < root->key)
        root->left = insert(root->left, key);
    else if (key > root->key)
        root->right = insert(root->right, key);
    else
        return root;

    root->height = max(h(root->left), h(root->right)) + 1;
    int bf = balance(root);

    if (bf > 1 && key > root->right->key)
        return rotateLeft(root);

    if (bf < -1 && key < root->left->key)
        return rotateRight(root);

    if (bf > 1 && key < root->right->key)
    {
        root->right = rotateRight(root->right);
        return rotateLeft(root);
    }

    if (bf < -1 && key > root->left->key)
    {
        root->left = rotateLeft(root->left);
        return rotateRight(root);
    }

    return root;
}

Node *minNode(Node *n)
{
    while (n->left != nullptr)
        n = n->left;
    return n;
}

Node *remove(Node *root, int key)
{
    if (root == nullptr)
        return root;

    if (key < root->key)
        root->left = remove(root->left, key);
    else if (key > root->key)
        root->right = remove(root->right, key);
    else
    {
        if (root->left == nullptr || root->right == nullptr)
        {
            Node *temp = (root->left) ? root->left : root->right;

            if (temp == nullptr)
            {
                temp = root;
                root = nullptr;
            }
            else
                *root = *temp;

            delete temp;
        }
        else
        {
            Node *temp = minNode(root->right);
            root->key = temp->key;
            root->right = remove(root->right, temp->key);
        }
    }

    if (root == nullptr)
        return root;

    root->height = max(h(root->left), h(root->right)) + 1;
    int bf = balance(root);

    if (bf > 1 && balance(root->right) >= 0)
        return rotateLeft(root);

    if (bf > 1 && balance(root->right) < 0)
    {
        root->right = rotateRight(root->right);
        return rotateLeft(root);
    }

    if (bf < -1 && balance(root->left) <= 0)
        return rotateRight(root);

    if (bf < -1 && balance(root->left) > 0)
    {
        root->left = rotateLeft(root->left);
        return rotateRight(root);
    }

    return root;
}

Node *search(Node *root, int key)
{
    if (root == nullptr || root->key == key)
        return root;

    if (key < root->key)
        return search(root->left, key);
    else
        return search(root->right, key);
}

void inorder(Node *root)
{
    if (!root)
        return;
    inorder(root->left);
    cout << root->key << " ";
    inorder(root->right);
}

int main()
{
    Node *root = nullptr;

    root = insert(root, 10);
    root = insert(root, 20);
    root = insert(root, 30);
    root = insert(root, 25);
    root = insert(root, 5);

    inorder(root);
    cout << endl;

    root = remove(root, 20);
    inorder(root);
    cout << endl;

    int x = 25;
    if (search(root, x))
        cout << "found\n";
    else
        cout << "not found\n";

    return 0;
}
