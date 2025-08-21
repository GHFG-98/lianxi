// 引入 C++ 标准库，用于输入输出操作 (如 cout, cin)
#include <iostream>
// 引入 C++ 标准库，用于使用 vector（动态数组）
#include <vector>
// 使用 std 命名空间，这样就不需要在每次使用标准库成员（如 vector, cout）时写 std::
using namespace std;

// 定义一个名为 Solution 的类，用于封装解决全排列问题的方法
class Solution {
public:
    // 定义一个二维向量 result，用于存储所有生成的全排列结果
    // 每个内部向量代表一个排列
    // 例如，对于输入 [1, 2]，result 最终会包含 [[1, 2], [2, 1]]
    vector<vector<int>> result;

    // 定义回溯函数 backtrack，这是实现全排列的核心逻辑
    // 参数 nums: 原始输入数组，包含需要排列的数字，例如 [1, 2, 3]
    // 参数 current: 当前正在构建的排列，例如在某一时刻可能是 [1]
    // 参数 used: 一个布尔类型的向量，标记 nums 中的元素是否已经被用在 current 排列中
    //           used[i] 为 true 表示 nums[i] 已经被使用
    void backtrack(vector<int>& nums, vector<int>& current, vector<bool>& used) {
        // **递归终止条件**：
        // 如果当前构建的排列 current 的长度等于原始数组 nums 的长度
        // 说明我们已经找到了一个完整的排列
        if (current.size() == nums.size()) {
            // 将这个完整的排列 current 添加到最终结果 result 中
            result.push_back(current);
            // 结束当前递归分支，返回上一层
            return;
        }
        
        // **遍历选择列表**：
        // 遍历原始数组 nums 中的每一个元素
        // i 代表当前考虑的元素的索引
        for (int i = 0; i < nums.size(); ++i) {
            // **剪枝**：
            // 如果索引为 i 的元素 nums[i] 已经被使用过了 (used[i] 为 true)
            // 则跳过这个元素，继续下一次循环，尝试下一个元素
            // 这是为了确保每个数字在一个排列中只出现一次
            if (used[i]) continue;
            
            // **做出选择**：
            // 标记索引为 i 的元素 nums[i] 为已使用
            used[i] = true;
            // 将当前元素 nums[i] 添加到正在构建的排列 current 的末尾
            current.push_back(nums[i]);
            
            // **进入下一层决策**：
            // 递归调用 backtrack 函数，继续构建排列的下一个位置
            // 将更新后的 current 和 used 传递下去
            backtrack(nums, current, used);
            
            // **撤销选择（回溯）**：
            // 当从下一层递归返回后，需要撤销当前的选择，以便尝试其他的可能性
            // 将刚刚添加到 current 末尾的元素移除
            current.pop_back();
            // 将索引为 i 的元素 nums[i] 标记为未使用，这样它可以在其他分支中被选择
            used[i] = false;
        }
    }

    // 公有成员函数 permute，是用户调用的入口函数
    // 参数 nums: 包含需要排列的数字的向量，例如 [1, 2, 3]
    // 返回值: 一个包含所有全排列的二维向量
    vector<vector<int>> permute(vector<int>& nums) {
        // 创建一个布尔向量 used，大小与 nums 相同，并初始化所有元素为 false
        // 表示初始状态下，所有数字都未使用
        vector<bool> used(nums.size(), false);
        // 创建一个空向量 current，用于存储当前正在构建的排列
        vector<int> current;
        // 调用回溯函数 backtrack，开始生成全排列的过程
        // 初始调用时，current 为空，used 全为 false
        backtrack(nums, current, used);
        // 返回存储所有结果的二维向量 result
        return result;
    }
};

// 主函数 main，程序的入口点，用于处理输入和输出
int main() {
    // 创建 Solution 类的一个实例（对象）
    Solution solution;
    // 创建一个空向量 nums，用于存储从输入读取的数字
    vector<int> nums;
    // 声明一个整型变量 num，用于临时存储读取的每个数字
    int num;
    
    // **读取输入**：
    // 使用 while 循环和 cin 从标准输入读取数字
    // 例如，用户输入: 1 2 3 (然后按 Enter)
    while (cin >> num) {
        // 将读取到的数字 num 添加到向量 nums 的末尾
        nums.push_back(num);
        // 检查输入流中的下一个字符是否是换行符 ('\n')
        // 如果是换行符，表示用户输入结束，跳出循环
        // cin.get() 会读取并消耗掉这个换行符
        if (cin.get() == '\n') break;
    }
    
    // **调用核心逻辑**：
    // 调用 solution 对象的 permute 方法，传入存储了输入数字的 nums 向量
    // 该方法会返回一个包含所有全排列的二维向量 res
    // 例如，如果 nums 是 [1, 2, 3]，res 会是 [[1, 2, 3], [1, 3, 2], [2, 1, 3], [2, 3, 1], [3, 1, 2], [3, 2, 1]]
    vector<vector<int>> res = solution.permute(nums);
    
    // **输出结果**：
    // 使用范围 기반 for 循环遍历二维向量 res 中的每一个排列 perm
    for (const auto& perm : res) {
        // 遍历当前排列 perm 中的每一个数字
        for (int i = 0; i < perm.size(); ++i) {
            // 如果不是排列的第一个数字，则在数字前输出一个空格，用于分隔
            if (i != 0) cout << " ";
            // 输出当前数字
            cout << perm[i];
        }
        // 输出完一个排列后，换行
        cout << endl;
    }
    
    // main 函数返回 0，表示程序正常结束
    return 0;
}
