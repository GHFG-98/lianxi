// 引入 C++ 标准库，用于输入输出操作
#include <iostream>
// 引入 C++ 标准库，用于使用 vector（动态数组）
#include <vector>
// 引入 C++ 标准库，用于使用 queue（队列）
#include <queue>
// 引入 C++ 标准库，用于使用 tuple（元组）
#include <tuple>

// 使用 std 命名空间，这样就不需要在每次使用标准库函数或类时都写 std::
using namespace std;

// 定义一个名为 Solution 的类，通常用于封装解题方法
class Solution {
public:
    // 定义一个公开成员函数 orangesRotting，接收一个二维整数向量 grid 的引用作为参数
    // grid 表示橘子网格，0 代表空地，1 代表新鲜橘子，2 代表腐烂橘子
    // 函数返回所有新鲜橘子都腐烂所需的最短时间，如果不可能则返回 -1
    int orangesRotting(vector<vector<int>>& grid) {
        // 获取网格的行数 n 和列数 m
        int n = grid.size(); // grid.size() 返回网格的行数
        int m = grid[0].size(); // grid[0].size() 返回网格第一行的列数，假设网格非空且所有行长度相同

        // 创建一个队列 q，用于存储待处理的腐烂橘子及其腐烂时间
        // tuple<int, int, int> 表示队列中存储的元素是包含三个整数的元组：(行坐标, 列坐标, 腐烂时间)
        queue<tuple<int, int, int>> q;
        // 初始化新鲜橘子的数量
        int freshCount = 0;

        // 第一次遍历网格：
        // 1. 找到所有初始状态就腐烂的橘子 (值为 2)，将它们加入队列 q，初始时间设为 0
        // 2. 统计所有新鲜橘子 (值为 1) 的数量
        for (int i = 0; i < n; i++) { // 遍历每一行
            for (int j = 0; j < m; j++) { // 遍历每一列
                if (grid[i][j] == 2) { // 如果当前位置是腐烂橘子
                    q.push({i, j, 0}); // 将其坐标 (i, j) 和时间 0 加入队列
                } else if (grid[i][j] == 1) { // 如果当前位置是新鲜橘子
                    freshCount++; // 新鲜橘子数量加 1
                }
            }
        }

        // 如果初始状态就没有新鲜橘子，那么不需要时间，直接返回 0
        if (freshCount == 0) return 0;

        // 定义四个方向的偏移量，用于查找相邻的格子
        // (-1, 0) 代表上，(1, 0) 代表下，(0, -1) 代表左，(0, 1) 代表右
        vector<pair<int, int>> directions = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        // 初始化总耗时
        int minutes = 0;

        // 开始广度优先搜索 (BFS)
        // BFS 的核心思想是逐层扩展，模拟腐烂过程
        // 队列 q 中存储的是当前这一分钟刚刚腐烂的橘子
        while (!q.empty()) { // 当队列不为空时，说明还有腐烂的橘子可以影响周围
            // 取出队首的腐烂橘子信息：行坐标 x, 列坐标 y, 腐烂时间 time
            auto [x, y, time] = q.front();
            // 将队首元素弹出
            q.pop();
            // 更新当前记录的最大时间
            // 因为 BFS 是按层进行的，最后出队的橘子的时间就是所有橘子腐烂所需的最短时间
            minutes = time;

            // 遍历当前腐烂橘子 (x, y) 的四个相邻方向
            for (auto [dx, dy] : directions) {
                // 计算相邻格子的坐标 (nx, ny)
                int nx = x + dx, ny = y + dy;

                // 检查相邻格子坐标是否有效（在网格范围内）并且该格子是新鲜橘子 (值为 1)
                if (nx >= 0 && nx < n && ny >= 0 && ny < m && grid[nx][ny] == 1) {
                    // 如果是有效的新鲜橘子，则将其变为腐烂橘子
                    grid[nx][ny] = 2;
                    // 将这个新腐烂的橘子加入队列，其腐烂时间是当前橘子的时间 + 1
                    q.push({nx, ny, time + 1});
                    // 新鲜橘子的数量减 1
                    freshCount--;
                }
            }
        }

        // BFS结束后，检查是否还有新鲜橘子剩下
        // 如果 freshCount > 0，说明有些新鲜橘子无法被腐烂（例如被空地隔开），返回 -1
        // 否则，所有新鲜橘子都已被腐烂，返回最后记录的时间 minutes
        return freshCount > 0 ? -1 : minutes;
    }
};

// 主函数，程序的入口点
int main() {
    // 声明网格的行数 n 和列数 m
    int n, m;
    // 从标准输入读取行数 n 和列数 m
    // 例如，输入: 3 3
    cin >> n >> m;
    // 创建一个 n 行 m 列的二维向量 grid，并用 0 初始化（虽然会被后续输入覆盖）
    vector<vector<int>> grid(n, vector<int>(m));

    // 从标准输入读取网格的具体内容
    // 例如，输入:
    // 2 1 1
    // 1 1 0
    // 0 1 1
    for (int i = 0; i < n; i++) // 遍历每一行
        for (int j = 0; j < m; j++) // 遍历每一列
            cin >> grid[i][j]; // 读取当前格子的值

    // 创建 Solution 类的一个实例（对象）
    Solution solution;
    // 调用 solution 对象的 orangesRotting 方法，传入 grid 作为参数，计算结果
    // 并将结果输出到标准输出
    // 对于上面的例子，输出应为 4
    cout << solution.orangesRotting(grid) << endl;

    // main 函数返回 0，表示程序正常结束
    return 0;
}
