#include <climits>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>
#include <unordered_map>
using namespace std;

// 全局变量
int N = 0;                                    // 地铁线路的站点总数
int min_total_time = INT_MAX;                 // 记录最短路径的总时间
char end_station;                             // 终点站

// 使用邻接表形式存储地铁线路网络
// key: 起始站点，value: map<终点站点, 乘坐时间>
unordered_map<char, unordered_map<char, int>> graph;

// 使用unordered_map存储访问状态，更灵活且直观
unordered_map<char, bool> visited;
vector<char> shortest_path;                    // 存储最短路径

// DFS函数用于遍历所有可能的路径
void dfs(char current, vector<char>& path, int total_time) {
    // 如果当前路径的总时间已经超过已知的最短时间，直接返回
    if (total_time > min_total_time) return;
    
    // 如果到达终点站
    if (current == end_station) {
        // 更新最短路径和最短时间
        if (total_time < min_total_time) {
            min_total_time = total_time;
            shortest_path = path;
        }
        return;
    }
    
    // 遍历当前站点的所有邻接站点
    for (const auto& edge : graph[current]) {
        char next = edge.first;
        int time = edge.second;
        if (!visited[next]) {
            visited[next] = true;      // 标记为已访问
            path.push_back(next);      // 将站点加入路径
            
            dfs(next, path, total_time + time);
            
            // 回溯
            path.pop_back();
            visited[next] = false;
        }
    }
}

int main()
{
    cin >> N;
    //char station;
    char start,end;
    cin >>start>>end;

    while(1)
    {   string u_str;
        cin >> u_str;

        if (u_str=="0000") break;
        char u=u_str[0];
        char v;
        int t;
        cin >>v>>t;
        graph[u][v] = t;
        graph[v][u] = t;

    }
    // 初始化路径，将起点加入路径
    vector<char> path = {start};
    visited[start] = true;     // 直接使用字符作为key
    dfs(start, path, 0);

    // 输出最短路径
    for (size_t i = 0; i < shortest_path.size(); i++) {
        cout << shortest_path[i];
        if (i != shortest_path.size() - 1) {
            cout << " ";
        }
    }
    cout << endl;
    return 0;
}