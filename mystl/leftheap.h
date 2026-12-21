#pragma once
// 左式堆（优先级堆）

#include "defs.h"
#include "bintree.h"

template <typename T>

class PQ_LeftHeap {
protected:
    BinNode<T>* _root;
    int _size;
    int npl(BinNode<T>* x) { return x ? x->npl : 0; }
    BinNode<T>* merge(BinNode<T>* a, BinNode<T>* b) {
        if (!a) return b;
        if (!b) return a;
        if (a->data < b->data) {
            BinNode<T>* t = a; a = b; b = t;
        }
        a->rc = merge(a->rc, b);
        if (a->lc) a->lc->parent = a;
        if (a->rc) a->rc->parent = a;
        if (npl(a->lc) < npl(a->rc)) {
            BinNode<T>* t = a->lc; a->lc = a->rc; a->rc = t;
        }
        a->npl = npl(a->rc) + 1;
        return a;
    }
public:
    PQ_LeftHeap() { _root = 0; _size = 0; }
    bool empty() { return _root == 0; }
    int size() { return _size; }
    T getMax() { return _root->data; }
    void insert(T e) {
        BinNode<T>* x = new BinNode<T>(e);
        x->lc = 0; x->rc = 0; x->npl = 1;
        _root = merge(_root, x);
        _size++;
    }
    T delMax() {
        T e = _root->data;
        BinNode<T>* l = _root->lc;
        BinNode<T>* r = _root->rc;
        delete _root;
        if (l) l->parent = 0;
        if (r) r->parent = 0;
        _root = merge(l, r);
        _size--;
        return e;
    }
    void mergeWith(PQ_LeftHeap<T>& other) {
        _root = merge(_root, other._root);
        _size += other._size;
        other._root = 0;
        other._size = 0;
    }
};
