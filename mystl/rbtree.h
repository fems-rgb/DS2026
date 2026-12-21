#pragma once
// 红黑树

#include "bst.h"

template <typename T>

class RedBlack : public BST<T> {
protected:
    int color(BinNode<T>* x) { return x ? x->color : 0; }
    void insertFixup(BinNode<T>* z) {
        while (z->parent && color(z->parent) == 1) {
            BinNode<T>* p = z->parent;
            BinNode<T>* g = p->parent;
            if (p == g->lc) {
                BinNode<T>* y = g->rc;
                if (color(y) == 1) {
                    p->color = 0; y->color = 0; g->color = 1; z = g;
                } else {
                    if (z == p->rc) { z = p; this->rotateLeft(z); }
                    z->parent->color = 0;
                    z->parent->parent->color = 1;
                    this->rotateRight(z->parent->parent);
                }
            } else {
                BinNode<T>* y = g->lc;
                if (color(y) == 1) {
                    p->color = 0; y->color = 0; g->color = 1; z = g;
                } else {
                    if (z == p->lc) { z = p; this->rotateRight(z); }
                    z->parent->color = 0;
                    z->parent->parent->color = 1;
                    this->rotateLeft(z->parent->parent);
                }
            }
        }
        this->_root->color = 0;
    }
    BinNode<T>* minimum(BinNode<T>* x) {
        while (x->lc) x = x->lc;
        return x;
    }
    void transplant(BinNode<T>* u, BinNode<T>* v) {
        if (!u->parent) this->_root = v;
        else if (u == u->parent->lc) u->parent->lc = v;
        else u->parent->rc = v;
        if (v) v->parent = u->parent;
    }
    void removeFixup(BinNode<T>* x, BinNode<T>* xp) {
        while (x != this->_root && color(x) == 0) {
            if (x == xp->lc) {
                BinNode<T>* w = xp->rc;
                if (!w) { x = xp; xp = x->parent; continue; }
                if (color(w) == 1) { w->color = 0; xp->color = 1; this->rotateLeft(xp); w = xp->rc; }
                if (color(w->lc) == 0 && color(w->rc) == 0) {
                    w->color = 1; x = xp; xp = x->parent;
                } else {
                    if (color(w->rc) == 0) { w->lc->color = 0; w->color = 1; this->rotateRight(w); w = xp->rc; }
                    w->color = xp->color; xp->color = 0; w->rc->color = 0;
                    this->rotateLeft(xp);
                    x = this->_root; xp = 0;
                }
            } else {
                BinNode<T>* w = xp->lc;
                if (!w) { x = xp; xp = x->parent; continue; }
                if (color(w) == 1) { w->color = 0; xp->color = 1; this->rotateRight(xp); w = xp->lc; }
                if (color(w->rc) == 0 && color(w->lc) == 0) {
                    w->color = 1; x = xp; xp = x->parent;
                } else {
                    if (color(w->lc) == 0) { w->rc->color = 0; w->color = 1; this->rotateLeft(w); w = xp->lc; }
                    w->color = xp->color; xp->color = 0; w->lc->color = 0;
                    this->rotateRight(xp);
                    x = this->_root; xp = 0;
                }
            }
        }
        if (x) x->color = 0;
    }
public:
    BinNode<T>* insert(T const& e) {
        BinNode<T>* hot = 0;
        BinNode<T>*& x = this->searchIn(this->_root, e, hot);
        this->_hot = hot;
        if (x) return x;
        x = new BinNode<T>(e, this->_hot);
        x->color = 1;
        this->_size++;
        insertFixup(x);
        return x;
    }
    bool remove(T const& e) {
        BinNode<T>* z = this->search(e);
        if (!z) return false;
        BinNode<T>* y = z;
        int yColor = y->color;
        BinNode<T>* x = 0;
        BinNode<T>* xp = 0;
        if (!z->lc) {
            x = z->rc; xp = z->parent; transplant(z, z->rc);
        } else if (!z->rc) {
            x = z->lc; xp = z->parent; transplant(z, z->lc);
        } else {
            y = minimum(z->rc);
            yColor = y->color;
            x = y->rc;
            if (y->parent == z) {
                xp = y;
                if (x) x->parent = y;
            } else {
                xp = y->parent;
                transplant(y, y->rc);
                y->rc = z->rc;
                y->rc->parent = y;
            }
            transplant(z, y);
            y->lc = z->lc;
            y->lc->parent = y;
            y->color = z->color;
        }
        if (yColor == 0) removeFixup(x, xp);
        if (this->_root) this->_root->color = 0;
        delete z;
        this->_size--;
        return true;
    }
};
