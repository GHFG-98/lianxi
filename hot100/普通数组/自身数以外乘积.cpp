#include <iostream>  // 输入输出流库
#include <vector>    // 向量容器库
using namespace std; // 使用标准命名空间，避免重复写std::

// 函数功能：计算数组中除自身外其他元素的乘积
// 参数：nums - 输入整数数组
// 返回值：结果数组，每个元素等于原数组除自身外所有元素的乘积
vector<int> productExceptSelf(vector<int>& nums) {
    int n = nums.size();      // 获取数组长度
    vector<int> answer(n, 1); // 初始化结果数组，所有元素设为1

    // 计算前缀积（从左到右）
    int prefix = 1; // 初始化前缀积为1
    for (int i = 0; i < n; i++) {
        answer[i] = prefix; // 当前元素的前缀积等于之前所有元素的乘积
        prefix *= nums[i]; // 更新前缀积，乘以当前元素
    }

    // 计算后缀积（从右到左）并直接计算结果
    int suffix = 1; // 初始化后缀积为1
    for (int i = n - 1; i >= 0; i--) {
        answer[i] *= suffix; // 当前元素的结果等于前缀积乘以后缀积
        suffix *= nums[i];  // 更新后缀积，乘以当前元素
    }

    return answer; // 返回最终结果数组
}

int main() {
    // 读取输入
    int n;       // 数组长度
    cin >> n;    // 从标准输入读取数组长度
    vector<int> nums(n); // 创建大小为n的数组
    for (int i = 0; i < n; i++) {
        cin >> nums[i]; // 读取数组元素
    }

    // 调用函数计算结果
    vector<int> answer = productExceptSelf(nums);
    
    // 输出结果
    for (int i = 0; i < n; i++) {
        cout << answer[i] << " "; // 输出每个元素，用空格分隔
    }
    cout << endl; // 输出换行

    return 0; // 程序正常结束
}
