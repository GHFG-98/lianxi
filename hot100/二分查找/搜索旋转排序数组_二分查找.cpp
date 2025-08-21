// 引入必要的C++标准库
#include <iostream>  // 用于输入输出操作
#include <vector>    // 用于使用动态数组
using namespace std;

// 在旋转排序数组中查找目标值
// 参数说明：
// - nums: 旋转后的有序整数数组
// - target: 要搜索的目标值
// 返回值：目标值在数组中的索引，如果不存在则返回-1
int search(vector<int>& nums, int target) {
    // 初始化二分查找的左右边界
    int left = 0, right = nums.size() - 1;

    // 当左边界小于等于右边界时，继续查找
    while (left <= right) {
        // 计算中间位置，避免整数溢出的写法
        int mid = left + (right - left) / 2;
        // 如果找到目标值，直接返回其索引
        if (nums[mid] == target) return mid;

        // 判断哪一部分是有序的
        if (nums[left] <= nums[mid]) {  // 左半部分有序
            // 判断目标值是否在左半部分的有序区间内
            if (nums[left] <= target && target < nums[mid]) {
                right = mid - 1;  // 目标在左半部分，缩小右边界
            } else {
                left = mid + 1;   // 目标不在左半部分，去右半部分查找
            }
        } else {  // 右半部分有序
            // 判断目标值是否在右半部分的有序区间内
            if (nums[mid] < target && target <= nums[right]) {
                left = mid + 1;   // 目标在右半部分，增大左边界
            } else {
                right = mid - 1;  // 目标不在右半部分，去左半部分查找
            }
        }
    }

    // 循环结束后仍未找到目标值，返回-1
    return -1;
}

// 主函数：程序入口
int main() {
    // 声明变量：n表示数组大小
    int n;
    // 从标准输入读取数组大小
    cin >> n;
    // 创建指定大小的整数数组
    vector<int> nums(n);
    // 从标准输入读取数组元素
    for (int i = 0; i < n; i++) {
        cin >> nums[i];
    }
    // 读取目标值
    int target;
    cin >> target;

    // 调用search函数查找目标值，并输出结果
    cout << search(nums, target) << endl;
    return 0;  // 程序正常结束
}

// 示例执行过程（以nums=[4,5,6,7,0,1,2], target=0为例）：
// 
// 1. 初始状态：left=0, right=6, nums=[4,5,6,7,0,1,2], target=0
// 
// 2. 第一次迭代：
//    - mid = 0 + (6 - 0) / 2 = 3
//    - nums[mid] = nums[3] = 7
//    - 7 != 0，继续查找
//    - 判断哪部分有序：nums[left]=4 <= nums[mid]=7，左半部分有序
//    - 目标值0不在区间[4,7)内，更新left = mid + 1 = 4
// 
// 3. 第二次迭代：
//    - mid = 4 + (6 - 4) / 2 = 5
//    - nums[mid] = nums[5] = 1
//    - 1 != 0，继续查找
//    - 判断哪部分有序：nums[left]=0 <= nums[mid]=1，左半部分有序
//    - 目标值0在区间[0,1)内，更新right = mid - 1 = 4
// 
// 4. 第三次迭代：
//    - mid = 4 + (4 - 4) / 2 = 4
//    - nums[mid] = nums[4] = 0
//    - 0 == 0，找到目标值
//    - 返回mid = 4
// 
// 最终结果：4（表示目标值0在数组中的索引位置）
// 
// 另一个示例（以nums=[4,5,6,7,0,1,2], target=3为例）：
// 
// 1. 初始状态：left=0, right=6, nums=[4,5,6,7,0,1,2], target=3
// 
// 2. 经过多次迭代后，left > right，循环结束
// 
// 3. 最终结果：-1（表示目标值3在数组中不存在）
