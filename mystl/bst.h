#pragma once
// 二叉搜索树

#include "defs.h"
#include "bintree.h"

template <typename T>

class BST : public BinTree<T> {
protected:
    BinNode<T>* _hot;
    int stature(BinNode<T>* x) { return x ? x->height : -1; }
    void refreshHeight(BinNode<T>* x) {
        int a = stature(x->lc), b = stature(x->rc);
        x->height = (a > b ? a : b) + 1;
    }
    void replaceChild(BinNode<T>* p, BinNode<T>* oldc, BinNode<T>* newc) {
        if (!p) this->_root = newc;
        else if (p->lc == oldc) p->lc = newc;
        else p->rc = newc;
        if (newc) newc->parent = p;
    }
    BinNode<T>* rotateRight(BinNode<T>* x) {
        BinNode<T>* y = x->lc;
        BinNode<T>* p = x->parent;
        x->lc = y->rc;
        if (y->rc) y->rc->parent = x;
        y->rc = x;
        x->parent = y;
        replaceChild(p, x, y);
        refreshHeight(x);
        refreshHeight(y);
        return y;
    }
    BinNode<T>* rotateLeft(BinNode<T>* x) {
        BinNode<T>* y = x->rc;
        BinNode<T>* p = x->parent;
        x->rc = y->lc;
        if (y->lc) y->lc->parent = x;
        y->lc = x;
        x->parent = y;
        replaceChild(p, x, y);
        refreshHeight(x);
        refreshHeight(y);
        return y;
    }
    BinNode<T>*& searchIn(BinNode<T>*& v, T const& e, BinNode<T>*& hot) {
        if (!v || e == v->data) return v;
        hot = v;
        if (e < v->data) return searchIn(v->lc, e, hot);
        return searchIn(v->rc, e, hot);
    }
    static BinNode<T>* removeAt(BinNode<T>*& x, BinNode<T>*& hot) {
        BinNode<T>* w = x;
        BinNode<T>* s = 0;
        if (!x->lc) {
            s = x = x->rc;
        } else if (!x->rc) {
            s = x = x->lc;
        } else {
            w = w->succ();
            T tmp = x->data; x->data = w->data; w->data = tmp;
            BinNode<T>* u = w->parent;
            BinNode<T>* rep = w->rc;
            if (u == x) u->rc = rep; else u->lc = rep;
            s = rep;
        }
        hot = w->parent;
        if (s) s->parent = hot;
        delete w;
        return s;
    }
public:
    BST() { _hot = 0; }
    virtual ~BST() {}
    virtual BinNode<T>* search(T const& e) {
        BinNode<T>* hot = 0;
        BinNode<T>*& v = searchIn(this->_root, e, hot);
        _hot = hot;
        return v;
    }
    virtual BinNode<T>* insert(T const& e) {
        BinNode<T>* hot = 0;
        BinNode<T>*& x = searchIn(this->_root, e, hot);
        _hot = hot;
        if (x) return x;
        x = new BinNode<T>(e, _hot);
        this->_size++;
        this->updateHeightAbove(x);
        return x;
    }
    virtual bool remove(T const& e) {
        BinNode<T>* hot = 0;
        BinNode<T>*& x = searchIn(this->_root, e, hot);
        _hot = hot;
        if (!x) return false;
        removeAt(x, _hot);
        this->_size--;
        this->updateHeightAbove(_hot);
        return true;
    }
};
