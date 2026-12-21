#pragma once
// 图的邻接矩阵实现（BFS、Dijkstra）

#include "defs.h"
#include "vector.h"
#include "queue.h"

template <typename V>

class GraphMatrix {
private:
    int _n;
    V* _vex;
    int** _w;
public:
    GraphMatrix(int n) : _n(n) {
        _vex = new V[n];
        _w = new int*[n];
        for (int i = 0; i < n; i++) {
            _w[i] = new int[n];
            for (int j = 0; j < n; j++)
                _w[i][j] = (i == j) ? 0 : DS_INFINITY;
        }
    }
    ~GraphMatrix() {
        for (int i = 0; i < n(); i++) delete[] _w[i];
        delete[] _w;
        delete[] _vex;
    }
    int n() const { return _n; }
    void setVertex(int i, V name) { _vex[i] = name; }
    V vertex(int i) const { return _vex[i]; }
    void addEdge(int i, int j, int w) { _w[i][j] = w; _w[j][i] = w; }
    void removeEdge(int i, int j) { _w[i][j] = DS_INFINITY; _w[j][i] = DS_INFINITY; }
    bool hasEdge(int i, int j) const { return _w[i][j] < DS_INFINITY; }
    int weight(int i, int j) const { return _w[i][j]; }
    void bfs(int s, int* prev, int* dist) {
        for (int i = 0; i < _n; i++) { prev[i] = -1; dist[i] = -1; }
        Queue<int> Q;
        dist[s] = 0;
        Q.enqueue(s);
        while (!Q.empty()) {
            int v = Q.dequeue();
            for (int u = 0; u < _n; u++) {
                if (hasEdge(v, u) && dist[u] < 0) {
                    dist[u] = dist[v] + 1;
                    prev[u] = v;
                    Q.enqueue(u);
                }
            }
        }
    }
    void dijkstra(int s, int* prev, int* dist) {
        bool* done = new bool[_n];
        for (int i = 0; i < _n; i++) { prev[i] = -1; dist[i] = DS_INFINITY; done[i] = false; }
        dist[s] = 0;
        for (int k = 0; k < _n; k++) {
            int v = -1, best = DS_INFINITY;
            for (int i = 0; i < _n; i++)
                if (!done[i] && dist[i] < best) { best = dist[i]; v = i; }
            if (v < 0) break;
            done[v] = true;
            for (int u = 0; u < _n; u++) {
                if (!done[u] && hasEdge(v, u) && dist[v] + _w[v][u] < dist[u]) {
                    dist[u] = dist[v] + _w[v][u];
                    prev[u] = v;
                }
            }
        }
        delete[] done;
    }
    bool buildPath(int s, int t, int* prev, Vector<int>& out) {
        if (s == t) { out.insert(out.size(), s); return true; }
        if (prev[t] < 0) return false;
        Vector<int> tmp;
        int cur = t;
        while (cur != -1) {
            tmp.insert(tmp.size(), cur);
            if (cur == s) break;
            cur = prev[cur];
        }
        if (tmp[tmp.size() - 1] != s) return false;
        for (Rank i = tmp.size() - 1; 0 <= i; i--)
            out.insert(out.size(), tmp[i]);
        return true;
    }
};
