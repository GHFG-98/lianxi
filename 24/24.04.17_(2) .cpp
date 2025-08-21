#include<bits/stdc++.h>

using namespace std;

// 使用映射来存储每个节点的子节点
map<string, vector<string>> edg;
// 用于存储每个节点的严重问题数
map<string, int> v1;
// 用于存储每个节点的一般问题数
map<string, int> v2;
// 统计超过阈值的树的数量
int res = 0;
// n为节点数量，m为阈值
int n, m;

// 深度优先搜索函数
void dfs(string u) {
    // 遍历当前节点u的所有子节点
    for (string v : edg[u]) {
        dfs(v); // 递归遍历子节点
        v1[u] += v1[v]; // 累加子节点的严重问题数到父节点u
        v2[u] += v2[v]; // 累加子节点的一般问题数到父节点u
        // 如果u为根节点且其计算值超过阈值，则统计该树
        if (u == "*" && v1[v] * 5 + v2[v] * 2 > m) {
            res++;
        }
    }
}

int main() {
    cin >> m >> n; // 输入阈值和节点数量
    for (int i = 0; i < n; i++) {
        string a, b, c; // a为服务节点，b为父节点，c为问题级别
        int d; // d为问题数量
        cin >> a >> b >> c >> d; // 输入节点信息
        // 根据问题级别更新相应的数量
        if (c == "0") {
            v1[a] += d; // 严重问题
        } else {
            v2[a] += d; // 一般问题
        }
        // 构建树的结构
        // 确保每个父节点只记录子节点一次
        if (find(edg[b].begin(), edg[b].end(), a) == edg[b].end()) {
            edg[b].push_back(a); // 将节点a添加为b的子节点
        }
    }

    // 以“*”节点为根开始深度优先搜索
    dfs("*");
    cout << res << endl; // 输出风险树的数量

    return 0;
}

