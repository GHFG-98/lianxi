#include <iostream>
#include <sstream>
#include <vector>
#include <unordered_map>
#include <limits>
#include <queue>
#include <string>
#include <algorithm>
using namespace std;

// 定义边结构体，用于表示地铁线路中两个站点之间的连接关系
struct Edge {
    char to;      // 目标站点的标识符
    int time;     // 从当前站点到目标站点的乘坐时间
};

int main(){
    int N;
    cin >> N; // 输入地铁线路的站点总数
    
    char start, end;
    cin >> start >> end; // 输入乘客的出发站和目标站
    
    // 使用邻接表构建无向图表示地铁线路网络
    // 对于每条输入的边，都需要添加两个方向（双向边），因为地铁线路是双向通行的
    unordered_map<char, vector<Edge>> graph;
    while(true){
        string u_str;
        cin >> u_str;  // 读取边的信息，遇到"0000"时结束输入
        if(u_str == "0000") break;
        char u = u_str[0];
        char v;
        int t;
        cin >> v >> t; // 读取一条边的终点站和乘坐时间
        // 因为地铁线路是双向的，所以添加两个方向的边
        graph[u].push_back({v, t});
        graph[v].push_back({u, t}); 
    }
    
    // 初始化Dijkstra算法所需的数据结构
    unordered_map<char, int> dist;  // 存储从起点到每个站点的最短时间
    unordered_map<char, char> prev; // 记录最短路径中每个站点的前驱站点
    const int INF = numeric_limits<int>::max(); // 用于表示无穷大的距离
    
    // 初始化所有站点的距离为无穷大
    for(auto &entry : graph){
        dist[entry.first] = INF;
        for(auto edge : entry.second){
            if(dist.find(edge.to) == dist.end()){
                dist[edge.to] = INF;
            }
        }
    }
    dist[start] = 0; // 起点到自身的距离为0
    
    // 创建优先队列，用于选择当前最短路径的站点
    // pair的第一个元素是距离，第二个元素是站点标识符
    using pii = pair<int, char>;
    priority_queue<pii, vector<pii>, greater<pii>> pq;
    pq.push({0, start});
    
    // Dijkstra算法的主循环
    // 每次从优先队列中取出当前最短路径的站点，并尝试更新其邻接站点的最短路径
    while(!pq.empty()){
        auto [current_time, cur] = pq.top();
        pq.pop();
        if(current_time > dist[cur]) continue; // 如果当前路径不是最短的，跳过
        
        // 遍历当前站点的所有邻接站点
        for(auto edge : graph[cur]){
            char next = edge.to;
            int new_time = current_time + edge.time;
            // 如果找到更短的路径，更新距离和前驱站点
            if(new_time < dist[next]){
                dist[next] = new_time;
                prev[next] = cur;
                pq.push({new_time, next});
            }
        }
    }
    
    // 使用前驱信息还原最短路径
    // 从终点开始，通过前驱节点逆序构建路径，最后再将路径反转
    vector<char> path;
    for(char cur = end; cur != start; cur = prev[cur])
        path.push_back(cur);
    path.push_back(start);
    reverse(path.begin(), path.end());
    
    // 按要求的格式输出最短路径，站点之间用空格分隔
    for(size_t i = 0; i < path.size(); i++){
        cout << path[i];
        if(i != path.size() - 1)
            cout << " ";
    }
    cout << endl;
    
    return 0;
}
