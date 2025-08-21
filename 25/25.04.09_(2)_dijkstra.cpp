#include <iostream>
#include <sstream>
#include <vector>
#include <unordered_map>
#include <queue>
#include <string>
#include <algorithm>
using namespace std;

// 使用邻接表形式存储地铁线路网络
// key: 起始站点，value: map<终点站点, 乘坐时间>
unordered_map<char, unordered_map<char, int>> graph;

// Dijkstra算法实现
vector<char> dijkstra(char start, char end) {
    unordered_map<char, int> dist;    // 存储从起点到每个站点的最短时间
    unordered_map<char, char> prev;   // 记录最短路径中每个站点的前驱站点
    
    // 初始化距离为无穷大
    for(const auto& [u, edges] : graph) {
        dist[u] = INT_MAX;
        for(const auto& [v, _] : edges) {
            dist[v] = INT_MAX;
        }
    }
    dist[start] = 0;
    
    // 使用优先队列优化Dijkstra算法
    priority_queue<pair<int, char>, vector<pair<int, char>>, greater<>> pq;
    pq.push({0, start});
    
    while(!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        
        if(d > dist[u]) continue;
        
        // 遍历所有邻接站点
        for(const auto& [v, time] : graph[u]) {
            int new_dist = d + time;
            if(new_dist < dist[v]) {
                dist[v] = new_dist;
                prev[v] = u;
                pq.push({new_dist, v});
            }
        }
    }
    
    // 构建最短路径
    vector<char> path;
    for(char u = end; u != start; u = prev[u]) {
        path.push_back(u);
    }
    path.push_back(start);
    reverse(path.begin(), path.end());
    
    return path;
}

int main() {
    int N;
    cin >> N;  // 输入地铁线路的站点总数
    
    char start, end;
    cin >> start >> end;  // 输入乘客的出发站和目标站
    
    // 读取地铁线路网络信息
    while(true) {
        string u_str;
        cin >> u_str;  // 读取边的信息
        if(u_str == "0000") break;
        
        char u = u_str[0];
        char v;
        int t;
        cin >> v >> t;  // 读取一条边的终点站和乘坐时间
        
        // 因为地铁线路是双向的，所以添加两个方向的边
        graph[u][v] = t;
        graph[v][u] = t;
    }
    
    // 使用Dijkstra算法找最短路径
    vector<char> shortest_path = dijkstra(start, end);
    
    // 输出最短路径
    for(size_t i = 0; i < shortest_path.size(); i++) {
        cout << shortest_path[i];
        if(i != shortest_path.size() - 1)
            cout << " ";
    }
    cout << endl;
    
    return 0;
}