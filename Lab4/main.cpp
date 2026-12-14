// Самостійна робота 4, варіант 22 - B+ tree (m = 6) і quadtree (місткість листка 4)
#include "BPlusTree.h"
#include "QuadTree.h"

const int N = 50;

int main() {
    Record r[N];
    generate(r, N);
    cout << "записи\n";
    col("номер"); col("ключ"); cout << "точка\n";
    for (int i = 0; i < N; i++) printRecord(r[i]);

    BNode* bt = nullptr;
    QNode* qt = new QNode(0, 0, 100, 100);
    for (int i = 0; i < N; i++) {
        bInsert(bt, &r[i]);
        qInsert(qt, &r[i]);
    }
    cout << "\nB+ tree, m = 6\n";
    bPrint(bt);
    cout << "\nquadtree над [0, 100] x [0, 100], місткість листка 4\n";
    qPrint(qt);

    int k, x, y;
    cin >> k;
    cout << "\nзавдання А: записи з ключами з [" << k << ", " << k + 30 << "]\n";
    col("номер"); col("ключ"); cout << "точка\n";
    if (bRange(bt, k, k + 30) == 0) cout << "немає\n";

    cin >> x >> y;
    cout << "\nзавдання Б: точки у вікні [" << x << ", " << x + 20 << "] x [";
    cout << y << ", " << y + 20 << "]\n";
    col("номер"); col("ключ"); cout << "точка\n";
    if (qRange(qt, x, y, x + 20, y + 20) == 0) cout << "немає\n";

    cin >> x >> y;
    cout << "\nзавдання В: запис із точкою (" << x << ", " << y << ")\n";
    Record* f = qFind(qt, x, y);
    if (f) cout << "номер: " << f->num << ", ключ: " << f->key << "\n";
    else cout << "немає\n";

    bFree(bt);
    qFree(qt);
}
