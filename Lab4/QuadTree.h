// point-region quadtree над [0, 100] x [0, 100], у листку до 4 точок
#pragma once
#include "Record.h"

const int CAP = 4;

struct QNode {
    double x1, y1, x2, y2; // область
    int n = 0;
    Record* rec[CAP];
    QNode* ch[4] = {nullptr, nullptr, nullptr, nullptr}; // NW, NE, SW, SE
    QNode(double a, double b, double c, double d) : x1(a), y1(b), x2(c), y2(d) {}
};

bool isLeaf(QNode* t) { return t->ch[0] == nullptr; }

int quadrant(QNode* t, int x, int y) {
    double mx = (t->x1 + t->x2) / 2, my = (t->y1 + t->y2) / 2;
    if (y >= my) return x < mx ? 0 : 1;
    return x < mx ? 2 : 3;
}

void qInsert(QNode* t, Record* r) {
    if (isLeaf(t)) {
        if (t->n < CAP) { t->rec[t->n++] = r; return; }
        // листок повний - ділимо на 4 частини і переносимо точки
        double mx = (t->x1 + t->x2) / 2, my = (t->y1 + t->y2) / 2;
        t->ch[0] = new QNode(t->x1, my, mx, t->y2);
        t->ch[1] = new QNode(mx, my, t->x2, t->y2);
        t->ch[2] = new QNode(t->x1, t->y1, mx, my);
        t->ch[3] = new QNode(mx, t->y1, t->x2, my);
        for (int i = 0; i < t->n; i++)
            qInsert(t->ch[quadrant(t, t->rec[i]->x, t->rec[i]->y)], t->rec[i]);
        t->n = 0;
    }
    qInsert(t->ch[quadrant(t, r->x, r->y)], r);
}

// Б: точки у вікні [a1, a2] x [b1, b2]
int qRange(QNode* t, int a1, int b1, int a2, int b2) {
    if (t->x2 < a1 || t->x1 > a2 || t->y2 < b1 || t->y1 > b2) return 0;
    int found = 0;
    if (isLeaf(t)) {
        for (int i = 0; i < t->n; i++) {
            Record* r = t->rec[i];
            if (r->x >= a1 && r->x <= a2 && r->y >= b1 && r->y <= b2) {
                printRecord(*r);
                found++;
            }
        }
        return found;
    }
    for (int c = 0; c < 4; c++) found += qRange(t->ch[c], a1, b1, a2, b2);
    return found;
}

// В: запис із точкою (x, y)
Record* qFind(QNode* t, int x, int y) {
    while (!isLeaf(t)) t = t->ch[quadrant(t, x, y)];
    for (int i = 0; i < t->n; i++)
        if (t->rec[i]->x == x && t->rec[i]->y == y) return t->rec[i];
    return nullptr;
}

int qCount(QNode* t) {
    if (!t) return 0;
    int s = 1;
    for (int c = 0; c < 4; c++) s += qCount(t->ch[c]);
    return s;
}

// виведення за рівнями: область вузла, а в листків ще й точки
void qPrint(QNode* root) {
    col("вузол"); col("рівень"); col("батько"); cout << "область / точки\n";
    int n = qCount(root), head = 0, tail = 0, h = 0;
    QNode** q = new QNode*[n + 1];
    int* par = new int[n + 1];
    int* lvl = new int[n + 1];
    q[tail] = root; par[tail] = 0; lvl[tail++] = 1;
    while (head < tail) {
        QNode* v = q[head];
        int i = head++;
        col(i + 1); col(lvl[i]);
        if (par[i]) col(par[i]); else col("-");
        cout << "[" << v->x1 << ", " << v->x2 << "]x";
        cout << "[" << v->y1 << ", " << v->y2 << "]";
        if (isLeaf(v)) {
            cout << " точки:";
            for (int k = 0; k < v->n; k++)
                cout << " (" << v->rec[k]->x << ", " << v->rec[k]->y << ")";
            if (v->n == 0) cout << " немає";
        }
        cout << "\n";
        if (lvl[i] > h) h = lvl[i];
        if (!isLeaf(v))
            for (int c = 0; c < 4; c++) {
                q[tail] = v->ch[c]; par[tail] = i + 1; lvl[tail++] = lvl[i] + 1;
            }
    }
    cout << "висота: " << h << "\n";
    delete[] q; delete[] par; delete[] lvl;
}

void qFree(QNode*& t) {
    if (!t) return;
    for (int c = 0; c < 4; c++) qFree(t->ch[c]);
    delete t;
    t = nullptr;
}
