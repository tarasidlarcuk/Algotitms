// inverted index: для кожного слова - posting list номерів записів
#pragma once
#include "Record.h"

struct Index {
    int list[WORDS][100];
    int len[WORDS] = {};
};

void build(Index& ix, Record* r, int n) {
    for (int i = 0; i < n; i++) // записи йдуть по порядку, тому списки відсортовані
        for (int j = 0; j < r[i].cnt; j++) {
            int w = r[i].word[j];
            ix.list[w][ix.len[w]++] = r[i].num;
        }
}

int wordId(const char* w) {
    for (int i = 0; i < WORDS; i++)
        if (same(dict[i], w)) return i;
    return -1;
}

void iPrint(Index& ix) {
    for (int w = 0; w < WORDS; w++) {
        cout << left << setw(8) << dict[w] << ":";
        for (int i = 0; i < ix.len[w]; i++) cout << " " << ix.list[w][i];
        cout << "\n";
    }
}

// Б (orOp = true) - злиття списків, В (orOp = false) - перетин
int merge(Index& ix, int a, int b, bool orOp, int* res) {
    int n = 0, i = 0, j = 0;
    int la = a < 0 ? 0 : ix.len[a], lb = b < 0 ? 0 : ix.len[b];
    while (i < la || j < lb) {
        int x = i < la ? ix.list[a][i] : 1000000;
        int y = j < lb ? ix.list[b][j] : 1000000;
        if (x == y) { res[n++] = x; i++; j++; }
        else if (x < y) { if (orOp) res[n++] = x; i++; }
        else { if (orOp) res[n++] = y; j++; }
    }
    return n;
}
