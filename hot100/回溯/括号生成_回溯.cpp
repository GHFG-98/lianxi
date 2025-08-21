// 引入必要的C++标准库
#include <iostream>  // 用于输入输出操作
#include <vector>    // 用于使用动态数组存储结果
#include <string>    // 用于字符串操作
using namespace std; // 使用标准命名空间

// 回溯函数，用于生成所有有效括号组合
// 参数说明：
// - res: 存储所有有效的括号组合结果
// - s: 当前构建的括号字符串
// - left: 已经使用的左括号数量
// - right: 已经使用的右括号数量
// - n: 需要生成的括号对数
void backtrack(vector<string>& res, string s, int left, int right, int n) {
    // 递归终止条件：如果左右括号数量均达到 n，说明得到一个有效组合
    // 例如：当n=2时，如果left=2且right=2，说明已经生成了"(())"这样的有效组合
    if (left == n && right == n) {
        res.push_back(s); // 将当前生成的有效括号组合添加到结果集中
        return;          // 结束当前递归
    }
    
    // 如果左括号数量小于 n，则可以添加左括号
    // 例如：当前s="(", left=1, right=0, n=2，可以继续添加左括号
    if (left < n)
        backtrack(res, s + "(", left + 1, right, n); // 添加左括号并递归
    
    // 如果右括号数量小于左括号，则可以添加右括号
    // 这是保证括号有效性的关键：右括号数量必须小于左括号数量
    // 例如：当前s="((", left=2, right=0, n=2，可以添加右括号
    if (right < left)
        backtrack(res, s + ")", left, right + 1, n); // 添加右括号并递归
}

// 主函数：程序入口
int main() {
    int n;
    // 读取需要生成的括号对数
    // 例如：输入2，表示需要生成包含2对括号的所有有效组合
    cin >> n;
    
    vector<string> res; // 存储所有有效的括号组合
    
    // 从空字符串开始构造括号组合
    // 初始状态：s="", left=0, right=0
    backtrack(res, "", 0, 0, n);
    
    // 每行输出一个有效括号组合
    // 例如：当n=2时，输出：
    // (())
    // ()()
    for (const auto &s : res) {
        cout << s << endl;
    }
    
    return 0;
}

// 示例执行过程（以n=2为例）：
// 1. 初始调用：backtrack(res, "", 0, 0, 2)
// 2. 添加左括号：backtrack(res, "(", 1, 0, 2)
//    2.1 添加左括号：backtrack(res, "((", 2, 0, 2)
//        2.1.1 添加右括号：backtrack(res, "(()", 2, 1, 2)
//              2.1.1.1 添加右括号：backtrack(res, "(())", 2, 2, 2) -> 添加"(())"到结果
//    2.2 添加右括号：backtrack(res, "()", 1, 1, 2)
//        2.2.1 添加左括号：backtrack(res, "()(", 2, 1, 2)
//              2.2.1.1 添加右括号：backtrack(res, "()()", 2, 2, 2) -> 添加"()()"到结果
// 最终结果：["(())", "()()"]
