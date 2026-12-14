// hash table: спрощена FNV-1a, double hashing, m = 32
#pragma once
#include "Record.h"

const int M = 32;

unsigned int fnv(const char* s) {
    unsigned int h = 2166136261u;
    for (; *s; s++) {
        h ^= (unsigned char)*s;
        h *= 16777619u;
    }
    return h;
}
int h1(const char* s) { return fnv(s) % M; }
int h2(const char* s) { return 1 + 2 * (fnv(s) / M % (M / 2)); } // непарний крок 1..31

struct HashTable {
    Record* cell[M] = {};
};

bool hInsert(HashTable& t, Record* r) {
    int a = h1(r->key), b = h2(r->key);
    for (int i = 0; i < M; i++) {
        int p = (a + i * b) % M;
        if (!t.cell[p]) { t.cell[p] = r; return true; }
        if (same(t.cell[p]->key, r->key)) return false;
    }
    return false; // таблиця повна
}

Record* hFind(HashTable& t, const char* key) {
    int a = h1(key), b = h2(key);
    for (int i = 0; i < M; i++) {
        int p = (a + i * b) % M;
        if (!t.cell[p]) return nullptr;
        if (same(t.cell[p]->key, key)) return t.cell[p];
    }
    return nullptr;
}

void hPrint(HashTable& t) {
    cout << "комірка ключ     запис  h1  h2\n";
    for (int p = 0; p < M; p++) {
        cout << left << setw(8) << p;
        if (!t.cell[p]) { cout << "-\n"; continue; }
        Record* r = t.cell[p];
        cout << setw(9) << r->key << setw(7) << r->num;
        cout << setw(4) << h1(r->key) << h2(r->key) << "\n";
    }
}
