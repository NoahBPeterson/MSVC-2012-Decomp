// Loops the vectorizer takes, one it has to leave, and recursion.
#include "program.h"

double kernel(float *a, const float *b, int n, float scale)
{
    double sum = 0;
    for (int i = 0; i < n; i++)
        a[i] = a[i] * scale + b[i];
    for (int i = 0; i < n; i++)
        sum += sqrt((double)a[i]);
    for (int i = 1; i + 1 < n; i++)
        if (a[i] > a[i - 1] && a[i] > a[i + 1])
            sum -= a[i];
    return sum;
}

Node *insert(Node *node, int key, double weight)
{
    if (!node) {
        node = new Node;
        node->key = key;
        node->weight = weight;
        node->left = node->right = 0;
    } else if (key < node->key)
        node->left = insert(node->left, key, weight);
    else if (key > node->key)
        node->right = insert(node->right, key, weight);
    else
        node->weight += weight * 1e-3;
    return node;
}

double walk(const Node *node, int depth)
{
    return node ? walk(node->left, depth + 1) + node->weight / (depth + 1) + walk(node->right, depth + 1) : 0;
}
