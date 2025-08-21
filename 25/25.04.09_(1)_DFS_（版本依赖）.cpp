/*
 * 版本依赖关系分析程序
 * 功能：构建版本依赖树，找出最长依赖链上的所有版本
 * 输入：
 * - 第一行：版本关系数量 n
 * - 接下来 n 行：每行包含两个版本号，表示当前版本和其前序版本（NA表示无前序版本）
 * 输出：
 * - 最长依赖链上的所有版本号（按字典序排序，空格分隔）
 */

#include <iostream>
#include <vector>
#include <unordered_map>
#include <string>
#include <algorithm>
using namespace std;

// 使用邻接表形式存储版本依赖关系图
// key: 前序版本号，value: 该版本的所有后续版本列表
unordered_map<string, vector<string>> edge;

// 存储所有初始版本（没有前序依赖的版本）
vector<string> roots;

// 全局变量记录最长依赖链的信息
int longest = 0;                // 最长依赖链的长度
vector<string> res;             // 最长依赖链上的所有版本

/**
 * DFS遍历函数：从指定版本开始，寻找最长依赖链
 * @param u 当前遍历到的版本号
 * @param depth 当前版本在依赖链中的深度
 */
void dfs(const string &u, int depth) {
    // 更新最长依赖链信息
    if (depth > longest) {
        // 发现更长的依赖链，更新长度和版本列表
        longest = depth;
        res.clear();
        res.push_back(u);
    } else if (depth == longest) {
        // 当前路径长度等于最长记录，将版本加入结果集
        res.push_back(u);
    }
    
    // 递归遍历当前版本的所有后续版本
    if (edge.find(u) != edge.end()) {
        for (auto &child : edge[u]) {
            dfs(child, depth + 1);
        }
    }
}

int main(){
    // 优化输入输出速度
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n;
    cin >> n;  // 读取版本关系的数量
    
    // 构建版本依赖关系图
    for (int i = 0; i < n; ++i) {
        string cur, pre;    // cur: 当前版本，pre: 前序版本
        cin >> cur >> pre;
        if (pre == "NA") {
            // 当前版本没有前序依赖，将其加入初始版本集合
            roots.push_back(cur);
        } else {
            // 建立前序版本到当前版本的依赖关系
            edge[pre].push_back(cur);
        }
    }
    
    // 从每个初始版本开始DFS遍历，寻找最长依赖链
    for (auto &root : roots) {
        dfs(root, 1);  // 初始深度为1
    }
    
    // 将最长依赖链上的版本按字典序排序
    sort(res.begin(), res.end());
    
    // 按要求格式输出结果
    bool first = true;
    for (auto &v : res){
        if (!first) cout << " ";
        cout << v;
        first = false;
    }
    cout << "\n";
    return 0;
}

