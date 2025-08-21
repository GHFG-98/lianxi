// 引入必要的C++标准库
#include <iostream>  // 用于输入输出操作
#include <vector>    // 用于使用动态数组

// 使用标准命名空间
using namespace std;

// 定义解决方案类
class Solution {
public:
    // 搜索插入位置函数：在有序数组中找到目标值的索引，如果不存在则返回它应该被插入的位置
    // 参数说明：
    // - nums: 有序的整数数组（升序）
    // - target: 要搜索的目标值
    // 返回值：目标值在数组中的索引，或应该插入的位置
    int searchInsert(vector<int>& nums, int target) {
        // 初始化二分查找的左右边界
        int left = 0, right = nums.size() - 1;
        
        // 当左边界小于等于右边界时，继续查找
        while (left <= right) {
            // 计算中间位置，避免整数溢出的写法
            int mid = left + (right - left) / 2;
            
            // 如果找到目标值，直接返回其索引
            if (nums[mid] == target) {
                return mid; // 找到目标值，返回索引
            } 
            // 如果中间值小于目标值，说明目标值在右半部分
            else if (nums[mid] < target) {
                left = mid + 1; // 目标值在右侧，更新左边界
            } 
            // 如果中间值大于目标值，说明目标值在左半部分
            else {
                right = mid - 1; // 目标值在左侧，更新右边界
            }
        }
        
        // 循环结束后，left 指向的是第一个大于等于 target 的位置
        // 这正是 target 应该插入的位置
        return left; // 未找到目标值，返回插入位置
    }
};

// 主函数：程序入口
int main() {
    // 声明变量：n表示数组大小，target表示要查找的目标值
    int n, target;
    // 从标准输入读取数组大小和目标值
    cin >> n >> target;
    
    // 创建指定大小的整数数组
    vector<int> nums(n);
    
    // 从标准输入读取数组元素
    for (int i = 0; i < n; i++) {
        cin >> nums[i];
    }

    // 创建Solution类的实例
    Solution solution;
    // 调用searchInsert方法并输出结果
    cout << solution.searchInsert(nums, target) << endl;
    
    // 程序正常结束
    return 0;
}

// 示例执行过程（以nums=[1,3,5,6], target=5为例）：
// 
// 1. 初始状态：left=0, right=3, nums=[1,3,5,6], target=5
// 
// 2. 第一次迭代：
//    - mid = 0 + (3 - 0) / 2 = 1
//    - nums[mid] = nums[1] = 3
//    - 3 < 5，所以目标在右侧
//    - 更新 left = mid + 1 = 2
// 
// 3. 第二次迭代：
//    - mid = 2 + (3 - 2) / 2 = 2
//    - nums[mid] = nums[2] = 5
//    - 5 == 5，找到目标值
//    - 返回 mid = 2
// 
// 最终结果：2（表示目标值5在数组中的索引）
// 
// 另一个示例（以nums=[1,3,5,6], target=2为例）：
// 
// 1. 初始状态：left=0, right=3, nums=[1,3,5,6], target=2
// 
// 2. 第一次迭代：
//    - mid = 0 + (3 - 0) / 2 = 1
//    - nums[mid] = nums[1] = 3
//    - 3 > 2，所以目标在左侧
//    - 更新 right = mid - 1 = 0
// 
// 3. 第二次迭代：
//    - mid = 0 + (0 - 0) / 2 = 0
//    - nums[mid] = nums[0] = 1
//    - 1 < 2，所以目标在右侧
//    - 更新 left = mid + 1 = 1
// 
// 4. 循环结束，因为 left > right
//    - 返回 left = 1
// 
// 最终结果：1（表示2应该插入的位置，即在1和3之间）
