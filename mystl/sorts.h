#pragma once
// 排序算法（希尔/快速/归并/堆/插入）

#include "defs.h"
#include "vector.h"
#include <cstdlib>

struct SortStat {
    long long cmp;
    long long move;
    SortStat() { cmp = 0; move = 0; }
    void reset() { cmp = 0; move = 0; }
};
static SortStat g_stat;

template <typename T, typename Cmp>
void insertionSort(Vector<T>& v, Rank lo, Rank hi, Cmp cmp) {
    int i, j;
    for (i = lo + 1; i < hi; i++) {
        T e = v[i];
        g_stat.move = g_stat.move + 1;
        j = i;
        while (j > lo) {
            g_stat.cmp = g_stat.cmp + 1;
            if (cmp(e, v[j - 1])) {
                v[j] = v[j - 1];
                g_stat.move = g_stat.move + 1;
                j = j - 1;
            } else {
                break;
            }
        }
        v[j] = e;
        g_stat.move = g_stat.move + 1;
    }
}

template <typename T, typename Cmp>
void shellInsert(Vector<T>& v, Rank lo, Rank hi, Rank gap, Cmp cmp) {
    int i, j;
    for (i = lo + gap; i < hi; i++) {
        T e = v[i];
        g_stat.move = g_stat.move + 1;
        j = i;
        while (j - gap >= lo) {
            g_stat.cmp = g_stat.cmp + 1;
            if (cmp(e, v[j - gap])) {
                v[j] = v[j - gap];
                g_stat.move = g_stat.move + 1;
                j = j - gap;
            } else {
                break;
            }
        }
        v[j] = e;
        g_stat.move = g_stat.move + 1;
    }
}

inline Rank shellMaxGap(Rank n) {
    Rank d = 1;
    while ((d * 2 + 1) < n) d = d * 2 + 1;
    return d;
}

template <typename T, typename Cmp>
void shellSort(Vector<T>& v, Rank lo, Rank hi, Cmp cmp) {
    int n = hi - lo;
    if (n < 2) return;
    Rank gap;
    for (gap = shellMaxGap(n); gap > 0; gap = (gap - 1) / 2) {
        shellInsert(v, lo, hi, gap, cmp);
    }
}

template <typename T, typename Cmp>
Rank partition(Vector<T>& v, Rank lo, Rank hi, Cmp cmp) {
    T pivot = v[lo + rand() % (hi - lo)];
    Rank i = lo - 1;
    Rank j = hi;
    while (true) {
        do { i = i + 1; g_stat.cmp = g_stat.cmp + 1; } while (cmp(v[i], pivot));
        do { j = j - 1; g_stat.cmp = g_stat.cmp + 1; } while (cmp(pivot, v[j]));
        if (i >= j) return j;
        T t = v[i]; v[i] = v[j]; v[j] = t;
        g_stat.move = g_stat.move + 3;
    }
}

template <typename T, typename Cmp>
void quickSort(Vector<T>& v, Rank lo, Rank hi, Cmp cmp) {
    if (hi - lo < 2) return;
    Rank p = partition(v, lo, hi, cmp);
    quickSort(v, lo, p + 1, cmp);
    quickSort(v, p + 1, hi, cmp);
}

template <typename T, typename Cmp>
void merge(Vector<T>& v, Rank lo, Rank mi, Rank hi, Cmp cmp) {
    int lenA = mi - lo;
    int lenB = hi - mi;
    T* B = new T[lenA];
    int i;
    for (i = 0; i < lenA; i++) B[i] = v[lo + i];
    int a = 0, b = 0, k = lo;
    while (a < lenA && b < lenB) {
        g_stat.cmp = g_stat.cmp + 1;
        if (cmp(B[a], v[mi + b])) {
            v[k] = B[a]; a = a + 1;
        } else {
            v[k] = v[mi + b]; b = b + 1;
        }
        g_stat.move = g_stat.move + 1;
        k = k + 1;
    }
    while (a < lenA) { v[k] = B[a]; a = a + 1; k = k + 1; g_stat.move = g_stat.move + 1; }
    delete[] B;
}

template <typename T, typename Cmp>
void mergeSort(Vector<T>& v, Rank lo, Rank hi, Cmp cmp) {
    if (hi - lo < 2) return;
    Rank mi = (lo + hi) / 2;
    mergeSort(v, lo, mi, cmp);
    mergeSort(v, mi, hi, cmp);
    merge(v, lo, mi, hi, cmp);
}

template <typename T, typename Cmp>
void siftDown(Vector<T>& v, Rank lo, int i, int n, Cmp cmp) {
    while (i * 2 + 1 < n) {
        int l = i * 2 + 1;
        int r = i * 2 + 2;
        int big = i;
        g_stat.cmp = g_stat.cmp + 1;
        if (cmp(v[lo + big], v[lo + l])) big = l;
        if (r < n) {
            g_stat.cmp = g_stat.cmp + 1;
            if (cmp(v[lo + big], v[lo + r])) big = r;
        }
        if (big == i) break;
        T t = v[lo + i]; v[lo + i] = v[lo + big]; v[lo + big] = t;
        g_stat.move = g_stat.move + 3;
        i = big;
    }
}

template <typename T, typename Cmp>
void heapSort(Vector<T>& v, Rank lo, Rank hi, Cmp cmp) {
    int n = hi - lo;
    int i;
    for (i = n / 2 - 1; i >= 0; i--) siftDown(v, lo, i, n, cmp);
    int m;
    for (m = n - 1; m > 0; m--) {
        T t = v[lo]; v[lo] = v[lo + m]; v[lo + m] = t;
        g_stat.move = g_stat.move + 3;
        siftDown(v, lo, 0, m, cmp);
    }
}
