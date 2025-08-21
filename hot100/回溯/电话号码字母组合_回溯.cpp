// 引入必要的 C++ 标准库
#include <iostream>     // 用于输入输出操作
#include <vector>      // 用于使用动态数组
#include <unordered_map>  // 用于使用哈希映射
using namespace std;    // 使用标准命名空间

// 定义电话键盘映射关系
// 例如：按键 2 对应字母 "abc"，按键 3 对应字母 "def" 等
unordered_map<char, string> phone_map = {
    {'2', "abc"}, {'3', "def"}, {'4', "ghi"}, {'5', "jkl"},
    {'6', "mno"}, {'7', "pqrs"}, {'8', "tuv"}, {'9', "wxyz"}
};

// 主要函数：生成所有可能的字母组合
// 参数 digits: 输入的数字字符串，例如 "23"
// 返回值: 所有可能的字母组合，例如 ["ad", "ae", "af", "bd", "be", "bf", "cd", "ce", "cf"]
vector<string> letterCombinations(string digits) {
    // 处理边界情况：如果输入为空，返回空列表
    if (digits.empty()) {
        return {};
    }

    // 初始化结果列表，从空字符串开始
    // 这样可以方便后续字母的追加操作
    vector<string> result = {""}; 

    // 遍历输入的每个数字
    // 例如：输入 "23"，先处理 '2'，再处理 '3'
    for (char digit : digits) {
        // 获取当前数字对应的字母字符串
        // 例如：'2' 对应 "abc"
        string letters = phone_map[digit];

        // 创建临时向量，用于存储新的组合
        vector<string> temp;

        // 遍历当前已有的所有组合
        // 第一次循环时，result 只包含 [""]
        for (const string& prefix : result) {
            // 遍历当前数字对应的每个字母
            // 例如：对于 '2'，遍历 'a', 'b', 'c'
            for (char letter : letters) {
                // 将当前字母追加到已有组合后面，形成新的组合
                // 例如："" + 'a' = "a"
                temp.push_back(prefix + letter);
            }
        }
        // 用新生成的组合更新结果列表
        result = temp;
    }

    // 返回所有可能的字母组合
    return result;
}

// 主函数：程序入口
int main() {
    string digits;
    // 从标准输入读取数字字符串
    // 例如：输入 "23" 回车
    getline(cin, digits);

    // 调用函数生成所有可能的字母组合
    vector<string> combinations = letterCombinations(digits);

    // 输出所有组合，每个组合之间用空格分隔
    // 例如：输入 "23" 会输出：ad ae af bd be bf cd ce cf
    for (const string& comb : combinations) {
        cout << comb << " ";
    }
    // 输出换行符
    cout << endl;

    return 0;
}
