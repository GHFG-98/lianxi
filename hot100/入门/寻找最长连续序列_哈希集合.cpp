#include <iostream>  // 输入输出流库，提供cin/cout等基本I/O功能
#include <unordered_set>  // 哈希集合库，提供O(1)时间复杂度的查找操作
#include <vector>  // 动态数组库，提供可变大小数组功能

using namespace std;  // 使用标准命名空间，避免std::前缀

class Solution {
public:
    /**
     * 查找最长连续序列的长度
     * 算法思路：
     * 1. 使用哈希集合存储所有数字，实现O(1)时间复杂度的查找
     * 2. 遍历每个数字，只处理可能是连续序列起点的数字
     * 3. 对于每个起点数字，向后查找连续的数字序列
     * 4. 更新记录的最长连续序列长度
     * 
     * @param nums 输入的整数数组
     * @return 最长连续序列的长度
     */
    int longestConsecutive(vector<int>& nums) {
        if (nums.empty()) return 0;  // 边界条件处理：空数组直接返回0

        // 将数组元素存入哈希集合，利用哈希集合的O(1)查找特性
        // unordered_set基于哈希表实现，插入和查找的平均时间复杂度为O(1)
        unordered_set<int> numSet(nums.begin(), nums.end());
        
        int longestStreak = 0;  // 记录最长连续序列长度

        // 使用范围for循环遍历哈希集合中的每个元素
        // 语法说明：for(类型 变量 : 容器) 是C++11引入的简化遍历语法
        for (int num : numSet) {
            // 判断当前数字是否为连续序列的起点
            // 如果num-1不存在于集合中，说明num是一个序列起点
            if (numSet.find(num - 1) == numSet.end()) {
                int currentNum = num;  // 当前检查的数字
                int currentStreak = 1;  // 当前连续序列长度

                // 向后查找连续的数字序列
                // while循环会一直执行，直到条件不满足
                while (numSet.find(currentNum + 1) != numSet.end()) {
                    currentNum += 1;  // 检查下一个数字
                    currentStreak += 1;  // 增加当前序列长度
                }

                // 使用max函数比较并更新最长序列长度
                // max是<algorithm>中的函数，但通过<iostream>间接引入
                longestStreak = max(longestStreak, currentStreak);
            }
        }

        return longestStreak;  // 返回最终结果
    }
};

int main() {
    // 读取数组长度n
    // cin是标准输入流对象，>>是流提取运算符
    int n;
    cin >> n;
    
    // 创建大小为n的vector数组
    // vector是动态数组，会在堆上分配连续内存
    vector<int> nums(n);
    
    // 读取数组元素
    for (int i = 0; i < n; i++) {
        cin >> nums[i];  // 使用下标访问vector元素
    }

    // 创建Solution对象并调用最长连续序列函数
    Solution solution;  // 实例化Solution类
    // cout是标准输出流对象，<<是流插入运算符
    // endl是换行符，并会刷新输出缓冲区
    cout << solution.longestConsecutive(nums) << endl;

    return 0;  // 程序正常结束，返回0表示成功
}
