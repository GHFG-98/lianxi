// 包含必要的头文件
#include <iostream>     // 用于输入输出
#include <unordered_map>  // 用于哈希表
#include <vector>      // 用于动态数组
 
using namespace std;  // 使用标准命名空间
 
// 定义解决方案类
class Solution {
public:
    // twoSum函数：寻找数组中和为目标值的两个数的下标
    // 参数说明：
    // nums: 输入数组，使用引用传递避免拷贝，提高效率
    // target: 目标和
    // 返回值：包含两个数字下标的vector
    vector<int> twoSum(vector<int>& nums, int target) {
        // 创建哈希表，键为数组元素，值为元素下标
        // unordered_map是C++11引入的无序哈希表，查找效率为O(1)
        unordered_map<int, int> numToIndex;

        // 遍历数组，时间复杂度O(n)
        for (int i = 0; i < (int)nums.size(); i++) {
            // 计算当前元素与目标值的差值（补数）
            // 如果存在另一个数与当前元素之和等于target，这个数就是complement
            int complement = target - nums[i];

            // 在哈希表中查找补数
            // find()方法返回一个迭代器，如果找到则指向对应元素，否则指向end()
            if (numToIndex.find(complement) != numToIndex.end()) {
                // 找到答案，返回补数的下标和当前数字的下标
                return {numToIndex[complement], i};
            }

            // 如果没找到补数，将当前数字及其下标加入哈希表
            // 注意：这里是先查找再插入，避免使用同一个元素两次
            numToIndex[nums[i]] = i;
        }

        // 根据题目描述，一定存在解，所以这里返回空vector只是为了编译通过
        return {};
    }
};
 
// 主函数
int main() {
    // 读取输入数据
    int n;       // 数组长度
    int target;  // 目标和
    cin >> n >> target;  // 从标准输入读取n和target

    // 创建并初始化输入数组
    // vector<int>是C++标准库提供的动态数组，可以自动管理内存
    vector<int> nums(n);  // 创建大小为n的数组
    for (int i = 0; i < n; i++) {
        cin >> nums[i];  // 读入n个数
    }
 
    // 创建Solution类的实例并调用twoSum方法求解
    Solution solution;
    vector<int> result = solution.twoSum(nums, target);
 
    // 输出结果：两个数的下标
    cout << result[0] << " " << result[1] << endl;
 
    return 0;  // 程序正常结束
}
