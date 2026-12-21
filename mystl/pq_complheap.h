#pragma once
// 完全二叉堆（优先级队列）

#include "defs.h"
#include "vector.h"
#include <functional>

template <typename T, typename Compare = std::less<T> >

class PQ_ComplHeap : public Vector<T> {
protected:
    Compare _cmp;
    Rank percolateUp(Rank i) {
        while (i > 0) {
            Rank j = (i - 1) >> 1;
            if (_cmp(this->_elem[j], this->_elem[i])) {
                T tmp = this->_elem[j]; this->_elem[j] = this->_elem[i]; this->_elem[i] = tmp;
                i = j;
            } else break;
        }
        return i;
    }
    Rank percolateDown(Rank n, Rank i) {
        while (i * 2 + 1 < n) {
            Rank l = i * 2 + 1, r = i * 2 + 2, child;
            if (r < n) child = _cmp(this->_elem[l], this->_elem[r]) ? r : l;
            else child = l;
            if (_cmp(this->_elem[i], this->_elem[child])) {
                T tmp = this->_elem[i]; this->_elem[i] = this->_elem[child]; this->_elem[child] = tmp;
                i = child;
            } else break;
        }
        return i;
    }
    void heapify(Rank n) {
        for (Rank i = (n >> 1) - 1; 0 <= i; i--)
            percolateDown(n, i);
    }
public:
    PQ_ComplHeap() {}
    PQ_ComplHeap(T* A, Rank n) {
        this->copyFrom(A, 0, n);
        heapify(n);
    }
    void insert(T e) {
        Vector<T>::insert(this->_size, e);
        percolateUp(this->_size - 1);
    }
    T getMax() { return this->_elem[0]; }
    T delMax() {
        T e = this->_elem[0];
        this->_elem[0] = this->_elem[this->_size - 1];
        this->_size--;
        if (0 < this->_size) percolateDown(this->_size, 0);
        return e;
    }
    bool empty() { return this->_size == 0; }
    Rank size() { return this->_size; }
};
