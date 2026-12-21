#pragma once
// 散列表

#include "defs.h"
#include <string>

inline int myHash(int k) {
    int h = (k < 0) ? -k : k;
    return h;
}

inline int myHash(const std::string& s) {
    unsigned int h = 0;
    for (size_t i = 0; i < s.size(); i++) h = h * 131 + (unsigned char)s[i];
    return (int)(h & 0x7fffffff);
}

template <typename K, typename V>

class Hashtable {
private:

    struct Node {
        K key;
        V value;
        Node* next;
    };
    Node** _bucket;
    int _M;
    int _size;
    bool isPrime(int n) {
        if (n < 2) return false;
        for (int i = 2; i * i <= n; i++) if (n % i == 0) return false;
        return true;
    }
    int nextPrime(int n) {
        while (!isPrime(n)) n++;
        return n;
    }
    void rehash() {
        int oldM = _M;
        Node** old = _bucket;
        _M = nextPrime(_M * 2);
        _bucket = new Node*[_M];
        for (int i = 0; i < _M; i++) _bucket[i] = 0;
        for (int i = 0; i < oldM; i++) {
            Node* p = old[i];
            while (p) {
                Node* nx = p->next;
                int h = myHash(p->key) % _M;
                p->next = _bucket[h];
                _bucket[h] = p;
                p = nx;
            }
        }
        delete[] old;
    }
public:
    Hashtable(int m = 97) {
        _M = nextPrime(m);
        _bucket = new Node*[_M];
        for (int i = 0; i < _M; i++) _bucket[i] = 0;
        _size = 0;
    }
    ~Hashtable() {
        for (int i = 0; i < _M; i++) {
            Node* p = _bucket[i];
            while (p) { Node* n = p->next; delete p; p = n; }
        }
        delete[] _bucket;
    }
    V* get(K key) {
        int h = myHash(key) % _M;
        Node* p = _bucket[h];
        while (p) {
            if (p->key == key) return &p->value;
            p = p->next;
        }
        return 0;
    }
    void put(K key, V value) {
        V* old = get(key);
        if (old) { *old = value; return; }
        int h = myHash(key) % _M;
        Node* n = new Node;
        n->key = key;
        n->value = value;
        n->next = _bucket[h];
        _bucket[h] = n;
        _size++;
        if (_size > _M) rehash();
    }
    bool remove(K key) {
        int h = myHash(key) % _M;
        Node* p = _bucket[h];
        Node* prev = 0;
        while (p) {
            if (p->key == key) {
                if (prev) prev->next = p->next;
                else _bucket[h] = p->next;
                delete p;
                _size--;
                return true;
            }
            prev = p;
            p = p->next;
        }
        return false;
    }
    int size() { return _size; }
};
