// Самостійна робота 5, варіант 22
// генератор: монета, спосіб 1 (14 біт); hash table: FNV-1a, double hashing, m = 32
#include "HashTable.h"
#include "InvertedIndex.h"

const int N = 25;

void printList(Record* r, int* res, int n) {
    if (n == 0) { cout << "немає\n"; return; }
    for (int i = 0; i < n; i++) {
        cout << left << setw(4) << res[i];
        printText(r[res[i] - 1]);
        cout << "\n";
    }
}

int main() {
    Record r[N];
    generate(r, N);
    cout << "записи\nномер ключ     текст\n";
    for (int i = 0; i < N; i++) {
        cout << left << setw(6) << r[i].num << setw(9) << r[i].key;
        printText(r[i]);
        cout << "\n";
    }

    HashTable ht;
    for (int i = 0; i < N; i++) hInsert(ht, &r[i]);
    cout << "\nhash table, m = " << M << "\n";
    hPrint(ht);

    Index ix;
    build(ix, r, N);
    cout << "\ninverted index\n";
    iPrint(ix);

    char k[100], w1[100], w2[100];
    cin >> k >> w1 >> w2;
    cout << "\nзавдання А: запис із ключем " << k << "\n";
    Record* f = hFind(ht, k);
    if (f) { cout << "номер: " << f->num << ", текст: "; printText(*f); cout << "\n"; }
    else cout << "немає\n";

    int res[N], n;
    cout << "\nзавдання Б: записи зі словом " << w1 << " або " << w2 << "\n";
    n = merge(ix, wordId(w1), wordId(w2), true, res);
    printList(r, res, n);
    cout << "\nзавдання В: записи зі словами " << w1 << " і " << w2 << "\n";
    n = merge(ix, wordId(w1), wordId(w2), false, res);
    printList(r, res, n);

    // перевірка генератора на 1000 числах
    const int K = 1000;
    int hit[10] = {};
    double sum = 0, sum2 = 0;
    for (int i = 0; i < K; i++) {
        double u = nextNumber() / 16384.0;
        sum += u;
        sum2 += u * u;
        hit[(int)(u * 10)]++;
    }
    double mean = sum / K, var = sum2 / K - mean * mean, chi = 0;
    for (int i = 0; i < 10; i++) {
        double e = K / 10.0; // очікувана кількість в інтервалі
        chi += (hit[i] - e) * (hit[i] - e) / e;
    }
    cout << fixed << setprecision(4);
    cout << "\nперевірка генератора (1000 чисел, u = x / 16384)\n";
    cout << "середнє: " << mean << " (очікується 0.5000)\n";
    cout << "дисперсія: " << var << " (очікується 0.0833)\n";
    cout << "інтервали:";
    for (int i = 0; i < 10; i++) cout << " " << hit[i];
    cout << "\nхі-квадрат: " << chi << " (критичне 16.919, 9 ступенів свободи)\n";
    if (chi < 16.919) cout << "генератор проходить перевірку\n";
    else cout << "генератор не проходить перевірку\n";
}
