// 实验三：中国计量大学校园导航
// 用邻接矩阵建图，BFS 求最少路段，Dijkstra 求最短距离，并支持经停和封路/恢复
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include "mystl/graph.h"
#include "mystl/vector.h"

using namespace std;

// 保存一条原始道路，封路后恢复时要用到它的距离
struct EdgeRecord {
    string u;
    string v;
    int w;
};

// 校园导航类，所有操作都写在这里面
class CampusNavigator {
private:
    GraphMatrix<string>* graph;
    int n;
    int m;
    Vector<string> ids;      // 下标对应的地点编号
    Vector<string> names;    // 下标对应的地点名称
    Vector<EdgeRecord> edges;

public:
    CampusNavigator() { graph = 0; n = 0; m = 0; }
    ~CampusNavigator() { if (graph != 0) delete graph; }

    // 读取地图文件
    bool loadMap(string path) {
        ifstream fin(path.c_str());
        if (!fin.is_open()) { cout << "打不开地图文件\n"; return false; }
        fin >> n >> m;
        graph = new GraphMatrix<string>(n);
        int i;
        for (i = 0; i < n; i++) {
            string id, name;
            fin >> id >> name;
            ids.push_back(id);
            names.push_back(name);
            graph->setVertex(i, name);
        }
        int k;
        for (k = 0; k < m; k++) {
            string u, v;
            int w;
            fin >> u >> v >> w;
            int a = findIndex(u);
            int b = findIndex(v);
            if (a >= 0 && b >= 0) graph->addEdge(a, b, w);
            EdgeRecord e;
            e.u = u; e.v = v; e.w = w;
            edges.push_back(e);
        }
        return true;
    }

    // 由编号字符串找下标
    int findIndex(string id) {
        int i;
        for (i = 0; i < ids.size(); i++) {
            if (ids[i] == id) return i;
        }
        return -1;
    }

    // 打印一条路线：地点序列、路段数、总距离
    void printPath(Vector<int>& path, int segments, long long distance) {
        int i;
        for (i = 0; i < path.size(); i++) {
            int v = path[i];
            cout << ids[v] << " " << names[v];
            if (i + 1 < path.size()) cout << " → ";
        }
        cout << "，" << segments << " 段、" << distance << " 米\n";
    }

    // 普通查询，mode 取 bfs 或 distance
    void query(string mode, string sid, string tid) {
        int s = findIndex(sid);
        int t = findIndex(tid);
        if (s < 0) { cout << "无效编号 " << sid << "\n"; return; }
        if (t < 0) { cout << "无效编号 " << tid << "\n"; return; }
        if (s == t) { cout << ids[s] << " " << names[s] << "，0 段、0 米\n"; return; }

        int* prev = new int[n];
        int* dist = new int[n];
        if (mode == "bfs") graph->bfs(s, prev, dist);
        else graph->dijkstra(s, prev, dist);

        if (dist[t] < 0 || dist[t] >= DS_INFINITY) {
            cout << "从 " << ids[s] << " " << names[s] << " 到 " << ids[t] << " " << names[t] << " 不可达\n";
            delete[] prev; delete[] dist;
            return;
        }
        Vector<int> path;
        graph->buildPath(s, t, prev, path);
        long long distance = 0;
        int i;
        for (i = 0; i + 1 < path.size(); i++) distance += graph->weight(path[i], path[i + 1]);
        int segments = (mode == "bfs") ? dist[t] : (path.size() - 1);
        printPath(path, segments, distance);
        delete[] prev; delete[] dist;
    }

    // 带经停点的查询：两段 Dijkstra 接起来，经停点只出现一次
    void queryWithStop(string sid, string tid, string stopid) {
        int s = findIndex(sid);
        int t = findIndex(tid);
        int stop = findIndex(stopid);
        if (s < 0) { cout << "无效编号 " << sid << "\n"; return; }
        if (t < 0) { cout << "无效编号 " << tid << "\n"; return; }
        if (stop < 0) { cout << "无效编号 " << stopid << "\n"; return; }

        int* prev1 = new int[n]; int* dist1 = new int[n];
        int* prev2 = new int[n]; int* dist2 = new int[n];
        graph->dijkstra(s, prev1, dist1);
        graph->dijkstra(stop, prev2, dist2);

        if (dist1[stop] >= DS_INFINITY || dist2[t] >= DS_INFINITY) {
            cout << "从 " << ids[s] << " 经 " << ids[stop] << " 到 " << ids[t] << " 不可达\n";
            delete[] prev1; delete[] dist1; delete[] prev2; delete[] dist2;
            return;
        }
        Vector<int> part1;
        Vector<int> part2;
        graph->buildPath(s, stop, prev1, part1);
        graph->buildPath(stop, t, prev2, part2);

        Vector<int> path;
        int i;
        for (i = 0; i < part1.size(); i++) path.push_back(part1[i]);
        for (i = 1; i < part2.size(); i++) path.push_back(part2[i]);

        int segments = (part1.size() - 1) + (part2.size() - 1);
        long long distance = 0;
        for (i = 0; i + 1 < path.size(); i++) distance += graph->weight(path[i], path[i + 1]);
        printPath(path, segments, distance);
        delete[] prev1; delete[] dist1; delete[] prev2; delete[] dist2;
    }

    // 封闭一条双向道路
    void closeRoad(string u, string v) {
        int a = findIndex(u);
        int b = findIndex(v);
        if (a < 0 || b < 0) { cout << "无效编号\n"; return; }
        graph->removeEdge(a, b);
    }

    // 恢复一条双向道路
    void openRoad(string u, string v) {
        int a = findIndex(u);
        int b = findIndex(v);
        if (a < 0 || b < 0) { cout << "无效编号\n"; return; }
        int i, w = -1;
        for (i = 0; i < edges.size(); i++) {
            if ((edges[i].u == u && edges[i].v == v) || (edges[i].u == v && edges[i].v == u)) {
                w = edges[i].w;
                break;
            }
        }
        if (w < 0) { cout << "无此道路\n"; return; }
        graph->addEdge(a, b, w);
    }
};

// 处理一条交互命令
void handleCommand(CampusNavigator& nav, string line) {
    istringstream iss(line);
    string mode;
    if (!(iss >> mode)) return;
    if (mode == "bfs") {
        string s, t;
        if (iss >> s >> t) nav.query("bfs", s, t);
    } else if (mode == "distance") {
        string s, t, stop;
        if (iss >> s >> t) {
            if (iss >> stop) nav.queryWithStop(s, t, stop);
            else nav.query("distance", s, t);
        }
    } else if (mode == "close") {
        string u, v;
        if (iss >> u >> v) nav.closeRoad(u, v);
    } else if (mode == "open") {
        string u, v;
        if (iss >> u >> v) nav.openRoad(u, v);
    } else {
        cout << "未知命令\n";
    }
}

int main(int argc, char** argv) {
    if (argc >= 2) {
        CampusNavigator nav;
        if (!nav.loadMap(argv[1])) return 0;
        string line;
        while (getline(cin, line)) {
            if (line == "quit") break;
            handleCommand(nav, line);
        }
        return 0;
    }

    CampusNavigator nav;
    if (!nav.loadMap("exp/exp3/data/campus_map.txt")) return 0;
    nav.query("bfs", "01", "08");
    nav.query("distance", "01", "08");
    nav.queryWithStop("01", "08", "02");
    nav.closeRoad("09", "30");
    nav.query("distance", "01", "08");
    nav.openRoad("09", "30");
    nav.query("distance", "01", "08");
    nav.query("distance", "02", "02");
    nav.query("distance", "99", "08");

    CampusNavigator test;
    if (test.loadMap("exp/exp3/data/campus_map_unreachable.txt")) {
        test.query("distance", "01", "15");
    }
    return 0;
}
