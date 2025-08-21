#include <iostream>
#include <vector>
#include <string>

using namespace std;

/**
 * 使用动态规划求解最长回文子串
 * 时间复杂度：O(n²)，空间复杂度：O(n²)
 * 
 * @param s 输入字符串
 * @return 最长回文子串
 */
string longestPalindromeDP(string s) {
    int n = s.size();
    if (n == 0) return "";  // 空字符串直接返回

    // DP数组：dp[i][j]表示s[i..j]是否是回文
    vector<vector<bool>> dp(n, vector<bool>(n, false));
    int start = 0, maxLength = 1;  // 记录最长回文子串的起始索引和长度

    // 示例执行过程（以输入"babad"为例）：
    // 1. 初始化所有单个字符为回文
    //    dp[0][0]=true, dp[1][1]=true, ..., dp[4][4]=true
    for (int i = 0; i < n; i++) {
        dp[i][i] = true;  // 单个字符总是回文
    }

    // 2. 处理长度为2的子串
    //    dp[0][1]=(s[0]==s[1])=('b'=='a')=false
    //    dp[1][2]=('a'=='b')=false
    //    dp[2][3]=('b'=='a')=false
    //    dp[3][4]=('a'=='d')=false
    for (int i = 0; i < n - 1; i++) {
        if (s[i] == s[i + 1]) {
            dp[i][i + 1] = true;
            start = i;
            maxLength = 2;
        }
    }

    // 3. 处理长度大于2的子串
    for (int length = 3; length <= n; length++) {  // 子串长度从3开始
        for (int i = 0; i <= n - length; i++) {   // 遍历起始索引
            int j = i + length - 1;  // 计算子串的结束索引
            
            // 状态转移方程：
            // 当首尾字符相等且内部子串是回文时，当前子串是回文
            if (s[i] == s[j] && dp[i + 1][j - 1]) {
                dp[i][j] = true;
                if (length > maxLength) {  // 更新最长回文
                    start = i;
                    maxLength = length;
                }
            }
            
            // 示例继续（length=3）：
            // dp[0][2]=('b'=='b' && dp[1][1])=true
            //   -> start=0, maxLength=3 ("bab")
            // dp[1][3]=('a'=='a' && dp[2][2])=true
            //   -> start=1, maxLength=3 ("aba")
            // dp[2][4]=('b'=='d')=false
        }
    }
    return s.substr(start, maxLength);  // 返回最长回文子串
}

/*
最终DP数组状态（"babad"示例）：
   b a b a d
b [T F T F F]
a [  T F T F]
b [    T F F]
a [      T F]
d [        T]

最长回文子串可以是"bab"或"aba"
*/

int main() {
    string s;
    cin >> s;  // 读取输入字符串
    cout << longestPalindromeDP(s) << endl;  // 输出最长回文子串
    return 0;
}
