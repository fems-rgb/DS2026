#pragma once
// 二叉树

#include "defs.h"

template <typename T>

struct BinNode {
    T data;
    BinNode<T>* parent;
    BinNode<T>* lc;
    BinNode<T>* rc;
    int height;
    int npl;
    int color;
    BinNode() : parent(0), lc(0), rc(0), height(0), npl(1), color(0) {}
    BinNode(T e, BinNode<T>* p = 0, BinNode<T>* l = 0, BinNode<T>* r = 0,
            int h = 0, int n = 1)
        : data(e), parent(p), lc(l), rc(r), height(h), npl(n), color(0) {}
    int size() {
        int s = 1;
        if (lc) s += lc->size();
        if (rc) s += rc->size();
        return s;
    }
    BinNode<T>* insertAsLC(T const& e) { return lc = new BinNode<T>(e, this); }
    BinNode<T>* insertAsRC(T const& e) { return rc = new BinNode<T>(e, this); }
    BinNode<T>* succ() {
        BinNode<T>* s = this;
        if (rc) {
            s = rc;
            while (s->lc) s = s->lc;
        } else {
            while (s->parent && s->parent->rc == s) s = s->parent;
            s = s->parent;
        }
        return s;
    }
};

template <typename T>

class BinTree {
protected:
    int _size;
    BinNode<T>* _root;
    virtual int updateHeight(BinNode<T>* x) {
        int hl = x->lc ? x->lc->height : -1;
        int hr = x->rc ? x->rc->height : -1;
        x->height = 1 + (hl > hr ? hl : hr);
        return x->height;
    }
    void updateHeightAbove(BinNode<T>* x) {
        while (x) { updateHeight(x); x = x->parent; }
    }
    static void preOrder(BinNode<T>* x, void (*visit)(T&)) {
        if (!x) return;
        visit(x->data);
        preOrder(x->lc, visit);
        preOrder(x->rc, visit);
    }
    static void inOrder(BinNode<T>* x, void (*visit)(T&)) {
        if (!x) return;
        inOrder(x->lc, visit);
        visit(x->data);
        inOrder(x->rc, visit);
    }
    static void postOrder(BinNode<T>* x, void (*visit)(T&)) {
        if (!x) return;
        postOrder(x->lc, visit);
        postOrder(x->rc, visit);
        visit(x->data);
    }
    static int removeSubtree(BinNode<T>* x) {
        if (!x) return 0;
        int n = 1 + removeSubtree(x->lc) + removeSubtree(x->rc);
        delete x;
        return n;
    }
public:
    BinTree() : _size(0), _root(0) {}
    ~BinTree() { if (0 < _size) remove(_root); }
    int size() const { return _size; }
    bool empty() const { return !_root; }
    BinNode<T>* root() const { return _root; }
    BinNode<T>* insertAsRoot(T const& e) {
        _size = 1;
        return _root = new BinNode<T>(e);
    }
    BinNode<T>* insertAsLC(BinNode<T>* x, T const& e) {
        _size++; x->insertAsLC(e);
        updateHeightAbove(x);
        return x->lc;
    }
    BinNode<T>* insertAsRC(BinNode<T>* x, T const& e) {
        _size++; x->insertAsRC(e);
        updateHeightAbove(x);
        return x->rc;
    }
    int remove(BinNode<T>* x) {
        int n = removeSubtree(x);
        _size -= n;
        return n;
    }
    void travPre(void (*visit)(T&)) { preOrder(_root, visit); }
    void travIn(void (*visit)(T&)) { inOrder(_root, visit); }
    void travPost(void (*visit)(T&)) { postOrder(_root, visit); }
    void travLevel(void (*visit)(T&));
};
#include "queue.h"

template <typename T>
void BinTree<T>::travLevel(void (*visit)(T&)) {
    Queue<BinNode<T>*> Q;
    if (_root) Q.enqueue(_root);
    while (!Q.empty()) {
        BinNode<T>* x = Q.dequeue();
        visit(x->data);
        if (x->lc) Q.enqueue(x->lc);
        if (x->rc) Q.enqueue(x->rc);
    }
}
