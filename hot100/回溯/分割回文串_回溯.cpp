// 引入必要的C++标准库
#include <iostream>  // 用于输入输出操作
#include <vector>    // 用于使用动态数组存储结果
#include <string>    // 用于字符串操作
using namespace std; // 使用标准命名空间

// 判断字符串是否是回文串的辅助函数
// 回文串：正着读和倒着读都一样的字符串，如"aba"、"abba"
bool isPalindrome(const string& s) {
    int left = 0, right = s.length() - 1;  // 定义左右指针，分别指向字符串的开始和结束
    while (left < right) {  // 当左指针小于右指针时继续比较
        if (s[left] != s[right]) {  // 如果对应位置的字符不相等，则不是回文串
            return false;
        }
        left++;   // 左指针向右移动
        right--;  // 右指针向左移动
    }
    return true;  // 所有对应位置的字符都相等，是回文串
}

// 回溯函数，用于生成所有可能的回文串分割方案
// 参数说明：
// - s: 原始字符串
// - start: 当前处理的起始位置
// - path: 当前已经找到的回文子串路径
// - result: 存储所有合法的分割方案
void backtrack(const string& s, int start, vector<string>& path, vector<vector<string>>& result) {
    // 递归终止条件：如果起始位置已经到达字符串末尾，说明已经完成一种分割方案
    if (start == s.length()) {
        result.push_back(path);  // 将当前路径添加到结果集中
        return;  // 结束当前递归
    }
    
    // 尝试从start开始，将字符串分割成不同长度的子串
    for (int end = start + 1; end <= s.length(); end++) {
        // 截取从start到end-1的子串
        string substr = s.substr(start, end - start);
        
        // 如果截取的子串是回文串，则可以作为一个分割点
        if (isPalindrome(substr)) {
            path.push_back(substr);  // 将当前回文子串加入路径
            backtrack(s, end, path, result);  // 递归处理剩余部分
            path.pop_back();  // 回溯，移除最后添加的子串，尝试其他可能的分割方案
        }
    }
}

// 主函数：分割回文串
// 返回字符串s的所有可能的回文串分割方案
vector<vector<string>> partition(string s) {
    vector<vector<string>> result;  // 存储所有分割方案的结果集
    vector<string> path;  // 存储当前的分割路径
    backtrack(s, 0, path, result);  // 调用回溯函数生成所有方案
    return result;  // 返回结果集
}

// 主函数：程序入口
int main() {
    string s;  // 定义输入字符串
    cin >> s;  // 读取输入
    
    // 调用partition函数获取所有分割方案
    vector<vector<string>> result = partition(s);
    
    // 输出所有分割方案
    for (const auto& res : result) {  // 遍历每个分割方案
        for (const auto& str : res) {  // 遍历方案中的每个回文子串
            cout << str << " ";  // 输出子串，用空格分隔
        }
        cout << endl;  // 每个方案输出完后换行
    }
    return 0;  // 程序正常结束
}

// 示例执行过程（以输入"aab"为例）：
// 
// 1. 初始调用：backtrack("aab", 0, [], [])
//    - 从索引0开始尝试不同长度的子串
//    
// 2. 尝试子串"a"（索引0到0）：
//    2.1 "a"是回文串，path = ["a"]，递归调用backtrack("aab", 1, ["a"], [])
//        - 从索引1开始尝试不同长度的子串
//        
//        2.1.1 尝试子串"a"（索引1到1）：
//              "a"是回文串，path = ["a", "a"]，递归调用backtrack("aab", 2, ["a", "a"], [])
//              - 从索引2开始尝试不同长度的子串
//              
//              2.1.1.1 尝试子串"b"（索引2到2）：
//                      "b"是回文串，path = ["a", "a", "b"]，递归调用backtrack("aab", 3, ["a", "a", "b"], [])
//                      - 此时start=3等于s.length()=3，满足终止条件
//                      - 将["a", "a", "b"]添加到结果集，result = [["a", "a", "b"]]
//                      - 回溯，移除"b"，path = ["a", "a"]
//              - 回溯，移除"a"，path = ["a"]
//        
//        2.1.2 尝试子串"ab"（索引1到2）：
//              "ab"不是回文串，跳过
//        
//        - 回溯，移除"a"，path = []
//    
// 3. 尝试子串"aa"（索引0到1）：
//    3.1 "aa"是回文串，path = ["aa"]，递归调用backtrack("aab", 2, ["aa"], [["a", "a", "b"]])
//        - 从索引2开始尝试不同长度的子串
//        
//        3.1.1 尝试子串"b"（索引2到2）：
//              "b"是回文串，path = ["aa", "b"]，递归调用backtrack("aab", 3, ["aa", "b"], [["a", "a", "b"]])
//              - 此时start=3等于s.length()=3，满足终止条件
//              - 将["aa", "b"]添加到结果集，result = [["a", "a", "b"], ["aa", "b"]]
//              - 回溯，移除"b"，path = ["aa"]
//        - 回溯，移除"aa"，path = []
//    
// 4. 尝试子串"aab"（索引0到2）：
//    4.1 "aab"不是回文串，跳过
//    
// 最终结果：[["a", "a", "b"], ["aa", "b"]]
