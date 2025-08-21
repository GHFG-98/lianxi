// 地铁线路最短换乘路径查找(Dijkstra版本)
#include <bits/stdc++.h>
#include <queue>
using namespace std;

// 定义站点结构体，包含线路号、站点位置和换乘次数
struct S {
    int l;  // 线路号
    int p;  // 站点在该线路中的位置
    int t;  // 到达该站点的换乘次数
    
    // 重载<运算符用于优先队列
    bool operator<(const S& other) const {
        return t > other.t; // 最小堆
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    // 读取地铁线路数量
    int N; cin >> N; cin.ignore();
    
    // 存储所有地铁线路信息
    vector<vector<string>> L(N);
    for (int i = 0; i < N; i++) {
        string ln; getline(cin, ln);
        istringstream ss(ln);
        string st;
        while (ss >> st) L[i].push_back(st);
    }
    
    // 读取起点站和终点站
    string A, B; cin >> A >> B;
    
    // 建立站点到线路位置的映射
    unordered_map<string, vector<pair<int, int>>> M;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < (int)L[i].size(); j++)
            M[L[i][j]].push_back({i, j});
    
    // 检查起点和终点是否存在
    if (!M.count(A) || !M.count(B)) {
        cout << "NA"; return 0;
    }
    
    const int INF = 1e9;
    vector<vector<int>> D(N);
    vector<vector<pair<int, int>>> P(N);
    for (int i = 0; i < N; i++) {
        D[i].assign(L[i].size(), INF);
        P[i].assign(L[i].size(), {-1, -1});
    }
    
    // 使用优先队列进行Dijkstra搜索
    priority_queue<S> pq;
    
    // 将起点的所有位置加入队列
    for (auto &pr : M[A]) {
        int l = pr.first, p = pr.second;
        D[l][p] = 0;
        pq.push({l, p, 0});
    }
    
    bool ok = false; int el, ep;
    while (!pq.empty()) {
        auto c = pq.top(); pq.pop();
        
        // 找到终点，记录位置并退出
        if (L[c.l][c.p] == B) {
            ok = true; el = c.l; ep = c.p; break;
        }
        
        if (c.t > D[c.l][c.p]) continue;
        
        // 同一线路上向前移动
        if (c.p > 0 && c.t < D[c.l][c.p - 1]) {
            D[c.l][c.p - 1] = c.t;
            P[c.l][c.p - 1] = {c.l, c.p};
            pq.push({c.l, c.p - 1, c.t});
        }
        
        // 同一线路上向后移动
        if (c.p + 1 < (int)L[c.l].size() && c.t < D[c.l][c.p + 1]) {
            D[c.l][c.p + 1] = c.t;
            P[c.l][c.p + 1] = {c.l, c.p};
            pq.push({c.l, c.p + 1, c.t});
        }
        
        // 尝试换乘到其他线路的同名站点
        string cur = L[c.l][c.p];
        for (auto &pr : M[cur]) {
            int nl = pr.first, np = pr.second;
            if (nl == c.l) continue;
            if (c.t + 1 < D[nl][np]) {
                D[nl][np] = c.t + 1;
                P[nl][np] = {c.l, c.p};
                pq.push({nl, np, c.t + 1});
            }
        }
    }
    
    // 如果没有找到路径
    if (!ok) {
        cout << "NA"; return 0;
    }
    
    // 从终点回溯到起点，构建路径
    vector<pair<int, int>> path;
    for (int l = el, p = ep; l != -1;) {
        path.push_back({l, p});
        auto pr = P[l][p];
        l = pr.first; p = pr.second;
    }
    reverse(path.begin(), path.end());
    
    // 提取路径上的关键站点（起点、换乘点和终点）
    vector<string> R;
    int pl = path[0].first, pp = path[0].second;
    R.push_back(L[pl][pp]);
    for (int i = 1; i < (int)path.size(); i++) {
        int cl = path[i].first, cp = path[i].second;
        if (cl != pl) R.push_back(L[cl][cp]);
        pl = cl; pp = cp;
    }
    if (R.back() != B) R.push_back(B);
    
    // 计算票价：基础票价2元 + 换乘次数
    int tr = (int)R.size() - 2;
    int fare = 2 + tr;
    
    // 输出路径和票价
    for (int i = 0; i < (int)R.size(); i++) {
        cout << R[i] << (i + 1 == (int)R.size() ? "" : "-");
    }
    cout << "\n" << fare;
    return 0;
}