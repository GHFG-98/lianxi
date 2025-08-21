#include <iostream>
#include <vector>
#include <string>

using namespace std;

/**
 * 使用动态规划求解最长有效括号子串的长度
 * 时间复杂度：O(n)，空间复杂度：O(n)
 * 
 * @param s 输入的括号字符串
 * @return 最长有效括号子串的长度
 */
int longestValidParenthesesDP(const string& s) {
    int n = s.size();
    // dp[i] 表示以 s[i] 结尾的最长有效括号子串的长度
    vector<int> dp(n, 0); 
    int max_length = 0;

    // 从第2个字符开始遍历（因为单个字符不可能是有效括号）
    for (int i = 1; i < n; i++) {
        // 只有当当前字符是')'时才可能形成有效括号
        if (s[i] == ')') {
            // 情况1：前一个字符是'('，形成一对有效括号
            if (s[i - 1] == '(') {
                // 如果i>=2，则加上dp[i-2]的值（即前一个有效括号子串的长度）
                // 否则直接加2（即当前这对括号的长度）
                dp[i] = (i >= 2 ? dp[i - 2] : 0) + 2;
            } 
            // 情况2：前一个字符是')'，需要检查是否能形成嵌套的有效括号
            else if (i - dp[i - 1] > 0 && s[i - dp[i - 1] - 1] == '(') {
                // 如果匹配到对应的'('，则当前有效括号长度为：
                // 前一个有效括号长度 + 匹配对之前的有效括号长度 + 2（当前这对括号）
                dp[i] = dp[i - 1] + 
                        (i - dp[i - 1] >= 2 ? dp[i - dp[i - 1] - 2] : 0) + 
                        2;
            }
            // 更新最大长度
            max_length = max(max_length, dp[i]);
        }
    }
    return max_length;
}

/*
示例执行过程（以输入"()(())"为例）：

初始状态：
s = "()(())"
dp = [0, 0, 0, 0, 0, 0]

步骤1：i=1, s[1]=')'
  - 情况1：s[0]='('，形成一对有效括号
  - dp[1] = dp[-1](不存在，视为0) + 2 = 2
  - dp = [0, 2, 0, 0, 0, 0]
  - max_length = 2

步骤2：i=2, s[2]='('
  - 不是')'，跳过

步骤3：i=3, s[3]='('
  - 不是')'，跳过

步骤4：i=4, s[4]=')'
  - 情况1：s[3]='('，形成一对有效括号
  - dp[4] = dp[2](0) + 2 = 2
  - dp = [0, 2, 0, 0, 2, 0]
  - max_length = 2

步骤5：i=5, s[5]=')'
  - 情况2：检查i-dp[4]-1=5-2-1=2, s[2]='('
  - 匹配成功，形成嵌套有效括号
  - dp[5] = dp[4](2) + dp[1](2) + 2 = 6
  - dp = [0, 2, 0, 0, 2, 6]
  - max_length = 6

最终结果：6
*/

int main() {
    string s;
    cout << "请输入括号字符串：";
    cin >> s;
    cout << "最长有效括号子串长度为：" << longestValidParenthesesDP(s) << endl;
    return 0;
}
