// left-leaning red-black tree
#pragma once
#include "Utils.h"

bool isRed(Node* h) { return h && h->red; }
void flip(Node* h) {
    h->red = !h->red;
    h->left->red = !h->left->red;
    h->right->red = !h->right->red;
}
Node* fixUp(Node* h) {
    if (isRed(h->right) && !isRed(h->left)) h = rotL(h);
    if (isRed(h->left) && isRed(h->left->left)) h = rotR(h);
    if (isRed(h->left) && isRed(h->right)) flip(h);
    return h;
}

bool rbSearch(Node* h, int key) {
    while (h) {
        if (key == h->key) return true;
        h = key < h->key ? h->left : h->right;
    }
    return false;
}

Node* rbIns(Node* h, int key) {
    if (!h) return new Node(key);
    if (key < h->key) h->left = rbIns(h->left, key);
    else if (key > h->key) h->right = rbIns(h->right, key);
    return fixUp(h);
}
void rbInsert(Node*& root, int key) {
    root = rbIns(root, key);
    root->red = false;
}

Node* moveRedLeft(Node* h) {
    flip(h);
    if (isRed(h->right->left)) {
        h->right = rotR(h->right);
        h = rotL(h);
        flip(h);
    }
    return h;
}
Node* moveRedRight(Node* h) {
    flip(h);
    if (isRed(h->left->left)) {
        h = rotR(h);
        flip(h);
    }
    return h;
}
Node* deleteMin(Node* h) {
    if (!h->left) { delete h; return nullptr; }
    if (!isRed(h->left) && !isRed(h->left->left)) h = moveRedLeft(h);
    h->left = deleteMin(h->left);
    return fixUp(h);
}
Node* rbDel(Node* h, int key) {
    if (key < h->key) {
        if (!isRed(h->left) && !isRed(h->left->left)) h = moveRedLeft(h);
        h->left = rbDel(h->left, key);
    } else {
        if (isRed(h->left)) h = rotR(h);
        if (key == h->key && !h->right) { delete h; return nullptr; }
        if (!isRed(h->right) && !isRed(h->right->left)) h = moveRedRight(h);
        if (key == h->key) {
            Node* m = h->right;
            while (m->left) m = m->left;
            h->key = m->key; // ставимо наступника і видаляємо його
            h->right = deleteMin(h->right);
        } else h->right = rbDel(h->right, key);
    }
    return fixUp(h);
}
void rbRemove(Node*& root, int key) {
    if (!rbSearch(root, key)) return;
    if (!isRed(root->left) && !isRed(root->right)) root->red = true;
    root = rbDel(root, key);
    if (root) root->red = false;
}
