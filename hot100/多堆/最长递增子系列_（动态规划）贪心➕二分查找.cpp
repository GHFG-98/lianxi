#include <iostream>     // 引入输入输出流库，用于控制台输入输出 (cin, cout)
#include <vector>       // 引入向量库，用于使用动态数组 (vector)
#include <algorithm>    // 引入算法库，用于使用 lower_bound 函数 (二分查找)

using namespace std; // 使用标准命名空间，简化代码 (如可以直接使用 cout 而不是 std::cout)

// 定义一个名为 Solution 的类，通常用于封装解题方法
class Solution {
public: // 公有成员，可以在类外部访问
    // 函数 lengthOfLIS 计算给定整数序列的最长严格递增子序列 (LIS) 的长度
    // 参数 nums: 一个整数向量，表示输入的序列
    // 返回值: 最长严格递增子序列的长度
    // 算法思想：贪心 + 二分查找 (优化动态规划)
    // 维护一个数组 dp (或称为 tails)，dp[i] 表示长度为 i+1 的所有递增子序列中，末尾元素的最小值。
    // 这个 dp 数组一定是严格递增的。
    // 遍历原序列 nums 中的每个元素 num：
    // 1. 如果 num 大于 dp 数组中所有元素 (即大于 dp.back())，说明 num 可以接在当前最长的递增子序列后面，
    //    形成一个更长的递增子序列。将 num 加入 dp 数组末尾，LIS 长度加 1。
    // 2. 如果 num 不大于 dp.back()，说明 num 不能直接扩展当前最长的 LIS。
    //    但是，num 可能可以替换 dp 数组中某个元素，使得未来有潜力构成更长的 LIS。
    //    我们使用二分查找 (lower_bound) 在 dp 数组中找到第一个大于或等于 num 的元素 dp[k]。
    //    用 num 替换 dp[k]。这表示我们找到了一个长度为 k+1 的递增子序列，其末尾元素比之前的 dp[k] 更小 (变成了 num)，
    //    这为后续元素提供了更多构成更长 LIS 的可能性。
    // 最终，dp 数组的长度就是原序列的最长严格递增子序列的长度。
    // 时间复杂度: O(n log n)，其中 n 是 nums 的长度。遍历 nums 是 O(n)，每次二分查找是 O(log n)。
    // 空间复杂度: O(n)，最坏情况下 dp 数组需要存储 n 个元素。
    int lengthOfLIS(vector<int>& nums) {
        // dp 数组 (或称为 tails 数组)，用于存储长度为 i+1 的递增子序列的最小末尾元素
        vector<int> dp; 
        
        // 遍历输入序列 nums 中的每一个数字 num
        for (int num : nums) {
            // 使用 lower_bound 在 dp 数组中进行二分查找
            // 查找目标：dp 数组中第一个大于或等于当前数字 num 的元素的位置 (迭代器)
            // lower_bound 返回的是一个迭代器 (iterator)
            auto it = lower_bound(dp.begin(), dp.end(), num);
            
            // 判断二分查找的结果：
            // 如果 it 等于 dp.end()，表示 dp 数组中所有的元素都小于 num
            if (it == dp.end()) {
                // 这意味着 num 可以扩展当前找到的最长递增子序列
                // 将 num 添加到 dp 数组的末尾，表示 LIS 的长度增加 1
                dp.push_back(num);
            } else {
                // 如果 it 不等于 dp.end()，表示找到了 dp 数组中第一个大于或等于 num 的元素
                // 这个元素的位置由迭代器 it 指向
                // 用当前的数字 num 替换掉 *it 指向的元素
                // 这意味着我们找到了一个同样长度的递增子序列，但是它的末尾元素更小 (变成了 num)
                // 这有助于将来接纳更多的元素，构成更长的子序列
                *it = num;
            }
            // 每次迭代后，dp 数组始终保持严格递增
        }
        
        // 遍历结束后，dp 数组的长度就是最长严格递增子序列的长度
        return dp.size();
    }
    /*
    // 示例执行过程（以 nums = [10, 9, 2, 5, 3, 7, 101, 18] 为例）：
    // 1. 初始化: dp = []
    // 2. 处理 num = 10:
    //    - lower_bound 在 dp 中找不到 >= 10 的元素 (dp 为空), it = dp.end()
    //    - dp.push_back(10)
    //    - dp = [10]
    // 3. 处理 num = 9:
    //    - lower_bound 在 dp 中找到第一个 >= 9 的元素是 10, it 指向 10
    //    - *it = 9 (用 9 替换 10)
    //    - dp = [9]
    // 4. 处理 num = 2:
    //    - lower_bound 在 dp 中找到第一个 >= 2 的元素是 9, it 指向 9
    //    - *it = 2 (用 2 替换 9)
    //    - dp = [2]
    // 5. 处理 num = 5:
    //    - lower_bound 在 dp 中找不到 >= 5 的元素 (只有 2), it = dp.end()
    //    - dp.push_back(5)
    //    - dp = [2, 5]
    // 6. 处理 num = 3:
    //    - lower_bound 在 dp 中找到第一个 >= 3 的元素是 5, it 指向 5
    //    - *it = 3 (用 3 替换 5)
    //    - dp = [2, 3]
    // 7. 处理 num = 7:
    //    - lower_bound 在 dp 中找不到 >= 7 的元素 (只有 2, 3), it = dp.end()
    //    - dp.push_back(7)
    //    - dp = [2, 3, 7]
    // 8. 处理 num = 101:
    //    - lower_bound 在 dp 中找不到 >= 101 的元素, it = dp.end()
    //    - dp.push_back(101)
    //    - dp = [2, 3, 7, 101]
    // 9. 处理 num = 18:
    //    - lower_bound 在 dp 中找到第一个 >= 18 的元素是 101, it 指向 101
    //    - *it = 18 (用 18 替换 101)
    //    - dp = [2, 3, 7, 18]
    // 10. 遍历结束
    // 11. 返回 dp.size()
    // 最终结果: 4 (最长递增子序列可以是 [2, 3, 7, 18] 或 [2, 3, 7, 101] 等，长度为 4)
    */
};

// 主函数，程序的入口点
int main() {
    vector<int> nums; // 声明一个整数向量用于存储输入的序列
    int x;            // 声明一个整型变量用于临时存储输入的单个数字
    cout << "请输入整数序列 (以空格分隔, 按 Enter 结束输入): "; // 提示用户输入
    
    // 使用循环从控制台读取一行输入的数字，直到遇到换行符或文件结束符
    while (cin >> x) { 
        nums.push_back(x); // 将读取到的数字 x 添加到 nums 向量的末尾
        if (cin.get() == '\n') { // 检查下一个字符是否是换行符
            break; // 如果是换行符，则结束循环
        }
    }
    
    Solution sol; // 创建 Solution 类的一个实例 (对象)
    // 调用 sol 对象的 lengthOfLIS 方法，传入输入的序列 nums
    int ans = sol.lengthOfLIS(nums);
    // 将返回的最长递增子序列的长度输出到控制台
    cout << "最长递增子序列的长度为: " << ans << endl;
    
    // 主函数返回 0，表示程序正常结束
    return 0;
}
