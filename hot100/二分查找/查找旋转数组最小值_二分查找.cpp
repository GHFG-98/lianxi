#include <iostream>  // 包含输入输出流库
#include <vector>     // 包含向量容器库
using namespace std;  // 使用标准命名空间

/**
 * 查找旋转排序数组中的最小值
 * 
 * 旋转排序数组：原本是一个升序排列的数组，在某个未知的位置上进行了旋转
 * 例如：原数组 [0,1,2,4,5,6,7] 可能变为 [4,5,6,7,0,1,2]
 * 
 * 算法思想：使用二分查找，通过比较中间元素与右边界元素的关系来确定最小值在哪一侧
 * 时间复杂度：O(log n)，其中 n 是数组长度
 * 空间复杂度：O(1)
 */
int findMin(vector<int>& nums) {
    int left = 0, right = nums.size() - 1;  // 初始化左右指针，分别指向数组的起始和结束位置
    
    // 当左指针小于右指针时，继续查找
    while (left < right) {
        int mid = left + (right - left) / 2;  // 计算中间位置，避免整数溢出
        
        // 关键判断：如果中间元素大于右边界元素，说明最小值在右半部分
        if (nums[mid] > nums[right]) {
            left = mid + 1;  // 最小值在右半部分，更新左边界
        } else {
            // 否则，最小值在左半部分或者就是中间元素
            right = mid;  // 更新右边界，包含中间元素，因为中间元素可能就是最小值
        }
    }
    
    // 循环结束时，left == right，指向的就是最小值的位置
    return nums[left];
}

int main() {
    int n;  // 数组长度
    cin >> n;  // 输入数组长度
    vector<int> nums(n);  // 创建指定长度的向量
    for (int i = 0; i < n; i++) {
        cin >> nums[i];  // 输入数组元素
    }
    
    cout << findMin(nums) << endl;  // 输出最小值并换行
    return 0;  // 程序正常结束
}

// 示例执行过程（以数组 [4,5,6,7,0,1,2] 为例）：
// 
// 1. 初始状态：left = 0, right = 6
//    数组：[4, 5, 6, 7, 0, 1, 2]
//           ^           ^     ^
//          left        mid   right
//    
//    mid = 0 + (6 - 0) / 2 = 3
//    nums[mid] = 7, nums[right] = 2
//    7 > 2，说明最小值在右半部分
//    更新 left = mid + 1 = 4
//
// 2. 第二次迭代：left = 4, right = 6
//    数组：[4, 5, 6, 7, 0, 1, 2]
//                       ^  ^  ^
//                     left mid right
//    
//    mid = 4 + (6 - 4) / 2 = 5
//    nums[mid] = 1, nums[right] = 2
//    1 < 2，说明最小值在左半部分或就是中间元素
//    更新 right = mid = 5
//
// 3. 第三次迭代：left = 4, right = 5
//    数组：[4, 5, 6, 7, 0, 1, 2]
//                       ^  ^
//                     left right
//                      mid
//    
//    mid = 4 + (5 - 4) / 2 = 4
//    nums[mid] = 0, nums[right] = 1
//    0 < 1，说明最小值在左半部分或就是中间元素
//    更新 right = mid = 4
//
// 4. 第四次迭代：left = 4, right = 4
//    此时 left == right，循环结束
//    返回 nums[left] = nums[4] = 0
//
// 最终结果：0（数组中的最小值）
