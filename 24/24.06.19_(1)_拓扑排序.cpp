#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

/*
 * 拓扑排序算法实现
 * 
 * 问题描述：
 * 给定一个有向图，图中的每个节点代表一个任务，边表示任务之间的依赖关系。
 * 需要找出一个合理的任务执行顺序，使得每个任务在其依赖的任务都完成后才执行。
 * 
 * 算法思路：
 * 1. 使用BFS（广度优先搜索）实现拓扑排序
 * 2. 通过入度数组记录每个节点的依赖数量
 * 3. 从入度为0的节点开始，逐步删除已完成的任务及其相关依赖
 * 4. 同时计算每个任务的最早可执行时间（深度）
 */

int main() {
    // 获取节点（任务）数量
    int n;
    cin >> n;
    
    // 初始化数据结构
    vector<int> d(n + 1, 0);         // 入度数组：记录每个节点的依赖数量
    vector<vector<int>> graph; // 邻接表：存储图的结构，graph[i]表示节点i指向的所有节点
    graph.resize(n+1);
    // 构建图的结构
    for (int i = 1; i <= n; ++i) {
        int k;  // 读取当前节点依赖的节点数量
        cin >> k;
        while (k > 0) {
            --k;
            int x;  // 读取依赖节点的编号
            cin >> x;
            // 建立依赖关系：x -> i 表示节点i依赖于节点x
            graph[x].push_back(i);  // 在邻接表中添加边
            d[i]++;                 // 更新节点i的入度
        }
    }
    
    // 初始化BFS队列，将所有入度为0的节点（没有依赖的任务）加入队列
    deque<int> q;
    for (int i = 1; i <= n; ++i) {
        if (d[i] == 0) {
            q.push_back(i);
        }
    }

    int cnt = 0;                    // 记录已处理的节点数量
    vector<int> dep(n + 1, 0);      // 记录每个节点的深度（最早可执行时间）
    
    // 执行BFS拓扑排序
    while (!q.empty()) {
        // 取出队首节点（当前可执行的任务）
        int t = q.front();
        q.pop_front();
        cnt++;  // 更新已处理节点计数
        
        // 遍历当前节点的所有后继节点（依赖于当前节点的任务）
        for (int i : graph[t]) {
            d[i]--;  // 删除一个依赖（入度减1）
            
            // 如果节点i的所有依赖都已满足（入度为0）
            if (d[i] == 0) {
                q.push_back(i);           // 将节点i加入队列
                dep[i] = dep[t] + 1;      // 更新节点i的深度：比其依赖节点的深度大1
            }
        }
    }
    
    // 判断是否存在环（是否所有节点都被处理）
    if (cnt != n) {
        // 如果存在环，则无法完成拓扑排序
        cout << -1 << endl;
    } else {
        // 输出最大深度+1（总的执行层数）
        cout << *max_element(dep.begin(), dep.end()) + 1 << endl;
    }
    
    return 0;
}
