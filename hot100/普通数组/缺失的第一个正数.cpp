#include <iostream> // 引入输入输出流库
#include <vector>   // 引入动态数组库
using namespace std; // 使用标准命名空间

// 函数：寻找数组中缺失的第一个正整数
int firstMissingPositive(vector<int>& nums) {
    int n = nums.size(); // 获取数组的大小
    
    // 第一步：原地哈希/置换
    // 目标：将数字 x 放到索引 x-1 的位置上
    for (int i = 0; i < n; i++) { // 遍历数组
        // 循环条件：
        // 1. nums[i] > 0: 当前数字是正数
        // 2. nums[i] <= n: 当前数字不大于数组长度 (大于n的正数肯定不是缺失的第一个正数)
        // 3. nums[i] != nums[nums[i] - 1]: 当前数字不在它应该在的位置上 (避免死循环)
        while (nums[i] > 0 && nums[i] <= n && nums[i] != nums[nums[i] - 1]) {
            // 将 nums[i] 与 nums[nums[i] - 1] 交换，把数字放到正确的位置
            swap(nums[i], nums[nums[i] - 1]);
        }
    }

    // 第二步：查找第一个不满足 nums[i] == i + 1 的位置
    for (int i = 0; i < n; i++) { // 再次遍历数组
        // 如果当前位置的数字不等于期望的值 (i + 1)
        if (nums[i] != i + 1) {
            // 那么 i + 1 就是缺失的第一个正整数
            return i + 1;
        }
    }
    
    // 如果 1 到 n 都存在，那么缺失的第一个正整数就是 n + 1
    return n + 1;
}

// 主函数：程序入口
int main() {
    int n; // 声明变量 n 用于存储数组大小
    cin >> n; // 从标准输入读取数组大小
    vector<int> nums(n); // 创建一个大小为 n 的整数向量（动态数组）
    for (int i = 0; i < n; i++) { // 循环读取 n 个整数
        cin >> nums[i]; // 将读取的整数存入向量 nums
    }

    // 调用 firstMissingPositive 函数计算缺失的第一个正整数，并输出结果
    cout << firstMissingPositive(nums) << endl; // 输出结果并换行
    return 0; // 程序正常结束，返回 0
}
