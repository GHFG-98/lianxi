#include <iostream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

// 使用 Solution 类包装功能函数，符合 LeetCode 风格
class Solution {
public:
    /*
     * 求解网格中从左上角到右下角的最小路径和
     * 参数: grid - 二维网格，每个元素表示该位置的路径成本
     * 返回值: 最小路径和
     * 算法思想: 动态规划
     *   1. 定义dp[i][j]表示从(0,0)到(i,j)的最小路径和
     *   2. 初始化: dp[0][0] = grid[0][0]
     *   3. 状态转移方程:
     *      - 第一行和第一列只能从左边或上边到达
     *      - 其他位置: dp[i][j] = min(dp[i-1][j], dp[i][j-1]) + grid[i][j]
     * 时间复杂度: O(m*n)
     * 空间复杂度: O(m*n)
     */
    int minPathSum(vector<vector<int>>& grid) {
        int m = grid.size();          // 网格行数
        int n = grid[0].size();       // 网格列数
        
        // 定义动态规划数组，dp[i][j]表示从(0,0)到(i,j)的最小路径和
        vector<vector<int>> dp(m, vector<int>(n, 0));
        
        // 起点初始化，最小路径和就是起点本身的值
        dp[0][0] = grid[0][0];

        // 初始化第一列，只能从上往下走
        for (int i = 1; i < m; i++) {
            dp[i][0] = dp[i-1][0] + grid[i][0];
        }
        
        // 初始化第一行，只能从左往右走
        for (int j = 1; j < n; j++) {
            dp[0][j] = dp[0][j-1] + grid[0][j];
        }
        
        // 动态规划状态转移
        // 对于其他位置，可以从上方或左方到达，取较小值加上当前格子的值
        for (int i = 1; i < m; i++) {
            for (int j = 1; j < n; j++) {
                dp[i][j] = min(dp[i-1][j], dp[i][j-1]) + grid[i][j];
            }
        }
        
        // 返回终点的最小路径和
        return dp[m-1][n-1];
    }
};

/*
 * 示例执行过程（以 grid = [[1,3,1],[1,5,1],[4,2,1]] 为例）：
 * 1. 初始化:
 *    - dp[0][0] = grid[0][0] = 1
 *    - 初始化第一列:
 *      dp[1][0] = dp[0][0] + grid[1][0] = 1 + 1 = 2
 *      dp[2][0] = dp[1][0] + grid[2][0] = 2 + 4 = 6
 *    - 初始化第一行:
 *      dp[0][1] = dp[0][0] + grid[0][1] = 1 + 3 = 4
 *      dp[0][2] = dp[0][1] + grid[0][2] = 4 + 1 = 5
 *    - 初始dp数组:
 *      [[1,4,5],
 *       [2,0,0],
 *       [6,0,0]]
 *
 * 2. 状态转移:
 *    - dp[1][1] = min(dp[0][1], dp[1][0]) + grid[1][1] = min(4,2) + 5 = 7
 *    - dp[1][2] = min(dp[0][2], dp[1][1]) + grid[1][2] = min(5,7) + 1 = 6
 *    - dp[2][1] = min(dp[1][1], dp[2][0]) + grid[2][1] = min(7,6) + 2 = 8
 *    - dp[2][2] = min(dp[1][2], dp[2][1]) + grid[2][2] = min(6,8) + 1 = 7
 *    - 最终dp数组:
 *      [[1,4,5],
 *       [2,7,6],
 *       [6,8,7]]
 *
 * 3. 返回结果: dp[2][2] = 7
 *    最小路径和为7，路径可以是: 1→1→4→2→1 或 1→1→1→1→1→1
 */

int main() {
    vector<vector<int>> grid;  // 存放输入的网格
    string line;
    // 使用 getline 读取每一行输入，适应 ACM 模式
    while(getline(cin, line)){
        if(line.empty()) continue;
        stringstream ss(line);
        vector<int> row;
        int x;
        // 解析一行中的数字
        while(ss >> x){
            row.push_back(x);
        }
        if(!row.empty()){
            grid.push_back(row);
        }
    }
    if(grid.empty()) return 0;
    Solution sol;
    // 输出结果
    cout << sol.minPathSum(grid) << endl;
    return 0;
}
