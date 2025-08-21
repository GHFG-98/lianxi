// 引入所有必要的C++标准库头文件
#include <bits/stdc++.h>
using namespace std;

int n;                     // 图片数量
int a[1000][1000];        // 相似度矩阵，a[i][j]表示图片i和图片j之间的相似度
bool visited[1000];       // 访问标记数组，记录图片是否已被访问
vector<int> group;        // 当前正在处理的相似类别中的图片
int group_sum;            // 当前相似类别的相似度之和
vector<int> ans;          // 存储所有相似类别的相似度之和

// 深度优先搜索函数，用于构建相似类别
// x: 当前正在访问的图片编号
void dfs(int x) {
    visited[x] = true;     // 标记当前图片已访问
    group.push_back(x);    // 将当前图片加入当前相似类别
    
    // 遍历所有图片，寻找与当前图片相似的图片
    for (int i = 1; i <= n; ++i) {
        // 如果图片i未被访问且与当前图片x相似
        if (!visited[i] && a[x][i] != 0) {
            dfs(i);  // 递归访问图片i
        }
    }
}

// 计算当前相似类别的相似度总和
void calculate_group_sum() {
    group_sum = 0;
    // 遍历当前类别中的所有图片对
    for (int i = 0; i < group.size(); ++i) {
        for (int j = i + 1; j < group.size(); ++j) {
            int x = group[i], y = group[j];
            // 累加相似度并清零已使用的相似度值
            group_sum += a[x][y];
            a[x][y] = a[y][x] = 0;
        }
    }
    // 如果当前类别的相似度之和大于0，将其加入答案数组
    if (group_sum > 0) {
        ans.push_back(group_sum);
    }
}

int main() {
    std::ios::sync_with_stdio(false);  // 关闭同步流，加快输入输出速度
    cin >> n;  // 读入图片数量

    // 读取相似度矩阵
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            cin >> a[i][j];
        }
    }

    // 初始化访问标记数组
    memset(visited, false, sizeof(visited));

    // 遍历所有未访问的图片，构建相似类别
    for (int i = 1; i <= n; ++i) {
        if (!visited[i]) {
            group.clear();        // 清空当前相似类别
            dfs(i);              // 深度优先搜索构建相似类别
            calculate_group_sum();  // 计算当前类别的相似度之和
        }
    }

    // 对相似度之和进行降序排序
    sort(ans.begin(), ans.end(), greater<int>());

    // 输出所有相似类别的相似度之和
    for (int sum : ans) {
        cout << sum << " ";
    }

    return 0;
}