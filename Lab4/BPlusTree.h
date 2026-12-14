// B+ tree порядку m = 6: у вузлі до 5 ключів, у внутрішньому до 6 нащадків
#pragma once
#include "Record.h"

const int M = 6;

struct BNode {
    bool leaf = true;
    int n = 0;
    int key[M];           // на один більше, щоб тимчасово вмістити переповнення
    Record* rec[M];       // лише в листках
    BNode* ch[M + 1];     // лише у внутрішніх вузлах
    BNode* next = nullptr; // наступний листок
};

// вставляє запис у піддерево; якщо вузол розщепився - повертає правий вузол і sep
BNode* insertRec(BNode* t, Record* r, int& sep) {
    int i = t->n;
    if (t->leaf) {
        while (i > 0 && t->key[i - 1] > r->key) {
            t->key[i] = t->key[i - 1];
            t->rec[i] = t->rec[i - 1];
            i--;
        }
        t->key[i] = r->key;
        t->rec[i] = r;
        t->n++;
        if (t->n < M) return nullptr;
        BNode* right = new BNode; // ділимо листок навпіл
        right->n = M - M / 2;
        for (int j = 0; j < right->n; j++) {
            right->key[j] = t->key[M / 2 + j];
            right->rec[j] = t->rec[M / 2 + j];
        }
        t->n = M / 2;
        right->next = t->next;
        t->next = right;
        sep = right->key[0];
        return right;
    }
    int c = 0;
    while (c < t->n && r->key >= t->key[c]) c++;
    int s;
    BNode* nw = insertRec(t->ch[c], r, s);
    if (!nw) return nullptr;
    for (i = t->n; i > c; i--) {
        t->key[i] = t->key[i - 1];
        t->ch[i + 1] = t->ch[i];
    }
    t->key[c] = s;
    t->ch[c + 1] = nw;
    t->n++;
    if (t->n < M) return nullptr;
    BNode* right = new BNode; // середній ключ іде вгору
    right->leaf = false;
    int mid = M / 2;
    right->n = t->n - mid - 1;
    for (int j = 0; j < right->n; j++) right->key[j] = t->key[mid + 1 + j];
    for (int j = 0; j <= right->n; j++) right->ch[j] = t->ch[mid + 1 + j];
    sep = t->key[mid];
    t->n = mid;
    return right;
}

void bInsert(BNode*& root, Record* r) {
    if (!root) root = new BNode;
    int sep;
    BNode* right = insertRec(root, r, sep);
    if (right) {
        BNode* nr = new BNode;
        nr->leaf = false;
        nr->n = 1;
        nr->key[0] = sep;
        nr->ch[0] = root;
        nr->ch[1] = right;
        root = nr;
    }
}

// А: усі записи з ключами від a до b - спускаємось до листка і йдемо по next
int bRange(BNode* t, int a, int b) {
    if (!t) return 0;
    while (!t->leaf) {
        int c = 0;
        while (c < t->n && a > t->key[c]) c++;
        t = t->ch[c];
    }
    int found = 0;
    for (; t; t = t->next)
        for (int i = 0; i < t->n; i++) {
            if (t->key[i] > b) return found;
            if (t->key[i] >= a) { printRecord(*t->rec[i]); found++; }
        }
    return found;
}

int bCount(BNode* t) {
    if (!t) return 0;
    int s = 1;
    if (!t->leaf)
        for (int i = 0; i <= t->n; i++) s += bCount(t->ch[i]);
    return s;
}

// виведення за рівнями (обхід у ширину)
void bPrint(BNode* root) {
    col("вузол"); col("рівень"); col("батько"); cout << "ключі\n";
    int n = bCount(root), head = 0, tail = 0;
    BNode** q = new BNode*[n + 1];
    int* par = new int[n + 1];
    int* lvl = new int[n + 1];
    if (root) { q[tail] = root; par[tail] = 0; lvl[tail++] = 1; }
    while (head < tail) {
        BNode* v = q[head];
        int i = head++;
        col(i + 1); col(lvl[i]);
        if (par[i]) col(par[i]); else col("-");
        for (int j = 0; j < v->n; j++) cout << (j ? " " : "") << v->key[j];
        cout << "\n";
        if (!v->leaf)
            for (int j = 0; j <= v->n; j++) {
                q[tail] = v->ch[j]; par[tail] = i + 1; lvl[tail++] = lvl[i] + 1;
            }
    }
    cout << "висота: " << (n ? lvl[n - 1] : 0) << "\n";
    delete[] q; delete[] par; delete[] lvl;
}

void bFree(BNode*& t) {
    if (!t) return;
    if (!t->leaf)
        for (int i = 0; i <= t->n; i++) bFree(t->ch[i]);
    delete t;
    t = nullptr;
}
