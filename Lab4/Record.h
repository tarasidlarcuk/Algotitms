// запис і допоміжні функції виведення
#pragma once
#include <iostream>
using namespace std;

struct Record {
    int num, key; // номер і ключ (1..100)
    int x, y;     // точка (0..100)
};

long long seed = 22; // s0 = номер варіанта
int rnd(int n) {     // випадкове число від 0 до n-1
    seed = (1103515245LL * seed + 12345) % 2147483648LL;
    return (int)(n * seed / 2147483648LL);
}

// генерує n записів, точки не повторюються
void generate(Record* r, int n) {
    for (int i = 0; i < n; i++) {
        bool repeat;
        do {
            r[i].x = rnd(101);
            r[i].y = rnd(101);
            repeat = false;
            for (int j = 0; j < i; j++)
                if (r[j].x == r[i].x && r[j].y == r[i].y) repeat = true;
        } while (repeat);
        r[i].num = i + 1;
        r[i].key = 1 + rnd(100);
    }
}

// стовпчик шириною w символів (букви в utf-8 займають по 2 байти)
void col(const char* s, int w = 8) {
    int n = 0;
    for (const char* p = s; *p; p++)
        if ((*p & 0xC0) != 0x80) n++;
    cout << s;
    for (; n < w; n++) cout << ' ';
}
void col(int x, int w = 8) {
    int n = x <= 0 ? 1 : 0;
    for (int y = x; y != 0; y /= 10) n++;
    cout << x;
    for (; n < w; n++) cout << ' ';
}
void printRecord(const Record& r) {
    col(r.num); col(r.key);
    cout << "(" << r.x << ", " << r.y << ")\n";
}
