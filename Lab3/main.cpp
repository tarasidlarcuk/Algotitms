// Самостійна робота 3, варіант 22 - splay tree і left-leaning red-black tree
#include "Splay.h"
#include "RedBlack.h"
#include "Tree23.h"

Node *sp1 = nullptr, *sp2 = nullptr, *rb1 = nullptr, *rb2 = nullptr;

void printAll() {
    cout << "splay tree T1\n";                  printTree(sp1, false);
    cout << "splay tree T2\n";                  printTree(sp2, false);
    cout << "left-leaning red-black tree T1\n"; printTree(rb1, true);
    cout << "left-leaning red-black tree T2\n"; printTree(rb2, true);
}

// А: середнє арифметичне ключів
void taskA(Node* t) {
    int n = countNodes(t), k = 0;
    if (n == 0) { cout << "немає\n"; return; }
    int* a = new int[n];
    inorder(t, a, k);
    double sum = 0;
    for (int i = 0; i < n; i++) sum += a[i];
    cout << sum / n << "\n";
    delete[] a;
}

// Б: видалити всі ключі, кратні M
void taskB(Node*& t, int m, bool splayTree) {
    int n = countNodes(t), k = 0;
    int* a = new int[n + 1];
    inorder(t, a, k);
    for (int i = 0; i < n; i++)
        if (m != 0 && a[i] % m == 0) {
            if (splayTree) splayRemove(t, a[i]);
            else rbRemove(t, a[i]);
        }
    delete[] a;
    cout << "немає\n";
}

// В: чи однакові набори ключів у T1 і T2
void taskC(Node* t1, Node* t2) {
    int n1 = countNodes(t1), n2 = countNodes(t2), k1 = 0, k2 = 0;
    bool same = n1 == n2;
    if (same) {
        int* a = new int[n1 + 1];
        int* b = new int[n2 + 1];
        inorder(t1, a, k1);
        inorder(t2, b, k2);
        for (int i = 0; i < n1; i++)
            if (a[i] != b[i]) same = false;
        delete[] a; delete[] b;
    }
    cout << (same ? "так" : "ні") << "\n";
}

int main() {
    int n, x, m;
    cin >> n;
    for (int i = 0; i < n; i++) { cin >> x; splayInsert(sp1, x); rbInsert(rb1, x); }
    cin >> n;
    for (int i = 0; i < n; i++) { cin >> x; splayInsert(sp2, x); rbInsert(rb2, x); }
    cin >> m;

    cout << "завдання А\nрезультат splay tree: "; taskA(sp1);
    cout << "результат left-leaning red-black tree: "; taskA(rb1);
    printAll();

    cout << "\nзавдання Б\nрезультат splay tree: "; taskB(sp1, m, true);
    cout << "результат left-leaning red-black tree: "; taskB(rb1, m, false);
    printAll();

    cout << "\nзавдання В\nрезультат splay tree: "; taskC(sp1, sp2);
    cout << "результат left-leaning red-black tree: "; taskC(rb1, rb2);
    printAll();

    // Г: left-leaning red-black tree T1 -> 2-3 tree
    cout << "\nзавдання Г\nрезультат: немає\n";
    Node23* t23 = toTree23(rb1);
    printAll();
    cout << "2-3 tree з left-leaning red-black tree T1\n";
    print23(t23);

    free23(t23);
    freeTree(sp1); freeTree(sp2); freeTree(rb1); freeTree(rb2);
}
