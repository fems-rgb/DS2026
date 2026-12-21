#pragma once
// B 树

#include "defs.h"
#include "vector.h"

template <typename T>

class BTree {
private:

    struct Node {
        Vector<T> keys;
        Vector<Node*> child;
        bool leaf;
        Node(bool isLeaf) { leaf = isLeaf; }
    };
    Node* _root;
    int _t;
    bool searchIn(Node* x, T const& k) {
        int i = 0;
        while (i < x->keys.size() && k > x->keys[i]) i++;
        if (i < x->keys.size() && x->keys[i] == k) return true;
        if (x->leaf) return false;
        return searchIn(x->child[i], k);
    }
    void splitChild(Node* x, int i) {
        Node* y = x->child[i];
        Node* z = new Node(y->leaf);
        int j;
        for (j = _t; j < y->keys.size(); j++) z->keys.push_back(y->keys[j]);
        if (!y->leaf) {
            for (j = _t; j < y->child.size(); j++) z->child.push_back(y->child[j]);
        }
        T upKey = y->keys[_t - 1];
        while (y->keys.size() > _t - 1) y->keys.remove(y->keys.size() - 1);
        if (!y->leaf) {
            while (y->child.size() > _t) y->child.remove(y->child.size() - 1);
        }
        x->child.insert(i + 1, z);
        x->keys.insert(i, upKey);
    }
    void insertNonFull(Node* x, T const& k) {
        int i = x->keys.size() - 1;
        if (x->leaf) {
            int pos = 0;
            while (pos < x->keys.size() && k > x->keys[pos]) pos++;
            x->keys.insert(pos, k);
        } else {
            while (i >= 0 && k < x->keys[i]) i--;
            i++;
            if (x->child[i]->keys.size() == 2 * _t - 1) {
                splitChild(x, i);
                if (k > x->keys[i]) i++;
            }
            insertNonFull(x->child[i], k);
        }
    }
public:
    BTree(int t = 3) {
        _t = t;
        _root = new Node(true);
    }
    bool search(T const& k) { return searchIn(_root, k); }
    void insert(T const& k) {
        if (_root->keys.size() == 2 * _t - 1) {
            Node* s = new Node(false);
            s->child.push_back(_root);
            splitChild(s, 0);
            _root = s;
        }
        insertNonFull(_root, k);
    }
};
