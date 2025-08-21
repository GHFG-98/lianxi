#include<bits/stdc++.h>
using namespace std;

// 存储DFS遍历路径
vector<int> path;

// 邻接表表示的树结构，tree[i]存储节点i的所有邻接节点
vector<vector<int>> tree;

// 父节点数组（虽然声明了但实际未使用）
vector<int> father;

/**
 * 深度优先搜索(DFS)遍历树结构
 * @param kid 当前处理的子节点
 * @param father 当前节点的父节点（用于避免回溯）
 */
void dfs(int kid, int father) {   
    path.push_back(kid);  // 将当前节点加入遍历路径
    
    // 遍历当前节点的所有邻接节点
    for(const auto & cur : tree[kid]) {
        // 避免回溯到父节点
        if(cur != father) {
            dfs(cur, kid);  // 递归处理子节点
        }
    }
}

int main() {   
    int scale, op;  // scale:节点数量 op:输入方式
    cin >> scale >> op;
    
    // 初始化树结构，预留scale+1个位置（节点编号从1开始）
    tree.resize(scale + 1);
    
    // 输入方式1：输入每条边的两个端点
    if (op == 1) {
        int u, v;  // 边的两个端点
        // 树有scale-1条边
        for (int i = 0; i < scale - 1; i++) {
            cin >> u >> v;
            // 无向图，双向添加边
            tree[u].push_back(v);
            tree[v].push_back(u);
        }
    }
    // 输入方式2：输入每个节点的父节点
    else if (op == 2) {
        int num;  // 父节点编号
        // 节点编号从1到scale
        for (int i = 1; i <= scale; i++) {
            cin >> num;
            // 0表示没有父节点（根节点）
            if(num != 0) {
                // 双向添加边
                tree[i].push_back(num);
                tree[num].push_back(i);
            }
        }
    }
    
    // 对每个节点的邻接表进行排序，确保遍历顺序一致
    for(int i = 1; i <= scale; i++) {
        sort(tree[i].begin(), tree[i].end());
    }

    // 从根节点1开始DFS遍历，初始父节点设为0（表示没有父节点）
    dfs(1, 0);

    // 输出DFS遍历路径
    for(size_t i = 0; i < path.size(); i++) {
        if (i > 0) cout << ' ';  // 节点间用空格分隔
        cout << path[i];  // 输出节点编号
    }
    return 0;
}