#pragma once
// 伸展树

#include "bst.h"

template <typename T>

class Splay : public BST<T> {
protected:
    void doSplay(BinNode<T>* v) {
        while (v && v->parent) {
            BinNode<T>* p = v->parent;
            BinNode<T>* g = p->parent;
            if (!g) {
                if (p->lc == v) this->rotateRight(p);
                else this->rotateLeft(p);
            } else if ((g->lc == p) == (p->lc == v)) {
                if (p->lc == v) {
                    this->rotateRight(g);
                    this->rotateRight(p);
                } else {
                    this->rotateLeft(g);
                    this->rotateLeft(p);
                }
            } else {
                if (p->rc == v) {
                    this->rotateLeft(p);
                    this->rotateRight(g);
                } else {
                    this->rotateRight(p);
                    this->rotateLeft(g);
                }
            }
        }
    }
public:
    BinNode<T>* search(T const& e) {
        BinNode<T>* x = BST<T>::search(e);
        doSplay(x ? x : this->_hot);
        return x;
    }
    BinNode<T>* insert(T const& e) {
        BinNode<T>* x = BST<T>::insert(e);
        doSplay(x);
        return x;
    }
    bool remove(T const& e) {
        bool ok = BST<T>::remove(e);
        if (ok) {
            if (this->_hot) doSplay(this->_hot);
            else if (this->_root) doSplay(this->_root);
        }
        return ok;
    }
};
