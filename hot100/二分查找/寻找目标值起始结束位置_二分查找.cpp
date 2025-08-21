// 引入必要的C++标准库
#include <iostream>  // 用于输入输出操作
#include <vector>    // 用于使用动态数组

// 使用标准命名空间
using namespace std;

// 找到目标值的左边界（第一次出现的位置）
// 参数说明：
// - nums: 有序的整数数组（升序）
// - target: 要搜索的目标值
// 返回值：目标值第一次出现的索引，如果不存在则返回-1
int findLeft(const vector<int>& nums, int target) {
    // 初始化二分查找的左右边界
    int left = 0, right = nums.size() - 1;
    
    // 当左边界小于等于右边界时，继续查找
    while (left <= right) {
        // 计算中间位置，避免整数溢出的写法
        int mid = left + (right - left) / 2;
        
        // 如果中间值大于等于目标值，说明左边界在左半部分或当前位置
        if (nums[mid] >= target) { 
            right = mid - 1; // 继续向左找，缩小右边界
        } 
        // 如果中间值小于目标值，说明左边界在右半部分
        else {
            left = mid + 1; // 继续向右找，增大左边界
        }
    }
    
    // 循环结束后，left 指向的是第一个大于等于 target 的位置
    // 需要检查这个位置是否是目标值，以及是否在数组范围内
    return (left < nums.size() && nums[left] == target) ? left : -1;
}

// 找到目标值的右边界（最后一次出现的位置）
// 参数说明：
// - nums: 有序的整数数组（升序）
// - target: 要搜索的目标值
// 返回值：目标值最后一次出现的索引，如果不存在则返回-1
int findRight(const vector<int>& nums, int target) {
    // 初始化二分查找的左右边界
    int left = 0, right = nums.size() - 1;
    
    // 当左边界小于等于右边界时，继续查找
    while (left <= right) {
        // 计算中间位置，避免整数溢出的写法
        int mid = left + (right - left) / 2;
        
        // 如果中间值大于目标值，说明右边界在左半部分
        if (nums[mid] > target) { 
            right = mid - 1; // 继续向左找，缩小右边界
        } 
        // 如果中间值小于等于目标值，说明右边界在右半部分或当前位置
        else {
            left = mid + 1; // 继续向右找，增大左边界
        }
    }
    
    // 循环结束后，right 指向的是最后一个小于等于 target 的位置
    // 需要检查这个位置是否是目标值，以及是否在数组范围内
    return (right >= 0 && nums[right] == target) ? right : -1;
}

// 主函数：程序入口
int main() {
    // 声明变量：n表示数组大小
    int n;
    // 从标准输入读取数组大小
    cin >> n;
    
    // 处理空数组的情况
    if (n == 0) {
        cout << "-1 -1" << endl;  // 输出[-1, -1]表示未找到目标值
        return 0;  // 程序正常结束
    }

    // 创建指定大小的整数数组
    vector<int> nums(n);
    
    // 从标准输入读取数组元素
    for (int i = 0; i < n; i++) {
        cin >> nums[i];
    }

    // 读取目标值
    int target;
    cin >> target;

    // 调用findLeft函数找到目标值的左边界
    int left = findLeft(nums, target);
    // 调用findRight函数找到目标值的右边界
    int right = findRight(nums, target);

    // 输出结果：左边界和右边界
    cout << left << " " << right << endl;
    return 0;  // 程序正常结束
}

// 示例执行过程（以nums=[5,7,7,8,8,10], target=8为例）：
// 
// 1. 查找左边界 findLeft(nums, 8)：
//    - 初始状态：left=0, right=5, nums=[5,7,7,8,8,10], target=8
// 
//    - 第一次迭代：
//      - mid = 0 + (5 - 0) / 2 = 2
//      - nums[mid] = nums[2] = 7
//      - 7 < 8，所以目标在右侧
//      - 更新 left = mid + 1 = 3
// 
//    - 第二次迭代：
//      - mid = 3 + (5 - 3) / 2 = 4
//      - nums[mid] = nums[4] = 8
//      - 8 == 8，但我们需要找到第一个8，所以继续向左找
//      - 更新 right = mid - 1 = 3
// 
//    - 第三次迭代：
//      - mid = 3 + (3 - 3) / 2 = 3
//      - nums[mid] = nums[3] = 8
//      - 8 == 8，但我们需要确认这是第一个8，所以继续向左找
//      - 更新 right = mid - 1 = 2
// 
//    - 循环结束，因为 left > right
//      - left = 3，检查 nums[3] = 8 == target
//      - 返回 left = 3
// 
// 2. 查找右边界 findRight(nums, 8)：
//    - 初始状态：left=0, right=5, nums=[5,7,7,8,8,10], target=8
// 
//    - 第一次迭代：
//      - mid = 0 + (5 - 0) / 2 = 2
//      - nums[mid] = nums[2] = 7
//      - 7 < 8，所以目标在右侧
//      - 更新 left = mid + 1 = 3
// 
//    - 第二次迭代：
//      - mid = 3 + (5 - 3) / 2 = 4
//      - nums[mid] = nums[4] = 8
//      - 8 == 8，但我们需要找到最后一个8，所以继续向右找
//      - 更新 left = mid + 1 = 5
// 
//    - 第三次迭代：
//      - mid = 5 + (5 - 5) / 2 = 5
//      - nums[mid] = nums[5] = 10
//      - 10 > 8，所以目标在左侧
//      - 更新 right = mid - 1 = 4
// 
//    - 循环结束，因为 left > right
//      - right = 4，检查 nums[4] = 8 == target
//      - 返回 right = 4
// 
// 3. 最终结果：[3, 4]（表示目标值8在数组中的起始和结束位置）
// 
// 另一个示例（以nums=[5,7,7,8,8,10], target=6为例）：
// 
// 1. 查找左边界 findLeft(nums, 6)：
//    - 经过多次迭代后，left = 1，但 nums[1] = 7 != 6
//    - 返回 -1
// 
// 2. 查找右边界 findRight(nums, 6)：
//    - 经过多次迭代后，right = 0，但 nums[0] = 5 != 6
//    - 返回 -1
// 
// 3. 最终结果：[-1, -1]（表示目标值6在数组中不存在）
