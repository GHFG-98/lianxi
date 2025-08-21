// 引入 C++ 标准库，用于输入输出操作
#include <iostream>
// 引入 C++ 标准库，用于使用 vector（动态数组）
#include <vector>
// 使用 std 命名空间，避免每次使用标准库成员时写 std::
using namespace std;

// 定义一个名为 Solution 的类，用于解决子集生成问题
class Solution {
public:
    // 定义一个二维向量 res，用于存储所有非空子集
    // 例如，对于输入 [1, 2]，res 最终会包含：[1], [2], [1, 2]
    vector<vector<int>> res;
    
    // 回溯函数，用于生成所有可能的子集
    // 参数 nums: 原始输入数组，例如 [1, 2, 3]
    // 参数 index: 当前考虑的数字在 nums 中的索引，用于控制搜索起点
    // 参数 curr: 当前正在构建的子集，例如在某一时刻可能是 [1]
    void backtrack(vector<int>& nums, int index, vector<int>& curr) {
        // 如果当前构建的子集非空，就将它加入到结果集中
        // 例如，当 curr 是 [1] 或 [1, 2] 时，就会被加入到 res
        if (!curr.empty()) {
            res.push_back(curr);
        }

        // 从当前索引 index 开始，依次尝试选择后面的每个数字
        // 这样可以保证：
        // 1. 不会重复生成子集（因为每次只考虑当前数字后面的数字）
        // 2. 生成的子集是有序的（因为按照数组顺序选择）
        for (int i = index; i < nums.size(); i++) {
            // 选择当前数字，将其加入到当前子集 curr 中
            // 例如，如果 curr 是 [1]，nums[i] 是 2，
            // 执行后 curr 变成 [1, 2]
            curr.push_back(nums[i]);

            // 递归调用 backtrack，继续选择后面的数字
            // 注意这里传入的是 i + 1，表示下一轮只能选择当前数字后面的数字
            // 这样可以避免重复，例如防止生成 [1, 2] 和 [2, 1]
            backtrack(nums, i + 1, curr);

            // 回溯：撤销选择，将当前数字从子集中删除
            // 这样可以尝试其他可能的选择
            // 例如，当处理完 [1, 2] 后，删除 2，
            // 这样后面可以尝试将 3 加入到 [1] 中，生成 [1, 3]
            curr.pop_back();
        }
    }
    
    // 主函数，用于生成输入数组的所有非空子集
    // 参数 nums: 输入数组，例如 [1, 2, 3]
    // 返回值: 包含所有非空子集的二维向量
    vector<vector<int>> subsets(vector<int>& nums) {
        // 创建一个空向量 curr，用于在回溯过程中构建当前子集
        vector<int> curr;
        // 调用回溯函数，从索引 0 开始生成所有可能的子集
        backtrack(nums, 0, curr);
        // 返回结果集
        return res;
    }
};

// 主函数，程序的入口点
int main(){
    // 创建一个向量 nums，用于存储输入的数字
    vector<int> nums;
    // 声明一个变量 x，用于临时存储每个输入的数字
    int x;

    // 持续读取输入的数字，直到输入结束（按 Ctrl+Z 或 Ctrl+D）
    // 例如输入：1 2 3 回车 Ctrl+Z
    while(cin >> x){
        nums.push_back(x);
    }
    
    // 创建 Solution 类的实例
    Solution sol;
    // 调用 subsets 函数生成所有非空子集
    // 例如，输入 [1, 2, 3] 会生成：
    // [1], [2], [3], [1, 2], [1, 3], [2, 3], [1, 2, 3]
    vector<vector<int>> ans = sol.subsets(nums);
    
    // 输出所有生成的子集
    // 每个子集占一行，子集内的数字用空格分隔
    for(auto &subset : ans){
        // 遍历当前子集中的每个数字
        for(int i = 0; i < subset.size(); i++){
            // 输出当前数字
            cout << subset[i];
            // 如果不是最后一个数字，则在后面加一个空格
            if(i != subset.size()-1) cout << " ";
        }
        // 每个子集输出完后换行
        cout << "\n";
    }
    return 0;
}
