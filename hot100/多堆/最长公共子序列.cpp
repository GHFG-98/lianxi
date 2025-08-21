#include <iostream>
#include <vector>
#include <string>
#include <iostream>

using namespace std;

/*
 * 求解两个字符串的最长公共子序列(LCS)长度
 * 参数:
 *   text1 - 第一个输入字符串
 *   text2 - 第二个输入字符串
 * 返回值: 最长公共子序列的长度
 * 算法思想: 动态规划
 *   1. 定义dp[i][j]表示text1前i个字符和text2前j个字符的LCS长度
 *   2. 状态转移方程:
 *      - 当text1[i-1] == text2[j-1]时: dp[i][j] = dp[i-1][j-1] + 1
 *      - 否则: dp[i][j] = max(dp[i-1][j], dp[i][j-1])
 * 时间复杂度: O(m*n)
 * 空间复杂度: O(m*n)
 */
int longestCommonSubsequence(string text1, string text2) {
    int m = text1.size(), n = text2.size();
    
    // 初始化DP数组，多一行一列用于边界条件处理
    // dp[i][j]表示text1前i个字符和text2前j个字符的LCS长度
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));

    // 动态规划填表
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (text1[i - 1] == text2[j - 1]) {
                // 当前字符匹配，LCS长度+1
                dp[i][j] = dp[i - 1][j - 1] + 1;
            } else {
                // 当前字符不匹配，取左边或上边的最大值
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
            }
        }
    }
    
    return dp[m][n]; // 返回最终结果
}

/*
 * 示例执行过程（以text1="abcde", text2="ace"为例）：
 * 1. 初始化dp数组(6x4，全0):
 *      a c e
 *    0 0 0 0
 * a 0 0 0 0
 * b 0 0 0 0
 * c 0 0 0 0
 * d 0 0 0 0
 * e 0 0 0 0
 *
 * 2. 填表过程:
 *    - dp[1][1] = ('a'=='a') => dp[0][0]+1 = 1
 *    - dp[1][2] = ('a'!='c') => max(dp[0][2],dp[1][1]) = 1
 *    - dp[1][3] = ('a'!='e') => max(dp[0][3],dp[1][2]) = 1
 *    - dp[2][1] = ('b'!='a') => max(dp[1][1],dp[2][0]) = 1
 *    - dp[2][2] = ('b'!='c') => max(dp[1][2],dp[2][1]) = 1
 *    - dp[3][2] = ('c'=='c') => dp[2][1]+1 = 2
 *    - ...
 *    - dp[5][3] = ('e'=='e') => dp[4][2]+1 = 3
 *
 * 3. 最终dp数组:
 *      a c e
 *    0 0 0 0
 * a 0 1 1 1
 * b 0 1 1 1
 * c 0 1 2 2
 * d 0 1 2 2
 * e 0 1 2 3
 *
 * 4. 返回结果: dp[5][3] = 3 (LCS为"ace")
 */

int main() {
    string text1, text2;
    cout << "请输入第一个字符串: ";
    cin >> text1;
    cout << "请输入第二个字符串: ";
    cin >> text2;
    
    int result = longestCommonSubsequence(text1, text2);
    cout << "最长公共子序列长度为: " << result << endl;
    
    return 0;
}
