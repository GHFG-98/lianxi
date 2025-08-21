#include <iostream>
#include <sstream>
#include <vector>
#include <unordered_map>
#include <string>
#include <algorithm>
using namespace std;

// 使用邻接表形式存储地铁线路网络
// 数据结构说明：
// 1. 使用unordered_map实现邻接表，查找时间复杂度O(1)
// 2. 外层map的key为起始站点，value为另一个map
// 3. 内层map的key为终点站点，value为两站之间的乘坐时间
// 时间复杂度：查找邻接点O(1)，空间复杂度：O(V+E)，其中V为顶点数，E为边数
unordered_map<char, unordered_map<char, int>> graph;

// 全局变量定义及其作用
int min_total_time = INT_MAX;             // 记录当前找到的最短路径的总时间
vector<char> shortest_path;               // 存储最短路径的站点序列
unordered_map<char, bool> visited;        // 记录站点是否被访问过，防止路径中出现环
char end_station;                         // 终点站（全局存储便于在DFS中使用）

// DFS（深度优先搜索）函数实现最短路径查找
// 参数说明：
// - current: 当前正在访问的站点
// - path: 当前路径上的所有站点
// - total_time: 当前路径的总时间
// 时间复杂度：O(V!)，其中V为站点数量（最坏情况下需要遍历所有可能的路径）
void dfs(char current, vector<char>& path, int total_time) {
    if (total_time >= min_total_time) return;
    
    if (current == end_station) {
        if (total_time < min_total_time) {
            min_total_time = total_time;
            shortest_path = path;
        }
        return;
    }
    
    // 修改后的遍历方式
    for (const auto& neighbor : graph[current]) {
        char next = neighbor.first;
        int time = neighbor.second;
        
        if (!visited[next]) {
            visited[next] = true;
            path.push_back(next);
            
            dfs(next, path, total_time + time);
            
            path.pop_back();
            visited[next] = false;
        }
    }
}

// 主函数实现输入处理和算法调用
int main() {
    int N;
    cin >> N;  // 输入地铁线路的站点总数（虽然在本题中实际并未使用）
    
    // 输入起点站和终点站
    char start;
    cin >> start >> end_station;
    
    // 读取地铁线路网络信息
    // 输入格式：每行包含三个值 - 起始站点、终点站点、乘坐时间
    // 使用"0000"作为输入结束标志
    while (true) {
        string u_str;
        cin >> u_str;  // 读取起始站点或结束标志
        if (u_str == "0000") break;
        
        char u = u_str[0];
        char v;
        int t;
        cin >> v >> t;  // 读取终点站和乘坐时间
        
        // 因为地铁线路是双向的，所以添加两个方向的边
        // 时间复杂度：O(1)，unordered_map的插入操作
        graph[u][v] = t;
        graph[v][u] = t;
    }
    
    // 初始化路径，将起点加入路径并标记为已访问
    vector<char> path = {start};
    visited[start] = true;
    
    // 从起点开始DFS遍历查找最短路径
    dfs(start, path, 0);
    
    // 输出最短路径，站点之间用空格分隔
    for (size_t i = 0; i < shortest_path.size(); i++) {
        cout << shortest_path[i];
        if (i != shortest_path.size() - 1)
            cout << " ";
    }
    cout << endl;
    
    return 0;
}