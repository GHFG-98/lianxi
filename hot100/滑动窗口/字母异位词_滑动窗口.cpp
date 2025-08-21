#include <iostream> // 引入输入输出流库，用于cin和cout
#include <vector>     // 引入vector库，用于使用动态数组
#include <string>     // 引入string库，用于处理字符串
#include <unordered_map> // 引入unordered_map库，虽然在这个解法中未使用，但可能在其他解法中用到哈希表

using namespace std; // 使用标准命名空间，避免每次使用std::

// 定义解决方案类
class Solution {
public:
    // 寻找字符串s中所有p的字母异位词的起始索引
    // s: 主字符串
    // p: 模式字符串 (要寻找其字母异位词)
    // 返回值: 一个包含所有匹配起始索引的vector
    vector<int> findAnagrams(string s, string p) {
        int sLen = s.size(); // 获取主字符串s的长度
        int pLen = p.size(); // 获取模式字符串p的长度

        // 如果主字符串长度小于模式字符串长度，则不可能包含字母异位词，直接返回空vector
        if (sLen < pLen) return {};

        vector<int> res; // 用于存储结果（匹配的起始索引）
        // 创建两个vector用于存储字符频率，大小为26（对应a-z）
        vector<int> pCount(26, 0); // 存储模式字符串p中各字符的频率
        vector<int> sCount(26, 0); // 存储当前滑动窗口内各字符的频率

        // 初始化：统计模式字符串p和主字符串s的第一个窗口（长度为pLen）的字符频率
        for (int i = 0; i < pLen; i++) {
            pCount[p[i] - 'a']++; // 统计p中字符的频率
            sCount[s[i] - 'a']++; // 统计s第一个窗口中字符的频率
        }

        // 检查第一个窗口是否是p的字母异位词
        // 直接比较两个频率vector是否相等
        if (pCount == sCount) {
            res.push_back(0); // 如果相等，则索引0处是一个匹配
        }

        // 滑动窗口：从索引pLen开始遍历主字符串s
        for (int i = pLen; i < sLen; i++) {
            // 窗口向右滑动一步：
            // 1. 将新进入窗口的字符频率加1
            sCount[s[i] - 'a']++;
            // 2. 将移出窗口的字符频率减1
            sCount[s[i - pLen] - 'a']--;

            // 检查当前窗口的字符频率是否与p的字符频率完全匹配
            if (pCount == sCount) {
                // 如果匹配，则当前窗口是一个字母异位词
                // 计算并记录该窗口的起始索引 (i - pLen + 1)
                res.push_back(i - pLen + 1);
            }
        }

        return res; // 返回包含所有匹配起始索引的vector
    }
};

// 主函数，程序的入口点
int main() {
    string s, p; // 声明两个字符串变量，用于存储输入
    cout << "请输入主字符串 s: "; // 提示用户输入主字符串
    cin >> s; // 从标准输入读取主字符串
    cout << "请输入模式字符串 p: "; // 提示用户输入模式字符串
    cin >> p; // 从标准输入读取模式字符串

    Solution solution; // 创建Solution类的实例
    // 调用findAnagrams方法查找字母异位词，并将结果存储在result中
    vector<int> result = solution.findAnagrams(s, p);

    cout << "找到的字母异位词起始索引: "; // 输出提示信息
    // 遍历结果vector，输出所有找到的起始索引
    for (int idx : result) {
        cout << idx << " "; // 输出索引，并在后面加一个空格
    }
    cout << endl; // 输出换行符

    return 0; // 程序正常结束，返回0
}
