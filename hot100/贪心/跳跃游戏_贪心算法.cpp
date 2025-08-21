#include <iostream>  // 包含输入输出流库，用于cin和cout
#include <vector>    // 包含向量库，用于存储跳跃步数
#include <sstream>   // 包含字符串流库，用于从字符串中读取数字
#include <algorithm> // 包含算法库，用于max函数
using namespace std; // 使用标准命名空间，简化代码

// 题目要求：给定一个非负整数数组 nums ，你最初位于数组的 第一个下标 。
//          数组中的每个元素代表你在该位置可以跳跃的最大长度。
//          判断你是否能够到达最后一个下标。
// 算法思想：贪心算法。维护一个变量 max_reach，表示当前能够到达的最远下标。
//          遍历数组，对于每个位置 i：
//          1. 如果 i > max_reach，说明当前位置不可达，直接返回 false。
//          2. 否则，更新 max_reach = max(max_reach, i + nums[i])，即尝试从当前位置跳跃，看能否到达更远的地方。
//          3. 如果 max_reach >= n - 1（最后一个下标），说明已经可以到达终点，直接返回 true。
// 时间复杂度：O(n)，只需要遍历一次数组。
// 空间复杂度：O(1)，只需要常数个额外变量。

// 定义 Solution 类，封装跳跃游戏判断函数
class Solution {
public:
    // 判断是否可以跳到最后一个下标
    // 参数: nums - 一个包含非负整数的向量，表示每个位置的最大跳跃长度
    // 返回: 如果可以到达最后一个下标，返回 true；否则返回 false
    bool canJump(vector<int>& nums) {
        // 初始化 max_reach 为 0，表示初始时只能到达下标 0
        int max_reach = 0; 
        // 获取数组的大小
        int n = nums.size();
        // 遍历数组中的每个位置 i，从 0 到 n-1
        for (int i = 0; i < n; i++) {
            // 检查当前位置 i 是否可达。如果 i 比当前能到达的最远距离 max_reach 还要大，
            // 说明我们无法到达位置 i，因此也无法到达终点，返回 false。
            if (i > max_reach) return false;
            // 更新 max_reach：从当前位置 i 出发，最远可以跳到 i + nums[i]。
            // 我们取当前的 max_reach 和 i + nums[i] 中的较大值，作为新的最远可达距离。
            // 这体现了贪心策略：总是尽可能地跳得更远。
            max_reach = max(max_reach, i + nums[i]);
            // 检查是否已经可以到达或越过最后一个下标 (n - 1)。
            // 如果是，说明可以成功到达终点，直接返回 true，无需继续遍历。
            if (max_reach >= n - 1) return true;
        }
        // 如果循环正常结束，意味着在循环中从未提前返回 true，
        // 但也没有在某个位置 i 遇到 i > max_reach 的情况。
        // 这通常发生在只有一个元素或者所有元素都能到达的情况下。
        // 然而，根据循环内的逻辑，如果能到达最后一个下标，应该在循环内就返回 true 了。
        // 因此，如果循环结束还没返回 true，理论上意味着无法到达（除非n=0或n=1的情况，但循环条件和内部判断已覆盖）。
        // 但为了代码完整性，这里返回 false。实际上，对于能到达的情况，循环内会提前返回 true。
        // 另一种理解是：如果循环结束，意味着遍历了所有位置，但 max_reach 始终未能达到 n-1。
        return false; 
    }
};

// 主函数，程序的入口点
int main() {
    // 优化输入输出速度，解除 C++ 标准流与 C 标准流的同步
    ios::sync_with_stdio(false);
    // 解除 cin 和 cout 的绑定，进一步加速
    cin.tie(nullptr);
    string line; // 用于存储读取的整行输入
    // 读取标准输入的一整行
    getline(cin, line);
    // 创建一个字符串输入流，用读取到的行初始化
    istringstream iss(line);
    vector<int> nums; // 创建一个空的整数向量，用于存储解析出的数字
    int num;          // 临时变量，用于存储每次从字符串流中读取的数字
    // 使用 while 循环和字符串流 iss 读取所有数字
    while (iss >> num) {
        // 将读取到的数字添加到 nums 向量的末尾
        nums.push_back(num);
    }
    Solution sol; // 创建 Solution 类的一个实例（对象）
    // 调用 sol 对象的 canJump 方法，传入数字向量 nums
    // 使用三元运算符根据返回的布尔值输出 "true" 或 "false"
    cout << (sol.canJump(nums) ? "true" : "false") << "\n"; // 输出结果并换行
    // 程序正常结束，返回 0
    return 0;
}

// 示例执行过程（以 nums = [2, 3, 1, 1, 4] 为例, n = 5）：

// 1. 初始化：max_reach = 0, n = 5

// 2. 遍历 i = 0:
//    - i (0) <= max_reach (0) ? 是
//    - max_reach = max(0, 0 + nums[0]=2) = 2
//    - max_reach (2) >= n - 1 (4) ? 否
//    - 状态：max_reach = 2

// 3. 遍历 i = 1:
//    - i (1) <= max_reach (2) ? 是
//    - max_reach = max(2, 1 + nums[1]=3) = max(2, 4) = 4
//    - max_reach (4) >= n - 1 (4) ? 是 -> 返回 true

// 最终输出：true

// 示例执行过程（以 nums = [3, 2, 1, 0, 4] 为例, n = 5）：

// 1. 初始化：max_reach = 0, n = 5

// 2. 遍历 i = 0:
//    - i (0) <= max_reach (0) ? 是
//    - max_reach = max(0, 0 + nums[0]=3) = 3
//    - max_reach (3) >= n - 1 (4) ? 否
//    - 状态：max_reach = 3

// 3. 遍历 i = 1:
//    - i (1) <= max_reach (3) ? 是
//    - max_reach = max(3, 1 + nums[1]=2) = max(3, 3) = 3
//    - max_reach (3) >= n - 1 (4) ? 否
//    - 状态：max_reach = 3

// 4. 遍历 i = 2:
//    - i (2) <= max_reach (3) ? 是
//    - max_reach = max(3, 2 + nums[2]=1) = max(3, 3) = 3
//    - max_reach (3) >= n - 1 (4) ? 否
//    - 状态：max_reach = 3

// 5. 遍历 i = 3:
//    - i (3) <= max_reach (3) ? 是
//    - max_reach = max(3, 3 + nums[3]=0) = max(3, 3) = 3
//    - max_reach (3) >= n - 1 (4) ? 否
//    - 状态：max_reach = 3

// 6. 遍历 i = 4:
//    - i (4) <= max_reach (3) ? 否 -> 返回 false

// 最终输出：false
