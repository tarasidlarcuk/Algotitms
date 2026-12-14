// Самостійна робота 2, варіант 22 - singly linked list
#include <iostream>
using namespace std;

struct Node { int data; Node* next; };
int steps = 0; // переходи за покажчиком

void pushHead(Node*& head, int x) { head = new Node{x, head}; }
void pushTail(Node*& head, int x) {
    if (!head) { head = new Node{x, nullptr}; return; }
    Node* p = head;
    while (p->next) p = p->next;
    p->next = new Node{x, nullptr};
}
bool isEmpty(Node* head) { return head == nullptr; }
void print(Node* head) {
    cout << "L:";
    for (Node* p = head; p; p = p->next) cout << " " << p->data;
    cout << "\n";
}
void freeList(Node*& head) {
    while (head) { Node* t = head; head = head->next; delete t; }
}

// А: вставити E у впорядкований за зростанням список
void taskA(Node*& head, int e) {
    Node *prev = nullptr, *cur = head;
    while (cur && cur->data <= e) { prev = cur; cur = cur->next; steps++; }
    if (prev) prev->next = new Node{e, cur};
    else pushHead(head, e);
}
// Б: видалити перший від'ємний елемент
void taskB(Node*& head) {
    Node *prev = nullptr, *cur = head;
    while (cur && cur->data >= 0) { prev = cur; cur = cur->next; steps++; }
    if (!cur) return;
    if (prev) prev->next = cur->next;
    else head = cur->next;
    delete cur;
}
// В: rotate на k позицій - перші k вузлів переносимо в tail
void taskC(Node*& head, int k) {
    if (isEmpty(head)) return;
    Node *tail = head, *p = head;
    int n = 1;
    while (tail->next) { tail = tail->next; n++; steps++; }
    k %= n;
    if (k <= 0) return;
    for (int i = 1; i < k; i++) { p = p->next; steps++; }
    tail->next = head;
    head = p->next;
    p->next = nullptr;
}

void show(Node* head, const char* name) {
    int n = 0;
    for (Node* p = head; p; p = p->next) n++;
    cout << name << "  результат: немає\n   ";
    print(head);
    cout << "   довжина: " << n << "\n";
}

int main() {
    Node* L = nullptr;
    int n, x, e, k, s[3];
    cin >> n;
    for (int i = 0; i < n; i++) { cin >> x; pushTail(L, x); }
    cin >> e >> k;
    print(L);
    steps = 0; taskA(L, e); s[0] = steps; show(L, "А");
    steps = 0; taskB(L);    s[1] = steps; show(L, "Б");
    steps = 0; taskC(L, k); s[2] = steps; show(L, "В");
    cout << "завдання  переходи\n";
    cout << "А         " << s[0] << "\nБ         " << s[1];
    cout << "\nВ         " << s[2] << "\n";
    freeList(L);
}
