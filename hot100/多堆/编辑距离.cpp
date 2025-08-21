#include <iostream>
#include <vector>
#include <string>

using namespace std;

/**
 * 计算两个字符串之间的最小编辑距离
 * 编辑距离是指将一个字符串转换成另一个字符串所需的最少操作次数
 * 允许的操作包括：插入、删除、替换字符
 * 
 * @param word1 第一个字符串
 * @param word2 第二个字符串
 * @return 最小编辑距离
 */
int minEditDistance(string word1, string word2) {
    int m = word1.size(), n = word2.size();
    
    // 初始化 DP 数组
    // dp[i][j] 表示 word1[0..i-1] 和 word2[0..j-1] 的最小编辑距离
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));

    // 处理边界情况
    // 示例：当 word2 为空字符串时，只能通过删除操作转换
    for (int i = 0; i <= m; i++) {
        dp[i][0] = i; // word1[0:i] 变为空字符串，需要删除 i 次
    }
    // 示例：当 word1 为空字符串时，只能通过插入操作转换
    for (int j = 0; j <= n; j++) {
        dp[0][j] = j; // 空字符串变为 word2[0:j]，需要插入 j 次
    }

    // 填充 DP 表
    // 示例执行过程（以 word1="horse", word2="ros" 为例）：
    // 1. 比较 'h' 和 'r' -> 不匹配 -> 取左(删除)、上(插入)、左上(替换)的最小值+1
    // 2. 比较 'h' 和 'o' -> 不匹配 -> 同上
    // 3. 当比较 'o' 和 'o' -> 匹配 -> 直接取左上角值
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (word1[i - 1] == word2[j - 1]) {
                // 当前字符相同，不需要操作，继承前一个状态
                dp[i][j] = dp[i - 1][j - 1];
            } else {
                // 当前字符不同，取三种操作中的最小值+1
                dp[i][j] = min({dp[i - 1][j],    // 删除：删除word1[i-1]
                                dp[i][j - 1],    // 插入：插入word2[j-1]
                                dp[i - 1][j - 1] // 替换：将word1[i-1]替换为word2[j-1]
                               }) + 1;
            }
        }
    }
    return dp[m][n]; // 返回右下角的值，即整个字符串的最小编辑距离
}

int main() {
    string word1, word2;
    cout << "请输入第一个字符串：";
    cin >> word1;
    cout << "请输入第二个字符串：";
    cin >> word2;
    
    // 示例测试用例
    // 输入: horse ros
    // DP表填充过程:
    //   r o s
    // h 1 1 2
    // o 2 1 2
    // r 2 2 2
    // s 3 3 2
    // e 4 4 3
    // 输出: 3 (删除h, 删除r, 替换e->s)
    
    cout << "最小编辑距离为: " << minEditDistance(word1, word2) << endl;
    return 0;
}
