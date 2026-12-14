// генератор "монета", спосіб 1, і записи
#pragma once
#include <iostream>
#include <iomanip>
using namespace std;

long long seed = 22; // s0 = номер варіанта

// один кидок монети: старший біт чергового числа послідовності
int coin() {
    seed = (1103515245LL * seed + 12345) % 2147483648LL;
    return (seed >> 30) & 1;
}
// спосіб 1: 14 кидків монети дають 14 біт числа (0..16383)
int nextNumber() {
    int x = 0;
    for (int i = 0; i < 14; i++) x = x * 2 + coin();
    return x;
}
int rnd(int n) { return nextNumber() * n / 16384; } // число від 0 до n-1

const int WORDS = 15;
const char* dict[WORDS] = {"apple", "river", "stone", "cloud", "green",
                           "light", "house", "music", "table", "water",
                           "bread", "dream", "plant", "smile", "tiger"};

struct Record {
    int num;
    char key[9];        // 3-8 малих латинських літер
    int cnt;            // кількість слів у тексті (3-6)
    int word[6];        // номери слів з dict
};

bool same(const char* a, const char* b) {
    while (*a && *a == *b) { a++; b++; }
    return *a == *b;
}

void generate(Record* r, int n) {
    for (int i = 0; i < n; i++) {
        r[i].num = i + 1;
        bool repeat;
        do { // ключі не повторюються
            int len = 3 + rnd(6);
            for (int j = 0; j < len; j++) r[i].key[j] = 'a' + rnd(26);
            r[i].key[len] = 0;
            repeat = false;
            for (int j = 0; j < i; j++)
                if (same(r[j].key, r[i].key)) repeat = true;
        } while (repeat);
        r[i].cnt = 3 + rnd(4);
        for (int j = 0; j < r[i].cnt; j++) {
            bool used;
            do { // слова в одному тексті різні
                r[i].word[j] = rnd(WORDS);
                used = false;
                for (int t = 0; t < j; t++)
                    if (r[i].word[t] == r[i].word[j]) used = true;
            } while (used);
        }
    }
}

void printText(const Record& r) {
    for (int j = 0; j < r.cnt; j++) cout << (j ? " " : "") << dict[r.word[j]];
}
