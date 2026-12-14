// спільне для бінарних дерев: вузол, повороти, виведення таблицею
#pragma once
#include <iostream>
using namespace std;

struct Node {
    int key;
    Node *left = nullptr, *right = nullptr;
    bool red = true; // колір потрібен лише для red-black tree
    Node(int k) : key(k) {}
};

Node* rotL(Node* h) {
    Node* x = h->right;
    h->right = x->left;
    x->left = h;
    x->red = h->red;
    h->red = true;
    return x;
}
Node* rotR(Node* h) {
    Node* x = h->left;
    h->left = x->right;
    x->right = h;
    x->red = h->red;
    h->red = true;
    return x;
}

int countNodes(Node* t) {
    return t ? 1 + countNodes(t->left) + countNodes(t->right) : 0;
}
int height(Node* t) {
    if (!t) return 0;
    int a = height(t->left), b = height(t->right);
    return 1 + (a > b ? a : b);
}
// ключі в порядку зростання в масив a
void inorder(Node* t, int* a, int& n) {
    if (!t) return;
    inorder(t->left, a, n);
    a[n++] = t->key;
    inorder(t->right, a, n);
}
void freeTree(Node*& t) {
    if (!t) return;
    freeTree(t->left);
    freeTree(t->right);
    delete t;
    t = nullptr;
}

// стовпчик шириною 8 символів (букви в utf-8 займають по 2 байти)
void col(const char* s) {
    int n = 0;
    for (const char* p = s; *p; p++)
        if ((*p & 0xC0) != 0x80) n++;
    cout << s;
    for (; n < 8; n++) cout << ' ';
}
void col(int x) {
    int n = x <= 0 ? 1 : 0;
    for (int y = x; y != 0; y /= 10) n++;
    cout << x;
    for (; n < 8; n++) cout << ' ';
}

// таблиця вузлів у порядку level-order
void printTree(Node* root, bool withColor) {
    col("вузол"); col("рівень"); col("батько"); col("бік");
    if (withColor) { col("ключ"); cout << "колір\n"; }
    else cout << "ключ\n";
    int n = countNodes(root);
    Node** q = new Node*[n + 1];
    int* par = new int[n + 1];
    int* lvl = new int[n + 1];
    int* side = new int[n + 1]; // 0 - корінь, 1 - лівий, 2 - правий
    int head = 0, tail = 0;
    auto push = [&](Node* v, int p, int l, int s) {
        q[tail] = v; par[tail] = p; lvl[tail] = l; side[tail++] = s;
    };
    if (root) push(root, 0, 1, 0);
    while (head < tail) {
        Node* v = q[head];
        int i = head++;
        col(i + 1); col(lvl[i]);
        if (par[i]) col(par[i]); else col("-");
        col(side[i] == 0 ? "-" : side[i] == 1 ? "лівий" : "правий");
        if (withColor) { col(v->key); cout << (v->red ? "червоний\n" : "чорний\n"); }
        else cout << v->key << "\n";
        if (v->left) push(v->left, i + 1, lvl[i] + 1, 1);
        if (v->right) push(v->right, i + 1, lvl[i] + 1, 2);
    }
    cout << "висота: " << height(root) << "\n";
    delete[] q; delete[] par; delete[] lvl; delete[] side;
}
