#pragma once
// 位图

#include "defs.h"

class Bitmap {
private:
    char* _M;
    Rank _N;
    void init(Rank n) {
        _M = new char[_N = (n + 7) / 8];
        for (Rank i = 0; i < _N; i++) _M[i] = 0;
    }
public:
    Bitmap(Rank n = 8) { init(n); }
    ~Bitmap() { delete[] _M; }
    void set(Rank k) { _M[k >> 3] |= (0x80 >> (k & 0x07)); }
    void clear(Rank k) { _M[k >> 3] &= ~(0x80 >> (k & 0x07)); }
    bool test(Rank k) const { return _M[k >> 3] & (0x80 >> (k & 0x07)); }
    Rank size() const { return _N * 8; }
    void reset() { for (Rank i = 0; i < _N; i++) _M[i] = 0; }
    char* bits() { return _M; }
};
