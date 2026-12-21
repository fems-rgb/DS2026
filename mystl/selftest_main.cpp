// mystl 结构自测

#include "vector.h"
#include "list.h"
#include "stack.h"
#include "queue.h"
#include "bitmap.h"
#include "bintree.h"
#include "graph.h"
#include "pq_complheap.h"
#include "bst.h"
#include "avl.h"
#include "splay.h"
#include "rbtree.h"
#include "btree.h"
#include "hashtable.h"
#include "skiplist.h"
#include "leftheap.h"
#include <vector>
#include <cstdio>
#include <cstdlib>
using namespace std;
static int fails = 0;
void check(bool cond, const char* name) {
    if (cond) printf("[PASS] %s\n", name);
    else { printf("[FAIL] %s\n", name); fails++; }
}
vector<int> g_in;
void collect(int& x) { g_in.push_back(x); }
int avlHeight(BinNode<int>* x) { return x ? x->height : -1; }
bool avlBalanced(BinNode<int>* x) {
    if (!x) return true;
    int d = avlHeight(x->lc) - avlHeight(x->rc);
    if (d < -1 || d > 1) return false;
    return avlBalanced(x->lc) && avlBalanced(x->rc);
}
bool rbNoRedRed(BinNode<int>* x) {
    if (!x) return true;
    if (x->color == 1) {
        if (x->lc && x->lc->color == 1) return false;
        if (x->rc && x->rc->color == 1) return false;
    }
    return rbNoRedRed(x->lc) && rbNoRedRed(x->rc);
}
int rbBlackHeight(BinNode<int>* x) {
    if (!x) return 1;
    int l = rbBlackHeight(x->lc), r = rbBlackHeight(x->rc);
    if (l != r || l < 0) return -1;
    return l + (x->color == 0 ? 1 : 0);
}
bool rbValid(BinNode<int>* root) {
    if (!root) return true;
    if (root->color != 0) return false;
    if (!rbNoRedRed(root)) return false;
    return rbBlackHeight(root) > 0;
}
bool sortedVec(vector<int>& v) {
    for (size_t i = 1; i < v.size(); i++) if (v[i - 1] > v[i]) return false;
    return true;
}
int main() {
    { Vector<int> v; int i; for (i = 0; i < 10; i++) v.push_back(i * i);
      check(v.size() == 10 && v[3] == 9 && v.find(49) == 7, "Vector push_back/[]/find"); }
    { List<int> L; int i; for (i = 0; i < 5; i++) L.insertAsLast(i);
      check(L.size() == 5 && L[2] == 2, "List insertAsLast/[]"); }
    { Stack<int> s; int i; for (i = 0; i < 5; i++) s.push(i);
      bool ok = true; for (i = 4; i >= 0; i--) if (s.pop() != i) ok = false;
      check(ok, "Stack LIFO"); }
    { Queue<int> q; int i; for (i = 0; i < 5; i++) q.enqueue(i);
      bool ok = true; for (i = 0; i < 5; i++) if (q.dequeue() != i) ok = false;
      check(ok, "Queue FIFO"); }
    { Bitmap bm(64); bm.set(3); bm.set(20);
      check(bm.test(3) && bm.test(20) && !bm.test(4), "Bitmap set/test"); }
    { g_in.clear(); BinTree<int> bt; BinNode<int>* r = bt.insertAsRoot(2);
      bt.insertAsLC(r, 1); bt.insertAsRC(r, 3); bt.travIn(collect);
      check(g_in.size() == 3 && g_in[0] == 1 && g_in[2] == 3, "BinTree travIn"); }
    { GraphMatrix<int> g(3); g.addEdge(0, 1, 10); g.addEdge(1, 2, 5);
      int prev[3], dist[3]; g.dijkstra(0, prev, dist);
      check(dist[2] == 15, "GraphMatrix dijkstra");
      g.bfs(0, prev, dist); check(dist[2] == 2, "GraphMatrix bfs"); }
    { PQ_ComplHeap<int> pq; int a[] = {3, 1, 4, 1, 5, 9, 2, 6}; int i;
      for (i = 0; i < 8; i++) pq.insert(a[i]);
      bool ok = true; int last = 1000;
      while (!pq.empty()) { int x = pq.delMax(); if (x > last) ok = false; last = x; }
      check(ok, "PQ_ComplHeap 大顶堆出堆有序"); }
    { BST<int> t; int a[] = {50, 30, 70, 20, 40, 60, 80}; int i;
      for (i = 0; i < 7; i++) t.insert(a[i]);
      g_in.clear(); t.travIn(collect);
      check(g_in.size() == 7 && sortedVec(g_in), "BST 中序有序");
      check(t.search(40) != 0 && t.search(45) == 0, "BST 查找");
      check(t.remove(30) && t.search(30) == 0, "BST 删除"); }
    { AVL<int> t; int i; for (i = 1; i <= 100; i++) t.insert(i);
      g_in.clear(); t.travIn(collect);
      check(g_in.size() == 100 && sortedVec(g_in), "AVL 中序有序");
      check(avlBalanced(t.root()), "AVL 平衡");
      for (i = 1; i <= 50; i++) t.remove(i);
      g_in.clear(); t.travIn(collect);
      check(g_in.size() == 50 && avlBalanced(t.root()), "AVL 删除后仍平衡"); }
    { Splay<int> t; int i; for (i = 1; i <= 50; i++) t.insert(i);
      t.search(25);
      check(t.root() && t.root()->data == 25, "Splay 访问后升至根");
      g_in.clear(); t.travIn(collect);
      check(sortedVec(g_in), "Splay 中序有序"); }
    { RedBlack<int> t; int i; for (i = 1; i <= 200; i++) t.insert(i);
      check(rbValid(t.root()), "RedBlack 插入后性质成立");
      g_in.clear(); t.travIn(collect);
      check(g_in.size() == 200 && sortedVec(g_in), "RedBlack 中序有序");
      for (i = 1; i <= 200; i += 2) t.remove(i);
      g_in.clear(); t.travIn(collect);
      check(sortedVec(g_in), "RedBlack 删除后中序有序");
      check(rbValid(t.root()), "RedBlack 删除后性质成立"); }
    { BTree<int> t(3); int i; for (i = 1; i <= 100; i++) t.insert(i);
      bool ok = true; for (i = 1; i <= 100; i++) if (!t.search(i)) ok = false;
      check(ok, "BTree 全部可查");
      check(!t.search(101), "BTree 缺失项查不到"); }
    { Hashtable<int, int> h; int i; for (i = 0; i < 500; i++) h.put(i, i * 2);
      bool ok = true; for (i = 0; i < 500; i++) { int* p = h.get(i); if (!p || *p != i * 2) ok = false; }
      check(ok, "Hashtable put/get");
      check(h.remove(123) && h.get(123) == 0, "Hashtable remove"); }
    { Skiplist<int> s; int i; for (i = 0; i < 500; i++) s.put(i);
      bool ok = true; for (i = 0; i < 500; i++) if (!s.get(i)) ok = false;
      check(ok, "Skiplist put/get");
      check(s.remove(200) && !s.get(200), "Skiplist remove"); }
    { PQ_LeftHeap<int> lh; int a[] = {5, 1, 9, 3, 7, 2, 8}; int i;
      for (i = 0; i < 7; i++) lh.insert(a[i]);
      bool ok = true; int last = 1000;
      while (!lh.empty()) { int x = lh.delMax(); if (x > last) ok = false; last = x; }
      check(ok && lh.empty(), "PQ_LeftHeap 出堆有序"); }
    if (fails == 0) printf("\nALL MYSTL TESTS PASSED\n");
    else printf("\n%d TEST(S) FAILED\n", fails);
    return fails == 0 ? 0 : 1;
}
