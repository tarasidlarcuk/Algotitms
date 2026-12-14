// splay tree
#pragma once
#include "Utils.h"

// піднімає вузол з ключем key (або останній на шляху) в корінь
Node* splay(Node* t, int key) {
    if (!t || t->key == key) return t;
    if (key < t->key) {
        if (!t->left) return t;
        if (key < t->left->key) {          // zig-zig
            t->left->left = splay(t->left->left, key);
            t = rotR(t);
        } else if (key > t->left->key) {   // zig-zag
            t->left->right = splay(t->left->right, key);
            if (t->left->right) t->left = rotL(t->left);
        }
        return t->left ? rotR(t) : t;
    } else {
        if (!t->right) return t;
        if (key > t->right->key) {
            t->right->right = splay(t->right->right, key);
            t = rotL(t);
        } else if (key < t->right->key) {
            t->right->left = splay(t->right->left, key);
            if (t->right->left) t->right = rotR(t->right);
        }
        return t->right ? rotL(t) : t;
    }
}

bool splaySearch(Node*& t, int key) {
    t = splay(t, key);
    return t && t->key == key;
}

void splayInsert(Node*& t, int key) {
    if (!t) { t = new Node(key); return; }
    t = splay(t, key);
    if (t->key == key) return; // повторно не вставляємо
    Node* n = new Node(key);
    if (key < t->key) { n->right = t; n->left = t->left; t->left = nullptr; }
    else { n->left = t; n->right = t->right; t->right = nullptr; }
    t = n;
}

void splayRemove(Node*& t, int key) {
    if (!splaySearch(t, key)) return;
    Node* tmp;
    if (!t->left) tmp = t->right;
    else {
        tmp = splay(t->left, key); // найбільший у лівому піддереві стає коренем
        tmp->right = t->right;
    }
    delete t;
    t = tmp;
}
