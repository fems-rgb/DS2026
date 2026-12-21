#pragma once
// 列表（双向链表）

#include "defs.h"

template <typename T>

struct ListNode {
    T data;
    ListNode<T>* pred;
    ListNode<T>* succ;
    ListNode() : pred(0), succ(0) {}
    ListNode(T e, ListNode<T>* p = 0, ListNode<T>* s = 0) : data(e), pred(p), succ(s) {}
    ListNode<T>* insertAsPred(T const& e);
    ListNode<T>* insertAsSucc(T const& e);
};

template <typename T>
ListNode<T>* ListNode<T>::insertAsPred(T const& e) {
    ListNode<T>* x = new ListNode<T>(e, pred, this);
    pred->succ = x;
    pred = x;
    return x;
}

template <typename T>
ListNode<T>* ListNode<T>::insertAsSucc(T const& e) {
    ListNode<T>* x = new ListNode<T>(e, this, succ);
    succ->pred = x;
    succ = x;
    return x;
}

#define Posi(T) ListNode<T>*

template <typename T>

class List {
private:
    int _size;
    ListNode<T>* _header;
    ListNode<T>* _trailer;
protected:
    void init();
    int clear();
    void copyNodes(ListNode<T>* p, int n);
public:
    List() { init(); }
    List(List<T> const& L) { copyNodes(L.first(), L.size()); }
    ~List() { clear(); delete _header; delete _trailer; }
    Rank size() const { return _size; }
    bool empty() const { return _size <= 0; }
    T& operator[](Rank r) const;
    Posi(T) first() const { return _header->succ; }
    Posi(T) last() const { return _trailer->pred; }
    bool valid(Posi(T) p) const { return p && (p != _trailer) && (p != _header); }
    Posi(T) insertAsFirst(T const& e) { _size++; return _header->insertAsSucc(e); }
    Posi(T) insertAsLast(T const& e) { _size++; return _trailer->insertAsPred(e); }
    Posi(T) insertBefore(Posi(T) p, T const& e) { _size++; return p->insertAsPred(e); }
    Posi(T) insertAfter(Posi(T) p, T const& e) { _size++; return p->insertAsSucc(e); }
    T remove(Posi(T) p);
    void traverse(void (*visit)(T&));
    Posi(T) find(T const& e, int n, Posi(T) p) const;
    Posi(T) search(T const& e, int n, Posi(T) p) const;
};

template <typename T>
void List<T>::init() {
    _header = new ListNode<T>;
    _trailer = new ListNode<T>;
    _header->succ = _trailer;
    _header->pred = 0;
    _trailer->pred = _header;
    _trailer->succ = 0;
    _size = 0;
}

template <typename T>
int List<T>::clear() {
    int oldSize = _size;
    while (_size > 0)
        remove(_header->succ);
    return oldSize;
}

template <typename T>
void List<T>::copyNodes(ListNode<T>* p, int n) {
    init();
    while (n-- > 0) {
        insertAsLast(p->data);
        p = p->succ;
    }
}

template <typename T>
T& List<T>::operator[](Rank r) const {
    ListNode<T>* p = first();
    while (0 < r--) p = p->succ;
    return p->data;
}

template <typename T>
T List<T>::remove(ListNode<T>* p) {
    T e = p->data;
    p->pred->succ = p->succ;
    p->succ->pred = p->pred;
    delete p;
    _size--;
    return e;
}

template <typename T>
void List<T>::traverse(void (*visit)(T&)) {
    for (ListNode<T>* p = _header->succ; p != _trailer; p = p->succ)
        visit(p->data);
}

template <typename T>
ListNode<T>* List<T>::find(T const& e, int n, ListNode<T>* p) const {
    while (0 < n--)
        if (e == (p = p->pred)->data) return p;
    return 0;
}

template <typename T>
ListNode<T>* List<T>::search(T const& e, int n, ListNode<T>* p) const {
    while (0 <= n--)
        if (((p = p->pred)->data) <= e) break;
    return p;
}
