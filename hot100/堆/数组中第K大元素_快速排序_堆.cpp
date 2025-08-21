#include <iostream>  // 包含输入输出流库
#include <vector>    // 包含向量容器库
#include <cstdlib>   // 包含随机数生成函数库
#include <ctime>     // 包含时间函数库，用于设置随机数种子

using namespace std;  // 使用标准命名空间

/**
 * 数组中第K大元素
 * 
 * 题目要求：给定整数数组 nums 和整数 k，请返回数组中第 k 个最大的元素。
 * 注意：需要找的是数组排序后的第 k 个最大的元素，而不是第 k 个不同的元素。
 * 
 * 算法思想：使用快速选择算法（Quick Select），基于快速排序的分区思想
 * 时间复杂度：平均 O(n)，最坏 O(n²)
 * 空间复杂度：O(log n)，递归调用栈的深度
 */

// 分区函数：将数组分为两部分，左边的元素都大于pivot，右边的元素都小于等于pivot
int partition(vector<int>& nums, int left, int right) {
    // 随机选择一个枢轴索引，避免最坏情况下的O(n²)时间复杂度
    int pivot_idx = left + rand() % (right - left + 1);  // 在[left, right]范围内随机选择
    int pivot = nums[pivot_idx];  // 获取枢轴元素的值
    swap(nums[pivot_idx], nums[right]);  // 把枢轴元素移到末尾
    
    int store_idx = left;  // 存储位置索引，用于放置大于枢轴的元素
    
    // 遍历数组，将大于枢轴的元素放到左边
    for (int i = left; i < right; i++) {
        if (nums[i] > pivot) {  // 降序排列，大于枢轴的元素放左边
            swap(nums[i], nums[store_idx]);  // 交换元素
            store_idx++;  // 存储位置向右移动
        }
    }
    
    swap(nums[store_idx], nums[right]);  // 将枢轴元素放到最终位置
    return store_idx;  // 返回枢轴元素的最终位置
}

// 快速选择算法：找到数组中第k大的元素
int quickSelect(vector<int>& nums, int left, int right, int k) {
    if (left <= right) {  // 如果区间有效
        // 对数组进行分区，获取枢轴元素的位置
        int pivot_idx = partition(nums, left, right);
        
        if (pivot_idx == k)  // 如果枢轴元素正好是第k大的元素
            return nums[pivot_idx];  // 直接返回该元素
        else if (pivot_idx > k)  // 如果枢轴元素的位置大于k
            // 在左半部分继续查找
            return quickSelect(nums, left, pivot_idx - 1, k);
        else  // 如果枢轴元素的位置小于k
            // 在右半部分继续查找
            return quickSelect(nums, pivot_idx + 1, right, k);
    }
    return -1;  // 如果区间无效，返回-1表示未找到
}

// 主函数
int main() {
    srand(time(0));  // 设置随机数种子，使每次运行结果不同
    
    int n, k;  // n为数组大小，k为要找的第k大元素
    cin >> n >> k;  // 输入数组大小和k
    
    vector<int> nums(n);  // 创建大小为n的数组
    for (int i = 0; i < n; i++)  // 循环输入n个数
        cin >> nums[i];  // 读取每个数组元素

    // 调用快速选择算法找第k大元素，注意k-1是因为数组索引从0开始
    cout << quickSelect(nums, 0, n - 1, k - 1) << endl;
    return 0;  // 程序正常结束
}

// 示例执行过程（以nums=[3,2,1,5,6,4], k=2为例）：
// 
// 1. 初始调用：quickSelect(nums, 0, 5, 1)  // 寻找第2大的元素，索引为1
// 
// 2. 第一次分区：
//    随机选择pivot_idx = 2，pivot = nums[2] = 1
//    交换nums[2]和nums[5]，数组变为[3,2,4,5,6,1]
//    
//    遍历数组：
//    i=0: nums[0]=3 > pivot=1，交换nums[0]和nums[0]，store_idx=1，数组不变
//    i=1: nums[1]=2 > pivot=1，交换nums[1]和nums[1]，store_idx=2，数组不变
//    i=2: nums[2]=4 > pivot=1，交换nums[2]和nums[2]，store_idx=3，数组不变
//    i=3: nums[3]=5 > pivot=1，交换nums[3]和nums[3]，store_idx=4，数组不变
//    i=4: nums[4]=6 > pivot=1，交换nums[4]和nums[4]，store_idx=5，数组不变
//    
//    交换nums[5]和nums[5]，数组不变：[3,2,4,5,6,1]
//    pivot_idx = 5
// 
// 3. 由于pivot_idx=5 > k=1，在左半部分继续查找
//    调用quickSelect(nums, 0, 4, 1)
// 
// 4. 第二次分区：
//    随机选择pivot_idx = 1，pivot = nums[1] = 2
//    交换nums[1]和nums[4]，数组变为[3,6,4,5,2]
//    
//    遍历数组：
//    i=0: nums[0]=3 > pivot=2，交换nums[0]和nums[0]，store_idx=1，数组不变
//    i=1: nums[1]=6 > pivot=2，交换nums[1]和nums[1]，store_idx=2，数组不变
//    i=2: nums[2]=4 > pivot=2，交换nums[2]和nums[2]，store_idx=3，数组不变
//    i=3: nums[3]=5 > pivot=2，交换nums[3]和nums[3]，store_idx=4，数组不变
//    
//    交换nums[4]和nums[4]，数组不变：[3,6,4,5,2]
//    pivot_idx = 4
// 
// 5. 由于pivot_idx=4 > k=1，在左半部分继续查找
//    调用quickSelect(nums, 0, 3, 1)
// 
// 6. 第三次分区：
//    随机选择pivot_idx = 2，pivot = nums[2] = 4
//    交换nums[2]和nums[3]，数组变为[3,6,5,4]
//    
//    遍历数组：
//    i=0: nums[0]=3 < pivot=4，不交换，store_idx=0
//    i=1: nums[1]=6 > pivot=4，交换nums[1]和nums[0]，store_idx=1，数组变为[6,3,5,4]
//    i=2: nums[2]=5 > pivot=4，交换nums[2]和nums[1]，store_idx=2，数组变为[6,5,3,4]
//    
//    交换nums[2]和nums[3]，数组变为[6,5,4,3]
//    pivot_idx = 2
// 
// 7. 由于pivot_idx=2 > k=1，在左半部分继续查找
//    调用quickSelect(nums, 0, 1, 1)
// 
// 8. 第四次分区：
//    随机选择pivot_idx = 0，pivot = nums[0] = 6
//    交换nums[0]和nums[1]，数组变为[5,6]
//    
//    遍历数组：
//    i=0: nums[0]=5 < pivot=6，不交换，store_idx=0
//    
//    交换nums[0]和nums[1]，数组变为[6,5]
//    pivot_idx = 0
// 
// 9. 由于pivot_idx=0 < k=1，在右半部分继续查找
//    调用quickSelect(nums, 1, 1, 1)
// 
// 10. 第五次分区：
//     由于left=right=1，直接返回nums[1] = 5
// 
// 最终结果：5（数组中的第2大元素）
