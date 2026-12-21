# DS2026 算法与数据结构实验

本仓库是算法与数据结构课程的四个实验，使用 C++17 完成。
mystl/ 是按教材自己实现的数据结构库，exp/ 下是四个实验程序，四个程序都调用 mystl 里的结构和算法，标准库只用于字符串、文件读写、计时和结果核对。

## 目录

    DS2026/
      mystl/            自编数据结构库
      exp/exp1/         表达式计算器      main.cpp  report.pdf
      exp/exp2/         Huffman 编解码   main.cpp  report.pdf
      exp/exp3/         校园导航          main.cpp  report.pdf
      exp/exp4/         计量记录排序      main.cpp  report.pdf

## mystl 已实现的结构

- 向量            vector.h
- 列表            list.h
- 栈              stack.h
- 队列            queue.h
- 位图            bitmap.h
- 二叉树          bintree.h
- 图（邻接矩阵，BFS 和 Dijkstra）  graph.h
- 二叉搜索树 BST  bst.h
- AVL 树          avl.h
- 伸展树          splay.h
- 红黑树          rbtree.h
- B 树            btree.h
- 散列表          hashtable.h
- 跳表            skiplist.h
- 完全二叉堆      pq_complheap.h
- 左式堆          leftheap.h
- 排序（希尔、快速、归并、堆、直接插入）  sorts.h

验证入口是 mystl/selftest_main.cpp，编译运行后会逐项打印 PASS/FAIL。

## 编译和运行

编译器用 g++（支持 C++17），命令都在仓库根目录执行。

验证 mystl：

    g++ -std=c++17 -O2 -I mystl mystl/selftest_main.cpp -o build/selftest
    ./build/selftest

四个实验：

    g++ -std=c++17 -O2 -I . exp/exp1/main.cpp -o build/exp1
    ./build/exp1
    g++ -std=c++17 -O2 -I . exp/exp2/main.cpp -o build/exp2
    ./build/exp2
    g++ -std=c++17 -O2 -I . exp/exp3/main.cpp -o build/exp3
    ./build/exp3
    g++ -std=c++17 -O2 -I . exp/exp4/main.cpp -o build/exp4
    ./build/exp4

各实验用法：

- exp1 [表达式文件]：缺省读 exp/exp1/data/expressions.txt，也可以从标准输入逐行读。
- exp2 [语料文件] [待编码文本文件]：缺省演示 aaabbc、aaaa、空语料和演讲码表。
- exp3 [地图文件]：从标准输入读命令（bfs 01 08、distance 01 08 02、close 09 30、open 09 30），缺省演示全部场景。
- exp4：缺省演示小样例和一组百万条汇总；--bench 跑九份基准；--stats <文件> 只统计；--sort <输入> <输出> 导出完整清单。

## 数据

数据由课程数据包解压到 exp/expN/data/ 后使用，数据不放进仓库。
exp4 的大规模基准（benchmark/）和外部排序数据（external/）也放在本地，不提交。

## 报告

每个实验目录下的 report.pdf 用课程模板撰写后导出。