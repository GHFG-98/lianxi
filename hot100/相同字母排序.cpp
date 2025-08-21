// 包含C++标准库的头文件，bits/stdc++.h包含了常用的C++标准库头文件
#include <bits/stdc++.h>
// 使用标准命名空间，这样就不需要在使用标准库中的类和函数时加上std::前缀
using namespace std;
 
// 定义Solution类，用于解决字母异位词分组问题
class Solution {
public:
    // 成员函数，接收一个字符串数组的引用作为参数，返回二维字符串数组
    // vector<vector<string>>表示字符串数组的数组，用于存储分组结果
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        // 声明一个无序哈希表，用于存储分组信息
        // key是排序后的字符串（作为标识符），value是原始字符串的列表
        // unordered_map的查找、插入操作的平均时间复杂度是O(1)
        unordered_map<string, vector<string>> mp;

        // 使用基于范围的for循环遍历输入的字符串数组
        // string&表示使用引用，避免字符串拷贝，提高效率
        for (auto& str : strs) {
            // 创建字符串的副本作为键
            string key = str;
            // 对键字符串进行字母排序
            // sort函数来自algorithm库，对字符串中的字符按ASCII码排序
            sort(key.begin(), key.end());
            // 将原始字符串添加到对应键的字符串列表中
            // emplace_back比push_back更高效，因为它直接在容器中构造元素
            mp[key].push_back(str);
        }

        // 创建结果数组，用于存储分组后的结果
        vector<vector<string>> ans;
        // 使用基于范围的for循环遍历哈希表
        // pair包含键值对，这里我们只需要值部分
        for (const auto& pair : mp) {
            // 将哈希表中的每个字符串列表添加到结果数组中
            ans.push_back(pair.second);
        }
        return ans;
    }
};
 
int main() {
    // 声明变量n，用于存储输入的字符串数量
    int n;
    // 从标准输入读取字符串数量
    cin >> n;

    // 创建大小为n的字符串数组，用于存储输入的字符串
    // vector<string>是字符串的动态数组
    vector<string> strs(n);
    // 使用for循环读取n个字符串
    for (int i = 0; i < n; i++) {
        cin >> strs[i];
    }

    // 创建Solution类的实例
    Solution s;
    // 调用groupAnagrams函数处理字符串数组
    // auto关键字用于自动推导变量类型
    auto ans = s.groupAnagrams(strs);

    // 使用嵌套的基于范围的for循环输出结果
    // 外层循环遍历每个分组
    for (const auto& group : ans) {
        bool first = true;
        // 内层循环遍历每个分组中的字符串
        for (const auto& word : group) {
            if (!first) cout << " ";
            cout << word;
            first = false;
        }
        cout << endl;
    }
    return 0;
}
