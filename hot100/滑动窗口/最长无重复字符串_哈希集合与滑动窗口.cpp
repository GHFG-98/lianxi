#include <iostream>  // 输入输出流库，提供cin/cout等基本I/O功能
#include <unordered_set>  // 哈希集合库，提供O(1)时间复杂度的查找/插入/删除操作

using namespace std;  // 使用标准命名空间，避免使用std::前缀

class Solution {
public:
    /**
     * 查找字符串中最长的无重复字符子串的长度
     * 算法思路：滑动窗口 + 哈希集合
     * 1. 使用哈希集合存储当前窗口中的字符，保证窗口中无重复字符
     * 2. 使用左右指针维护滑动窗口的边界
     * 3. 右指针不断向右扩展，遇到重复字符时左指针右移并移除字符
     * 4. 过程中记录最大窗口长度
     * 
     * 时间复杂度：O(n)，其中n是字符串长度
     * 空间复杂度：O(min(m,n))，其中m是字符集大小，n是字符串长度
     * 
     * @param s 输入的字符串
     * @return 最长无重复字符子串的长度
     */
    int lengthOfLongestSubstring(string s) {
        unordered_set<char> charSet;  // 哈希集合，用于存储窗口内的字符，实现O(1)时间复杂度的查找
        int left = 0;  // 窗口左指针，指向当前窗口的起始位置
        int maxLength = 0;  // 记录最长子串的长度，初始为0

        // 右指针从0开始，不断向右扩展窗口
        // 外层循环遍历字符串中的每个字符，right作为窗口的右边界
        for (int right = 0; right < s.length(); right++) {  // s.length()返回字符串长度
            // 当窗口中已存在当前字符时，需要收缩窗口左边界
            // charSet.find()查找字符是否在集合中，返回迭代器，若找不到则返回charSet.end()
            while (charSet.find(s[right]) != charSet.end()) {  // 如果字符重复
                charSet.erase(s[left]);  // 移除左指针对应的字符，从集合中删除元素
                left++;  // 左指针右移，缩小窗口
            }
            charSet.insert(s[right]);  // 将新字符加入集合，扩大窗口
            // 更新最大长度，使用max函数比较当前窗口长度与之前记录的最大长度
            // right-left+1计算当前窗口的长度
            maxLength = max(maxLength, right - left + 1);  // 更新最大长度
        }

        return maxLength;  // 返回最终结果
    }
};

int main() {
    string s;  // 定义字符串变量s，用于存储输入的字符串
    getline(cin, s);  // 读取一整行输入，包括空格，存入s
    Solution solution;  // 创建Solution类的实例
    cout << solution.lengthOfLongestSubstring(s) << endl;  // 调用方法计算并输出结果，endl表示换行
    return 0;  // 程序正常结束，返回0表示成功
}
