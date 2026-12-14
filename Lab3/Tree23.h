// 2-3 tree, отримане з left-leaning red-black tree
#pragma once
#include "Utils.h"

struct Node23 {
    int n = 0;          // кількість ключів (1 або 2)
    int key[2];
    Node23* ch[3] = {nullptr, nullptr, nullptr};
};

// червоне ліве посилання разом з батьком дає 3-вузол
Node23* toTree23(Node* h) {
    if (!h) return nullptr;
    Node23* v = new Node23;
    if (h->left && h->left->red) {
        v->n = 2;
        v->key[0] = h->left->key;
        v->key[1] = h->key;
        v->ch[0] = toTree23(h->left->left);
        v->ch[1] = toTree23(h->left->right);
        v->ch[2] = toTree23(h->right);
    } else {
        v->n = 1;
        v->key[0] = h->key;
        v->ch[0] = toTree23(h->left);
        v->ch[1] = toTree23(h->right);
    }
    return v;
}

int count23(Node23* t) {
    if (!t) return 0;
    return 1 + count23(t->ch[0]) + count23(t->ch[1]) + count23(t->ch[2]);
}

void print23(Node23* root) {
    col("вузол"); col("рівень"); col("батько"); col("нащадок"); cout << "ключі\n";
    int n = count23(root), head = 0, tail = 0, h = 0;
    Node23** q = new Node23*[n + 1];
    int* par = new int[n + 1];
    int* lvl = new int[n + 1];
    int* num = new int[n + 1]; // номер нащадка в батька
    auto push = [&](Node23* v, int p, int l, int c) {
        q[tail] = v; par[tail] = p; lvl[tail] = l; num[tail++] = c;
    };
    if (root) push(root, 0, 1, 0);
    while (head < tail) {
        Node23* v = q[head];
        int i = head++;
        col(i + 1); col(lvl[i]);
        if (par[i]) { col(par[i]); col(num[i]); } else { col("-"); col("-"); }
        cout << v->key[0];
        if (v->n == 2) cout << " " << v->key[1];
        cout << "\n";
        if (lvl[i] > h) h = lvl[i];
        for (int c = 0; c <= v->n; c++)
            if (v->ch[c]) push(v->ch[c], i + 1, lvl[i] + 1, c + 1);
    }
    cout << "висота: " << h << "\n";
    delete[] q; delete[] par; delete[] lvl; delete[] num;
}

void free23(Node23*& t) {
    if (!t) return;
    for (int c = 0; c < 3; c++) free23(t->ch[c]);
    delete t;
    t = nullptr;
}
