#pragma once
// AVL 树

#include "bst.h"

template <typename T>

class AVL : public BST<T> {
protected:
    void rebalanceInsert(BinNode<T>* z) {
        BinNode<T>* cur = z;
        while (cur) {
            this->refreshHeight(cur);
            int bal = this->stature(cur->lc) - this->stature(cur->rc);
            if (bal > 1) {
                if (this->stature(cur->lc->lc) >= this->stature(cur->lc->rc))
                    cur = this->rotateRight(cur);
                else {
                    this->rotateLeft(cur->lc);
                    cur = this->rotateRight(cur);
                }
                cur = cur->parent;
                continue;
            } else if (bal < -1) {
                if (this->stature(cur->rc->rc) >= this->stature(cur->rc->lc))
                    cur = this->rotateLeft(cur);
                else {
                    this->rotateRight(cur->rc);
                    cur = this->rotateLeft(cur);
                }
                cur = cur->parent;
                continue;
            }
            cur = cur->parent;
        }
    }
    void rebalanceRemove(BinNode<T>* start) {
        BinNode<T>* cur = start;
        while (cur) {
            this->refreshHeight(cur);
            int bal = this->stature(cur->lc) - this->stature(cur->rc);
            if (bal > 1) {
                if (this->stature(cur->lc->lc) >= this->stature(cur->lc->rc))
                    cur = this->rotateRight(cur);
                else {
                    this->rotateLeft(cur->lc);
                    cur = this->rotateRight(cur);
                }
            } else if (bal < -1) {
                if (this->stature(cur->rc->rc) >= this->stature(cur->rc->lc))
                    cur = this->rotateLeft(cur);
                else {
                    this->rotateRight(cur->rc);
                    cur = this->rotateLeft(cur);
                }
            } else {
                cur = cur->parent;
            }
        }
    }
public:
    BinNode<T>* insert(T const& e) {
        BinNode<T>* x = BST<T>::insert(e);
        rebalanceInsert(x);
        return x;
    }
    bool remove(T const& e) {
        bool ok = BST<T>::remove(e);
        if (ok) rebalanceRemove(this->_hot);
        return ok;
    }
};
