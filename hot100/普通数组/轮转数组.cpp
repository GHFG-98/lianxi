#include <iostream>    // 用于输入输出流操作
#include <vector>     // 用于使用vector动态数组
#include <algorithm>  // 用于使用reverse函数进行数组翻转

using namespace std;

// 函数功能：将数组向右轮转k个位置
// 参数说明：
// - nums: 输入的整数数组（通过引用传递，避免拷贝）
// - k: 要轮转的位置数
// 实现思路：
// 1. 先将整个数组翻转
// 2. 再将前k个元素翻转
// 3. 最后将剩余的n-k个元素翻转
// 时间复杂度：O(n)，空间复杂度：O(1)
void rotateArray(vector<int>& nums, int k) {
    int n = nums.size();      // 获取数组长度
    k = k % n;                // 处理k大于数组长度的情况，避免无效的轮转
    
    // 步骤1：翻转整个数组
    // 例如：[1,2,3,4,5,6,7] -> [7,6,5,4,3,2,1]
    reverse(nums.begin(), nums.end());
    
    // 步骤2：翻转前k个元素
    // 例如：k=3时，[7,6,5,4,3,2,1] -> [5,6,7,4,3,2,1]
    reverse(nums.begin(), nums.begin() + k);
    
    // 步骤3：翻转剩余的n-k个元素
    // 例如：[5,6,7,4,3,2,1] -> [5,6,7,1,2,3,4]
    reverse(nums.begin() + k, nums.end());
}

int main() {
    // 变量声明
    int n;              // 数组长度
    int k;              // 轮转位置数
    
    // 读取数组长度
    cin >> n;
    
    // 创建并初始化vector数组
    vector<int> nums(n);
    
    // 读取数组元素
    for (int i = 0; i < n; i++) {
        cin >> nums[i];
    }
    
    // 读取轮转位置数k
    cin >> k;
    
    // 调用轮转函数处理数组
    rotateArray(nums, k);
    
    // 输出轮转后的数组
    for (int i = 0; i < n; i++) {
        cout << nums[i] << " ";
    }
    cout << endl;  // 输出换行

    return 0;      // 程序正常结束
}
