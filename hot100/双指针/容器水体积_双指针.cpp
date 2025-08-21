#include <iostream>   // 用于输入输出流操作
#include <vector>    // 用于使用vector动态数组
#include <algorithm> // 用于使用min和max函数

using namespace std;

class Solution {
public:
    // maxArea函数用于计算容器能够盛水的最大容积
    // 参数height是一个整数数组，表示每个位置的高度
    int maxArea(vector<int>& height) {
        // 初始化双指针，left指向数组开始，right指向数组末尾
        int left = 0, right = height.size() - 1;
        // maxArea记录最大容积，初始化为0
        int maxArea = 0;

        // 使用双指针法，当左指针小于右指针时继续循环
        while (left < right) {
            // 计算当前容积：
            // 容积 = 高度(两边取最小值) * 宽度(右指针位置 - 左指针位置)
            int area = min(height[left], height[right]) * (right - left);
            // 更新最大容积
            maxArea = max(maxArea, area);

            // 贪心策略：始终移动高度较小的那个指针
            // 因为容器的容积受限于较短的那条边
            // 移动较短的边才可能得到更大的容积
            if (height[left] < height[right]) {
                left++;  // 左边高度小，移动左指针
            } else {
                right--; // 右边高度小于等于左边，移动右指针
            }
        }
        // 返回找到的最大容积
        return maxArea;
    }
};

int main() {
    // 声明变量n用于存储输入的数组大小
    int n;
    cin >> n; // 从标准输入读取数组大小
    
    // 创建大小为n的vector数组，用于存储每个位置的高度
    vector<int> height(n);
    // 循环读入n个高度值
    for (int i = 0; i < n; i++) {
        cin >> height[i];  // 读取每个位置的高度
    }

    // 创建Solution类的实例
    Solution solution;
    // 调用maxArea方法计算最大容积并输出结果
    cout << solution.maxArea(height) << endl;
    
    return 0;  // 程序正常结束
}
