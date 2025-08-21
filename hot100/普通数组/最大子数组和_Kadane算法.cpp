#include <bits/stdc++.h>  // 包含C++标准库中的所有头文件
using namespace std;      // 使用标准命名空间

/*
 * Kadane算法用于解决最大子数组和问题
 * 时间复杂度：O(n)，其中n是数组长度
 * 空间复杂度：O(1)，只使用了常数个变量
 * 
 * 算法思想：
 * 1. 遍历数组，对于每个位置，都有两个选择：
 *    a) 将当前数字加入前面的子数组
 *    b) 以当前数字开始新的子数组
 * 2. 通过比较当前数字和"当前数字+之前的子数组和"来做选择
 * 3. 同时维护一个全局最大和，记录遍历过程中的最大值
 */
class Solution {
public:
    // 计算数组中具有最大和的连续子数组的和
    // 参数：nums - 输入的整数数组（通过引用传递以避免拷贝）
    // 返回值：最大子数组和
    int maxSubArray(vector<int>& nums) {
        // maxSum：记录全局最大子数组和，初始化为最小整数
        // 这样可以处理数组中全是负数的情况
        int maxSum = INT_MIN;
        
        // currentSum：记录当前位置结尾的子数组的最大和
        // 如果currentSum变成负数，则将其重置为0
        int currentSum = 0;

        // 遍历数组中的每个元素
        for (int num : nums) {  // 使用范围for循环，更简洁
            // 对于当前数字，有两个选择：
            // 1. 加入到前面的子数组中(currentSum + num)
            // 2. 自己开始一个新的子数组(num)
            currentSum = max(num, currentSum + num);
            
            // 更新全局最大和
            // 每次都要更新，因为当前的currentSum可能是最大的
            maxSum = max(maxSum, currentSum);
        }

        // 返回找到的最大子数组和
        return maxSum;
    }
};

int main() {
    // 声明变量n用于存储数组长度
    int n;
    cin >> n;  // 从标准输入读取数组长度
    
    // 创建大小为n的vector数组
    // vector是C++标准库提供的动态数组，可以自动管理内存
    vector<int> nums(n);
    
    // 读取数组元素
    for (int i = 0; i < n; i++) {
        cin >> nums[i];  // 依次读入n个整数
    }

    // 创建Solution对象并调用maxSubArray方法求解
    Solution solution;
    // 输出最大子数组和
    cout << solution.maxSubArray(nums) << endl;

    return 0;  // 程序正常结束
}
