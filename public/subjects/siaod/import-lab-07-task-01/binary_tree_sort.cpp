#define NOMINMAX
#include <windows.h>
#ifdef max
#undef max
#endif
#include <iostream>
#include <vector>

using namespace std;

struct Node
{
    int value;
    Node* left;
    Node* right;
};

Node* insertNode(Node* root, int value)
{
    if (root == NULL)
    {
        Node* node = new Node;
        node->value = value;
        node->left = NULL;
        node->right = NULL;
        return node;
    }

    if (value < root->value)
        root->left = insertNode(root->left, value);
    else
        root->right = insertNode(root->right, value);

    return root;
}

void leftTraversal(Node* root)
{
    if (root == NULL)
        return;

    cout << root->value << ' ';
    leftTraversal(root->left);
    leftTraversal(root->right);
}

void rightTraversal(Node* root)
{
    if (root == NULL)
        return;

    cout << root->value << ' ';
    rightTraversal(root->right);
    rightTraversal(root->left);
}

void symmetricTraversal(Node* root)
{
    if (root == NULL)
        return;

    symmetricTraversal(root->left);
    cout << root->value << ' ';
    symmetricTraversal(root->right);
}

void fillSortedArray(Node* root, vector<int>& values)
{
    if (root == NULL)
        return;

    fillSortedArray(root->left, values);
    values.push_back(root->value);
    fillSortedArray(root->right, values);
}

void deleteTree(Node* root)
{
    if (root == NULL)
        return;

    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

void printArray(const int values[], int count)
{
    for (int i = 0; i < count; i++)
        cout << values[i] << ' ';
    cout << endl;
}

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    int values[] = {4, 5, 13, 8, 41, 52, 41, 64, 52, 17, 8, 9, 30};
    const int SIZE = sizeof(values) / sizeof(values[0]);
    Node* root = NULL;

    for (int i = 0; i < SIZE; i++)
        root = insertNode(root, values[i]);

    cout << "Исходный массив варианта 2:" << endl;
    printArray(values, SIZE);

    cout << "Обход слева направо:" << endl;
    leftTraversal(root);
    cout << endl;

    cout << "Обход справа налево:" << endl;
    rightTraversal(root);
    cout << endl;

    cout << "Симметрический обход:" << endl;
    symmetricTraversal(root);
    cout << endl;

    vector<int> sortedValues;
    fillSortedArray(root, sortedValues);

    cout << "Массив после сортировки деревом:" << endl;
    for (int i = 0; i < static_cast<int>(sortedValues.size()); i++)
        cout << sortedValues[i] << ' ';
    cout << endl;

    deleteTree(root);
    return 0;
}
