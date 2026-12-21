// 实验四：百万条计量检测记录排序
// 在自编向量上实现希尔、快速、归并、堆排序，按绝对误差升序，统计分位数和超差数
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cmath>
#include <cstdio>
#include <chrono>
#include "mystl/vector.h"
#include "mystl/sorts.h"

using namespace std;

// 一条计量记录：编号、工位、带符号误差（微米）
struct Reading {
    int id;
    int station;
    int error;
};

// 求绝对误差
inline long long absError(Reading const& r) {
    if (r.error < 0) return -(long long)r.error;
    return (long long)r.error;
}

// 按绝对误差升序比较
struct ByAbsError {
    bool operator()(Reading const& a, Reading const& b) const {
        return absError(a) < absError(b);
    }
};

// 排序器：读文件、排序、计时、统计、导出都放在这个类里
class ReadingSorter {
public:
    // 读入 n 条记录
    bool readRecords(string path, Vector<Reading>& data) {
        ifstream fin(path.c_str());
        if (!fin.is_open()) { cout << "打不开数据文件\n"; return false; }
        long long n;
        if (!(fin >> n)) return false;
        data.clear();
        long long i;
        for (i = 0; i < n; i++) {
            Reading r;
            fin >> r.id >> r.station >> r.error;
            data.push_back(r);
        }
        return true;
    }

    // 导出完整清单：首行条数，随后每行“编号 工位 误差”
    void writeRecords(string path, Vector<Reading>& data) {
        ofstream fout(path.c_str());
        fout << data.size() << "\n";
        int i;
        for (i = 0; i < data.size(); i++) {
            fout << data[i].id << " " << data[i].station << " " << data[i].error << "\n";
        }
        fout.close();
    }

    // 按编号选择排序算法：0 希尔 1 快速 2 归并 3 堆 4 直接插入
    void sortByAlgorithm(int algorithm, Vector<Reading>& work) {
        int n = work.size();
        if (algorithm == 0) shellSort(work, 0, n, ByAbsError());
        else if (algorithm == 1) quickSort(work, 0, n, ByAbsError());
        else if (algorithm == 2) mergeSort(work, 0, n, ByAbsError());
        else if (algorithm == 3) heapSort(work, 0, n, ByAbsError());
        else insertionSort(work, 0, n, ByAbsError());
    }

    // 计时三次取中位数，同时带回比较次数和搬移次数
    long long measure(int algorithm, Vector<Reading>& original, long long& compares, long long& moves) {
        long long t[3];
        int i;
        compares = 0;
        moves = 0;
        for (i = 0; i < 3; i++) {
            Vector<Reading> work(original);   // 每次都从原始副本开始
            g_stat.reset();
            chrono::steady_clock::time_point start = chrono::steady_clock::now();
            sortByAlgorithm(algorithm, work);
            chrono::steady_clock::time_point end = chrono::steady_clock::now();
            t[i] = (long long)chrono::duration_cast<chrono::milliseconds>(end - start).count();
            compares = g_stat.cmp;
            moves = g_stat.move;
        }
        if (t[0] > t[1]) { long long x = t[0]; t[0] = t[1]; t[1] = x; }
        if (t[1] > t[2]) { long long x = t[1]; t[1] = t[2]; t[2] = x; }
        if (t[0] > t[1]) { long long x = t[0]; t[0] = t[1]; t[1] = x; }
        return t[1];
    }

    // 最近秩法：第 ceil(p*n) 项（从 1 开始）
    int ceilPosition(double p, int n) {
        long long pos = (long long)ceil(p * (double)n - 1e-9);
        if (pos < 1) pos = 1;
        if (pos > n) pos = n;
        return (int)pos;
    }

    // 统计 P50、P95、P99、最大绝对误差、超差数
    void computeStats(Vector<Reading>& data, long long& p50, long long& p95, long long& p99,
                      long long& maxErr, long long& outCount) {
        int n = data.size();
        p50 = absError(data[ceilPosition(0.50, n) - 1]);
        p95 = absError(data[ceilPosition(0.95, n) - 1]);
        p99 = absError(data[ceilPosition(0.99, n) - 1]);
        maxErr = absError(data[n - 1]);
        long long c = 0;
        int i;
        for (i = 0; i < n; i++) if (absError(data[i]) > 100) c++;
        outCount = c;
    }

    // 演示希尔排序每趟结果
    void demoIncrements(Vector<Reading>& data) {
        int i;
        cout << "原始：";
        for (i = 0; i < data.size(); i++) {
            cout << absError(data[i]);
            if (i + 1 < data.size()) cout << " ";
        }
        cout << "\n";
        int gaps[3];
        gaps[0] = 7; gaps[1] = 3; gaps[2] = 1;
        int g;
        for (g = 0; g < 3; g++) {
            shellInsert(data, 0, data.size(), gaps[g], ByAbsError());
            cout << "增量 " << gaps[g] << " 后：";
            for (i = 0; i < data.size(); i++) {
                cout << absError(data[i]);
                if (i + 1 < data.size()) cout << " ";
            }
            cout << "\n";
        }
    }

    // 跑九份基准
    void runBenchmark() {
        string orders[3];
        orders[0] = "random"; orders[1] = "nearly_sorted"; orders[2] = "by_station";
        string scales[3];
        scales[0] = "10000"; scales[1] = "100000"; scales[2] = "1000000";
        string algorithms[5];
        algorithms[0] = "shell"; algorithms[1] = "quick"; algorithms[2] = "merge";
        algorithms[3] = "heap"; algorithms[4] = "insertion";
        int si, oi, ai;
        for (si = 0; si < 3; si++) {
            for (oi = 0; oi < 3; oi++) {
                string path = "exp/exp4/data/benchmark/" + orders[oi] + "_" + scales[si] + ".txt";
                Vector<Reading> data;
                if (!readRecords(path, data)) continue;
                cout << "规模 " << scales[si] << " " << orders[oi] << " n=" << data.size() << "\n";
                for (ai = 0; ai < 4; ai++) {
                    long long compares, moves;
                    long long ms = measure(ai, data, compares, moves);
                    cout << algorithms[ai] << " 比较=" << compares << " 搬移=" << moves << " 耗时=" << ms << "ms\n";
                }
                if (scales[si] == "10000") {   // 一万条额外跑直接插入
                    long long compares, moves;
                    long long ms = measure(4, data, compares, moves);
                    cout << algorithms[4] << " 比较=" << compares << " 搬移=" << moves << " 耗时=" << ms << "ms\n";
                }
            }
        }
    }
};

int main(int argc, char** argv) {
    ReadingSorter sorter;

    if (argc >= 2 && string(argv[1]) == "--bench") {
        sorter.runBenchmark();
        return 0;
    }
    if (argc >= 4 && string(argv[1]) == "--sort") {
        Vector<Reading> data;
        if (!sorter.readRecords(argv[2], data)) return 0;
        sorter.sortByAlgorithm(0, data);
        sorter.writeRecords(argv[3], data);
        long long p50, p95, p99, maxErr, outCount;
        sorter.computeStats(data, p50, p95, p99, maxErr, outCount);
        cout << "P50=" << p50 << "、P95=" << p95 << "、P99=" << p99
             << "、MAX=" << maxErr << "、OUT=" << outCount << "\n";
        return 0;
    }
    if (argc >= 3 && string(argv[1]) == "--stats") {
        Vector<Reading> data;
        if (!sorter.readRecords(argv[2], data)) return 0;
        sorter.sortByAlgorithm(0, data);
        long long p50, p95, p99, maxErr, outCount;
        sorter.computeStats(data, p50, p95, p99, maxErr, outCount);
        cout << "记录数=" << data.size() << " P50=" << p50 << "、P95=" << p95
             << "、P99=" << p99 << "、MAX=" << maxErr << "、OUT=" << outCount << "\n";
        return 0;
    }

    // 默认演示：小样例 + 一组百万条汇总
    Vector<Reading> data;
    if (!sorter.readRecords("exp/exp4/data/readings_demo.txt", data)) return 0;
    sorter.demoIncrements(data);
    sorter.writeRecords("exp/exp4/data/sorted_demo.txt", data);

    long long p50, p95, p99, maxErr, outCount;
    sorter.computeStats(data, p50, p95, p99, maxErr, outCount);
    cout << "P50=" << p50 << "、P95=" << p95 << "、P99=" << p99
         << "、MAX=" << maxErr << "、OUT=" << outCount << "\n";

    Vector<Reading> big;
    if (sorter.readRecords("exp/exp4/data/benchmark/random_1000000.txt", big)) {
        long long compares, moves;
        long long ms = sorter.measure(0, big, compares, moves);
        Vector<Reading> sortedCopy(big);
        g_stat.reset();
        shellSort(sortedCopy, 0, sortedCopy.size(), ByAbsError());
        sorter.computeStats(sortedCopy, p50, p95, p99, maxErr, outCount);
        cout << "百万条 耗时=" << ms << "ms\n";
        cout << "P50=" << p50 << "、P95=" << p95 << "、P99=" << p99
             << "、MAX=" << maxErr << "、OUT=" << outCount << "\n";
    }
    return 0;
}
