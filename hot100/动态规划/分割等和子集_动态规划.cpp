#include <iostream>     // 引入输入输出流库，用于控制台输入输出 (cin, cout)
#include <vector>       // 引入向量库，用于使用动态数组 (vector)
#include <numeric>      // 引入数值算法库，为了方便可以使用 accumulate 计算总和 (虽然当前代码是手动循环计算)

using namespace std; // 使用标准命名空间，简化代码

// 定义一个名为 Solution 的类，用于封装解题方法
class Solution {
public: // 公有成员，可以在类外部访问
    // 函数 canPartition 判断给定的整数数组 nums 是否可以被分割成两个子集，使得两个子集的元素和相等。
    // 参数 nums: 一个整数向量。
    // 返回值: 如果可以分割成两个和相等的子集，则返回 true，否则返回 false。
    // 算法思想：动态规划 (0/1 背包问题变种)
    // 1. 问题转化：数组能否分割成两个和相等的子集，等价于数组中是否存在一个子集，其和恰好等于整个数组总和的一半。
    // 2. 状态定义：dp[j] 表示是否存在一个子集，其和恰好为 j。
    // 3. 状态转移：对于每个数字 num，我们需要更新 dp 数组。如果 dp[j - num] 为 true (即存在一个子集和为 j - num)，
    //    那么加上当前的 num 后，就可以得到和为 j 的子集，因此 dp[j] 可以更新为 true。
    //    状态转移方程为: dp[j] = dp[j] || dp[j - num]
    // 4. 初始化：dp[0] = true，因为空集的和为 0。
    // 5. 遍历顺序：外层循环遍历物品 (nums 中的数字)，内层循环遍历背包容量 (目标和 target)。
    //    为了保证每个数字只被使用一次 (0/1 背包)，内层循环必须从 target 向下遍历到 num。
    // 时间复杂度: O(n * target)，其中 n 是数组 nums 的长度，target 是数组总和的一半。
    // 空间复杂度: O(target)，因为我们使用了一维 dp 数组。
    bool canPartition(vector<int>& nums) {
        int sum = 0; // 初始化数组总和为 0
        // 遍历数组 nums，计算所有元素的总和 S
        for (int num : nums) {
            sum += num; // 累加每个元素到 sum
        }

        // 剪枝：如果总和 S 是奇数，那么不可能分割成两个和相等的子集
        if (sum % 2 != 0) {
            return false; // 直接返回 false
        }

        // 计算目标和 T，即总和的一半
        int target = sum / 2;

        // 创建动态规划数组 dp，大小为 target + 1
        // dp[i] 的值为布尔类型，表示是否可以从 nums 中选取若干个数字，使得它们的和恰好等于 i
        // 初始化所有值为 false
        vector<bool> dp(target + 1, false);

        // 初始化 dp[0] 为 true
        // 因为不选取任何数字时，其和为 0，这是可以达到的
        dp[0] = true;

        // 外层循环：遍历 nums 数组中的每一个数字 num (相当于遍历物品)
        for (int num : nums) {
            // 内层循环：从目标和 target 开始，向下遍历到当前数字 num (相当于遍历背包容量)
            // 必须倒序遍历，以确保每个数字 num 在当前外层循环中只被考虑一次 (符合 0/1 背包特性)
            // 如果正序遍历，dp[j] 的更新会依赖于本轮循环中已被更新的 dp[j-num]，导致 num 被重复使用
            for (int i = target; i >= num; i--) {
                // 状态转移：如果 dp[i - num] 为 true (表示可以凑成和为 i - num)，
                // 那么通过加入当前的数字 num，就可以凑成和为 i。
                // 因此，将 dp[i] 更新为 true。
                // 使用逻辑或 || 是因为 dp[i] 可能在之前的迭代中已经被设置为 true (通过其他数字组合)
                dp[i] = dp[i] || dp[i - num];
            }
            // 每次外层循环结束后，dp[j] 表示使用当前已遍历过的数字，是否能凑成和为 j
        }

        // 最终，检查 dp[target] 的值
        // 如果 dp[target] 为 true，表示可以从 nums 中找到一个子集，其和等于 target (总和的一半)
        // 这也就意味着原数组可以被分割成两个和相等的子集
        return dp[target];
    }
    /*
    // 示例执行过程（以 nums = [1, 5, 11, 5] 为例）：
    // 1. 计算总和: sum = 1 + 5 + 11 + 5 = 22
    // 2. 判断总和奇偶性: sum 为偶数，继续执行。
    // 3. 计算目标和: target = sum / 2 = 22 / 2 = 11
    // 4. 初始化 dp 数组: dp = [true, false, false, false, false, false, false, false, false, false, false, false] (大小为 target+1 = 12)
    // 5. 处理 num = 1:
    //    - i = 11: dp[11] = dp[11] || dp[10] = false || false = false
    //    - i = 10: dp[10] = dp[10] || dp[9] = false || false = false
    //    - ...
    //    - i = 1: dp[1] = dp[1] || dp[0] = false || true = true
    //    - dp = [true, true, false, false, false, false, false, false, false, false, false, false]
    // 6. 处理 num = 5:
    //    - i = 11: dp[11] = dp[11] || dp[6] = false || false = false
    //    - i = 10: dp[10] = dp[10] || dp[5] = false || false = false
    //    - i = 9: dp[9] = dp[9] || dp[4] = false || false = false
    //    - i = 8: dp[8] = dp[8] || dp[3] = false || false = false
    //    - i = 7: dp[7] = dp[7] || dp[2] = false || false = false
    //    - i = 6: dp[6] = dp[6] || dp[1] = false || true = true
    //    - i = 5: dp[5] = dp[5] || dp[0] = false || true = true
    //    - dp = [true, true, false, false, false, true, true, false, false, false, false, false]
    // 7. 处理 num = 11:
    //    - i = 11: dp[11] = dp[11] || dp[0] = false || true = true
    //    - dp = [true, true, false, false, false, true, true, false, false, false, false, true]
    // 8. 处理 num = 5:
    //    - i = 11: dp[11] = dp[11] || dp[6] = true || true = true
    //    - i = 10: dp[10] = dp[10] || dp[5] = false || true = true
    //    - i = 9: dp[9] = dp[9] || dp[4] = false || false = false
    //    - i = 8: dp[8] = dp[8] || dp[3] = false || false = false
    //    - i = 7: dp[7] = dp[7] || dp[2] = false || false = false
    //    - i = 6: dp[6] = dp[6] || dp[1] = true || true = true
    //    - i = 5: dp[5] = dp[5] || dp[0] = true || true = true
    //    - dp = [true, true, false, false, false, true, true, false, false, false, true, true]
    // 9. 遍历结束
    // 10. 返回 dp[target] 即 dp[11]
    // 最终结果: true (因为 dp[11] 为 true，表示存在子集和为 11，例如 {11} 或 {1, 5, 5})
    */
};

// 主函数，程序的入口点
int main(){
    int x;            // 声明一个整型变量用于临时存储输入的单个数字
    vector<int> nums; // 声明一个整数向量用于存储输入的序列
    cout << "请输入整数序列 (以空格分隔, 按 Enter 结束输入): "; // 提示用户输入

    // 使用循环从控制台读取一行输入的数字，直到遇到换行符或文件结束符
    while (cin >> x) { 
        nums.push_back(x); // 将读取到的数字 x 添加到 nums 向量的末尾
        if (cin.get() == '\n') { // 检查下一个字符是否是换行符
            break; // 如果是换行符，则结束循环
        }
    }

    Solution sol; // 创建 Solution 类的一个实例 (对象)
    // 调用 sol 对象的 canPartition 方法，传入输入的序列 nums
    bool result = sol.canPartition(nums);
    // 根据题目要求，输出 "true" 或 "false
