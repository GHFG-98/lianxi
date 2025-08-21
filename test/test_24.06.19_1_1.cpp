#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

// 邻接表表示的图结构
vector<vector<int>> graph;
// 存储每个节点的入度
vector<int> d;

int main()
{
    int N;
    cin >> N;
    // 初始化图的邻接表和入度数组
    graph.resize(N);
    d.resize(N, 0);  // 初始化入度数组
    
    // 读取每个节点的入边信息
    for(int i = 0; i < N; i++)
    {   
        int rudu;
        cin >> rudu;
        // 读取每个节点的依赖节点
        for(int j = 0; j < rudu; j++)
        {   
            int x;
            cin >> x;
            graph[x].push_back(i);  // 建立依赖关系
            d[i]++;  // 更新入度
        }
    }
    
    // 拓扑排序初始化：将所有入度为0的节点加入队列
    deque<int> q;
    for(int i = 0; i < N; i++)
    {
        if (d[i] == 0) {
            q.push_back(i);
        }
    }
    
    int cont = 0;  // 记录处理过的节点数
    vector<int> dep(N, 0);  // 记录每个节点的深度

    // 执行拓扑排序，同时计算每个节点的最大深度
    while(!q.empty())
    {
        int t = q.front();
        q.pop_front();
        cont++;
        
        // 遍历当前节点的所有后继节点
        for(int i : graph[t])
        {
            d[i]--;  // 减少后继节点的入度
            if (d[i] == 0)
            {
                q.push_back(i);
                dep[i] = max(dep[i], dep[t] + 1);  // 更新后继节点的深度，取最大值
            }
        }
    }
    
    // 判断是否存在环（是否所有节点都被处理）
    if (cont != N) {
        cout << -1 << endl;  // 存在环，无法完成拓扑排序
    } else {
        cout << *max_element(dep.begin(), dep.end()) + 1 << endl;  // 输出最大深度+1
    }
    
    return 0;
}