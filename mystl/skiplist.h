#pragma once
// 跳表

#include "defs.h"
#include <cstdlib>

template <typename T>

class Skiplist {
private:

    struct Node {
        T data;
        Node** next;
        Node(T d, int level) {
            data = d;
            next = new Node*[level + 1];
            for (int i = 0; i <= level; i++) next[i] = 0;
        }
    };
    Node* _head;
    int _level;
    int _size;
    int randomLevel() {
        int lv = 0;
        while (lv < 15 && (rand() % 2) == 1) lv++;
        return lv;
    }
public:
    Skiplist() {
        _level = 0;
        _size = 0;
        _head = new Node(T(), 15);
    }
    ~Skiplist() {
        Node* p = _head;
        while (p) {
            Node* n = p->next[0];
            delete[] p->next;
            delete p;
            p = n;
        }
    }
    bool get(T key) {
        Node* x = _head;
        for (int i = _level; i >= 0; i--)
            while (x->next[i] && x->next[i]->data < key) x = x->next[i];
        x = x->next[0];
        return (x && x->data == key);
    }
    void put(T key) {
        Node* update[16];
        Node* x = _head;
        for (int i = _level; i >= 0; i--) {
            while (x->next[i] && x->next[i]->data < key) x = x->next[i];
            update[i] = x;
        }
        x = x->next[0];
        if (x && x->data == key) return;
        int lv = randomLevel();
        if (lv > _level) {
            for (int i = _level + 1; i <= lv; i++) update[i] = _head;
            _level = lv;
        }
        Node* n = new Node(key, lv);
        for (int i = 0; i <= lv; i++) {
            n->next[i] = update[i]->next[i];
            update[i]->next[i] = n;
        }
        _size++;
    }
    bool remove(T key) {
        Node* update[16];
        Node* x = _head;
        for (int i = _level; i >= 0; i--) {
            while (x->next[i] && x->next[i]->data < key) x = x->next[i];
            update[i] = x;
        }
        x = x->next[0];
        if (!x || x->data != key) return false;
        for (int i = 0; i <= _level; i++)
            if (update[i]->next[i] == x) update[i]->next[i] = x->next[i];
        delete[] x->next;
        delete x;
        _size--;
        while (_level > 0 && !_head->next[_level]) _level--;
        return true;
    }
    int size() { return _size; }
};
