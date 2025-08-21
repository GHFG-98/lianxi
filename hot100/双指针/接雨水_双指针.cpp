#include <iostream>  // 用于输入输出流操作
#include <vector>     // 用于使用vector动态数组
using namespace std;  // 使用标准命名空间

class Solution {
public:
    // trap函数用于计算能够接住的雨水总量
    // 参数height是一个整数数组，表示每个位置的高度
    int trap(vector<int>& height) {
        // 如果数组为空，则无法接雨水，返回0
        if (height.empty()) return 0;

        // 初始化双指针，left指向数组开始，right指向数组末尾
        int left = 0, right = height.size() - 1;
        // left_max记录左侧的最大高度，right_max记录右侧的最大高度
        int left_max = 0, right_max = 0;
        // water记录能接的雨水总量
        int water = 0;

        // 使用双指针法，当左指针小于右指针时继续循环
        while (left < right) {
            // 比较左右指针指向的高度，处理较小的那一侧
            // 这是双指针法的核心思想：总是确保较小的一侧已经计算了可能的雨水量
            if (height[left] < height[right]) {
                // 如果当前左侧高度大于等于左侧最大高度，更新左侧最大高度
                // 这种情况下，当前位置不能接雨水（没有左侧更高的墙）
                if (height[left] >= left_max) {
                    left_max = height[left];
                } else {
                    // 否则，当前位置可以接雨水，计算接水量并累加
                    // 接水量 = 左侧最大高度 - 当前高度
                    water += left_max - height[left];
                }
                // 左指针向右移动
                left++;
            } else {
                // 如果当前右侧高度大于等于右侧最大高度，更新右侧最大高度
                // 这种情况下，当前位置不能接雨水（没有右侧更高的墙）
                if (height[right] >= right_max) {
                    right_max = height[right];
                } else {
                    // 否则，当前位置可以接雨水，计算接水量并累加
                    // 接水量 = 右侧最大高度 - 当前高度
                    water += right_max - height[right];
                }
                // 右指针向左移动
                right--;
            }
        }

        // 返回计算得到的雨水总量
        return water;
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
    // 调用trap方法计算接雨水总量并输出结果
    cout << solution.trap(height) << endl;

    // 程序正常结束
    return 0;
}
