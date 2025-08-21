#include <bits/stdc++.h>  // 包含C++标准库的所有头文件
using namespace std;  // 使用标准命名空间

/**
 * 查找两个有序数组的中位数
 * 
 * 题目要求：给定两个有序数组，找出这两个数组合并后的中位数
 * 算法思想：使用二分查找，将问题转化为寻找第k小的数
 * 时间复杂度：O(log(min(m,n)))，其中m和n分别是两个数组的长度
 * 空间复杂度：O(1)
 */
double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
    if (nums1.size() > nums2.size()) {
        return findMedianSortedArrays(nums2, nums1); // 确保 nums1 是较短的数组，优化二分查找的效率
    }

    int m = nums1.size(), n = nums2.size();  // 获取两个数组的长度
    int left = 0, right = m, half_len = (m + n + 1) / 2;  // 初始化二分查找的边界和中位数位置

    // 在nums1中进行二分查找，寻找合适的分割点
    while (left <= right) {
        int i = (left + right) / 2;  // nums1的分割点
        int j = half_len - i;  // nums2的分割点，保证两边元素个数相等

        // 如果nums1的分割点太小，需要右移
        if (i < m && nums1[i] < nums2[j - 1]) {
            left = i + 1;  // i 太小，右移
        } 
        // 如果nums1的分割点太大，需要左移
        else if (i > 0 && nums1[i - 1] > nums2[j]) {
            right = i - 1; // i 太大，左移
        } 
        // 找到合适的分割点
        else {
            // 计算左半部分的最大值
            int max_of_left = max(i > 0 ? nums1[i - 1] : INT_MIN,  // nums1左半部分的最大值
                                  j > 0 ? nums2[j - 1] : INT_MIN);  // nums2左半部分的最大值

            // 如果两个数组的总长度是奇数，中位数就是左半部分的最大值
            if ((m + n) % 2 == 1) {
                return max_of_left; // 奇数长度，返回中位数
            }

            // 计算右半部分的最小值
            int min_of_right = min(i < m ? nums1[i] : INT_MAX,  // nums1右半部分的最小值
                                   j < n ? nums2[j] : INT_MAX);  // nums2右半部分的最小值

            // 如果两个数组的总长度是偶数，中位数是左半部分最大值和右半部分最小值的平均值
            return (max_of_left + min_of_right) / 2.0; // 偶数长度，返回均值
        }
    }
    return 0.0; // 兜底逻辑，实际不会执行到这里
}

int main() {
    int m, n;  // 定义两个数组的长度
    cin >> m;  // 输入第一个数组的长度
    vector<int> nums1(m);  // 创建第一个数组
    for (int i = 0; i < m; i++) {
        cin >> nums1[i];  // 输入第一个数组的元素
    }

    cin >> n;  // 输入第二个数组的长度
    vector<int> nums2(n);  // 创建第二个数组
    for (int i = 0; i < n; i++) {
        cin >> nums2[i];  // 输入第二个数组的元素
    }

    cout << fixed << setprecision(5) << findMedianSortedArrays(nums1, nums2) << endl;  // 输出中位数，保留5位小数
    return 0;  // 程序正常结束
}

// 示例执行过程（以nums1=[1,3], nums2=[2]为例）：
// 
// 1. 初始状态：
//    nums1 = [1, 3], m = 2
//    nums2 = [2], n = 1
//    half_len = (2 + 1 + 1) / 2 = 2
//    left = 0, right = 2
// 
// 2. 第一次迭代：
//    i = (0 + 2) / 2 = 1
//    j = 2 - 1 = 1
//    
//    nums1分割：[1 | 3]
//    nums2分割：[2 | ]
//    
//    检查条件：
//    - i < m && nums1[i] < nums2[j-1]：1 < 2 && 3 < 2？不满足
//    - i > 0 && nums1[i-1] > nums2[j]：1 > 0 && 1 > 2？不满足
//    
//    找到合适的分割点！
//    
//    max_of_left = max(1, 2) = 2
//    min_of_right = min(3, INT_MAX) = 3
//    
//    总长度为奇数，返回max_of_left = 2
// 
// 最终结果：2.0（两个数组合并后的中位数）
//
// 示例2（以nums1=[1,2], nums2=[3,4]为例）：
// 
// 1. 初始状态：
//    nums1 = [1, 2], m = 2
//    nums2 = [3, 4], n = 2
//    half_len = (2 + 2 + 1) / 2 = 2
//    left = 0, right = 2
// 
// 2. 第一次迭代：
//    i = (0 + 2) / 2 = 1
//    j = 2 - 1 = 1
//    
//    nums1分割：[1 | 2]
//    nums2分割：[3 | 4]
//    
//    检查条件：
//    - i < m && nums1[i] < nums2[j-1]：1 < 2 && 2 < 3？不满足
//    - i > 0 && nums1[i-1] > nums2[j]：1 > 0 && 1 > 3？不满足
//    
//    找到合适的分割点！
//    
//    max_of_left = max(1, 3) = 3
//    min_of_right = min(2, 4) = 2
//    
//    总长度为偶数，返回(max_of_left + min_of_right) / 2 = (3 + 2) / 2 = 2.5
// 
// 最终结果：2.5（两个数组合并后的中位数）

