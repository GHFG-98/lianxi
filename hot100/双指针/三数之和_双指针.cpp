#include <iostream>    // 用于输入输出流操作
#include <vector>     // 用于使用vector动态数组
#include <algorithm>  // 用于使用sort函数

using namespace std;

class Solution {
public:
    // 主函数：找出数组中所有和为0的三元组
    // 参数：nums - 输入的整数数组（通过引用传递以避免拷贝）
    // 返回值：包含所有符合条件的三元组的vector
    vector<vector<int>> threeSum(vector<int>& nums) {
        // 第一步：对数组进行排序，这样可以方便去重和使用双指针
        sort(nums.begin(), nums.end());
        vector<vector<int>> res;  // 存储最终结果的二维数组
        int n = nums.size();      // 获取数组长度

        // 第二步：固定第一个数，然后使用双指针找另外两个数
        for (int i = 0; i < n - 2; i++) {  // n-2是因为后面还需要两个数
            // 去重：跳过重复的第一个数，确保不会生成重复的三元组
            if (i > 0 && nums[i] == nums[i - 1]) continue;

            // 使用双指针在剩余的数中寻找两个数
            int left = i + 1;      // 左指针从i的下一个位置开始
            int right = n - 1;     // 右指针从数组末尾开始

            while (left < right) {  // 当左指针小于右指针时继续搜索
                // 计算三个数的和
                int total = nums[i] + nums[left] + nums[right];

                if (total < 0) {  // 如果和小于0，说明需要更大的数
                    left++;       // 左指针右移，找更大的数
                } else if (total > 0) {  // 如果和大于0，说明需要更小的数
                    right--;             // 右指针左移，找更小的数
                } else {  // 找到了一组解
                    // 将找到的三元组加入结果集
                    res.push_back({nums[i], nums[left], nums[right]});
                    
                    // 去重：跳过重复的左指针值
                    while (left < right && nums[left] == nums[left + 1]) left++;
                    // 去重：跳过重复的右指针值
                    while (left < right && nums[right] == nums[right - 1]) right--;
                    
                    // 继续寻找其他可能的组合
                    left++;
                    right--;
                }
            }
        }
        return res;  // 返回所有找到的三元组
    }
};

int main() {
    // 读取输入数据
    int n;           // 数组长度
    cin >> n;        // 从标准输入读取数组长度
    vector<int> nums(n);  // 创建指定大小的vector数组
    
    // 读取数组元素
    for (int i = 0; i < n; i++) {
        cin >> nums[i];  // 依次读入n个整数
    }

    // 创建Solution对象并调用threeSum方法求解
    Solution solution;
    vector<vector<int>> results = solution.threeSum(nums);
    
    // 输出所有找到的三元组
    for (const auto& triplet : results) {  // 使用范围for循环遍历结果
        // 输出每个三元组的三个数
        cout << triplet[0] << " " << triplet[1] << " " << triplet[2] << endl;
    }

    return 0;  // 程序正常结束
}
