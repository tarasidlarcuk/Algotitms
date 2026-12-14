// Самостійна робота 1, варіант 22
#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <cmath>
using namespace std;

long long cmpCount, moveCount, seed = 22; // s0 = номер варіанта
bool gt(int a, int b) { cmpCount++; return a > b; }
void shellSort(vector<int>& a) {
    for (int gap = a.size() / 2; gap > 0; gap /= 2)
        for (int i = gap; i < (int)a.size(); i++) {
            int key = a[i], j = i - gap;
            for (; j >= 0 && gt(a[j], key); j -= gap) { a[j + gap] = a[j]; moveCount++; }
            if (j + gap != i) { a[j + gap] = key; moveCount++; }
        }
}
void mergeRec(vector<int>& a, vector<int>& t, int l, int r) {
    if (l >= r) return;
    int m = (l + r) / 2, i = l, j = m + 1;
    mergeRec(a, t, l, m); mergeRec(a, t, m + 1, r);
    for (int k = l; k <= r; k++) t[k] = a[k];
    for (int k = l; k <= r; k++, moveCount++)
        a[k] = (i > m || (j <= r && gt(t[i], t[j]))) ? t[j++] : t[i++];
}
void mergeSort(vector<int>& a) { vector<int> t(a); mergeRec(a, t, 0, (int)a.size() - 1); }
void cocktailSort(vector<int>& a) {
    for (int l = 0, r = a.size() - 1, sw = 1; sw && l < r; l++, r--) {
        sw = 0;
        for (int i = l; i < r; i++)
            if (gt(a[i], a[i + 1])) { swap(a[i], a[i + 1]); moveCount += 2; sw = 1; }
        for (int i = r - 1; sw && i > l; i--)
            if (gt(a[i - 1], a[i])) { swap(a[i - 1], a[i]); moveCount += 2; }
    }
}
void run(string name, void (*f)(vector<int>&), vector<int> arr[3][3]) {
    string ord[3] = {"випадковий    ", "зростання     ", "спадання      "};
    long long rnd[3];
    cout << name << "\nn       порядок       порівняння  пересування\n";
    for (int t = 0; t < 3; t++)
        for (int k = 0; k < 3; k++) {
            vector<int> a = arr[t][k];
            cmpCount = moveCount = 0; f(a);
            if (k == 0) rnd[t] = cmpCount;
            cout << left << setw(8) << a.size() << ord[k];
            cout << setw(12) << cmpCount << moveCount << "\n";
        }
    if (rnd[1] == 0) { cout << "порівнянь немає\n"; return; }
    double r = (double)rnd[2] / rnd[1];
    string g = "n²";
    if (abs(r - 10) <= abs(r - 13.3)) g = "n";
    else if (abs(r - 13.3) < abs(r - 100)) g = "n log₂ n";
    cout << "відношення порівнянь 10000 / 1000: " << fixed << setprecision(1) << r;
    cout << "\norder of growth порівнянь: " << g << "\n\n";
}
int main() {
    vector<int> arr[3][3]; // [розмір][випадковий, зростання, спадання]
    for (int t = 0, n = 100; t < 3; t++, n *= 10) {
        for (int i = 0; i < n; i++) {
            seed = (1103515245LL * seed + 12345) % 2147483648LL;
            arr[t][0].push_back(10000LL * seed / 2147483648LL);
        }
        arr[t][1] = arr[t][0]; mergeSort(arr[t][1]);
        arr[t][2] = vector<int>(arr[t][1].rbegin(), arr[t][1].rend());
    }
    run("Shell sort", shellSort, arr);
    run("merge sort", mergeSort, arr);
    run("cocktail shaker sort", cocktailSort, arr);
}
