// 引入必要的C++标准库
#include <iostream>  // 用于输入输出操作
#include <vector>    // 用于使用动态数组
using namespace std; // 使用标准命名空间

// 定义Solution类，包含求解组合总和问题的方法
class Solution {
public:
    // 回溯函数：用于寻找所有和为target的组合
    // 参数说明：
    // - start: 当前可以选择的起始位置，避免重复选择前面的元素
    // - target: 当前还需要凑齐的目标和
    // - candidates: 候选数字数组
    // - path: 当前已经选择的数字路径
    // - res: 存储所有满足条件的组合结果
    void backtrack(int start, int target, vector<int>& candidates, vector<int>& path, vector<vector<int>>& res) {
        // 递归终止条件：如果目标和为0，说明当前路径中的数字和等于原始目标值
        // 例如：原始目标为7，当前path为[2,2,3]，此时target为0，找到一个有效组合
        if (target == 0) {  // 如果目标为 0，说明找到一个组合，加入结果
            res.push_back(path); // 将当前路径添加到结果集中
            return; // 结束当前递归
        }

        // 从start开始遍历候选数组，尝试选择每个数字
        // 例如：candidates=[2,3,6,7]，如果start=0，则尝试从2开始选择
        for (int i = start; i < candidates.size(); i++) {
            // 剪枝：如果当前数字大于目标值，则无法构成解，直接跳过
            // 例如：当前target=5，如果candidates[i]=7，则跳过7
            if (candidates[i] > target) continue;  // 当前数字大于目标，跳过
            
            // 选择当前数字，将其加入路径
            path.push_back(candidates[i]); // 例如：path=[2]，再选择一个2，path变为[2,2]
            
            // 递归调用，注意：
            // 1. 起始位置仍为i，因为可以重复选择同一个数字
            // 2. 目标值减去当前选择的数字
            // 例如：选择了2，target从7变为5，继续寻找和为5的组合
            backtrack(i, target - candidates[i], candidates, path, res);  // 继续选择
            
            // 回溯：撤销最后的选择，尝试其他可能的组合
            // 例如：path=[2,2,3]回溯后变为[2,2]，然后可以尝试其他数字
            path.pop_back();  // 回溯，移除最后一个数字
        }
    }

    // 主函数：求解组合总和问题
    // 参数说明：
    // - candidates: 候选数字数组，例如[2,3,6,7]
    // - target: 目标和，例如7
    // 返回值：所有可能的组合，例如对于上述输入，返回[[2,2,3],[7]]
    vector<vector<int>> combinationSum(vector<int>& candidates, int target) {
        vector<vector<int>> res; // 存储所有满足条件的组合
        vector<int> path;       // 当前选择的路径
        backtrack(0, target, candidates, path, res); // 从索引0开始回溯搜索
        return res; // 返回所有组合结果
    }
};

// 主函数：程序入口
int main() {
    int n, target;
    // 读取候选数字的个数和目标和
    // 例如：输入 4 7 表示有4个候选数字，目标和为7
    cin >> n >> target;
    
    // 读取n个候选数字
    // 例如：输入 2 3 6 7 表示候选数字为[2,3,6,7]
    vector<int> candidates(n);
    for (int i = 0; i < n; i++) {
        cin >> candidates[i];
    }
    
    // 创建Solution对象并调用combinationSum方法求解
    Solution solution;
    vector<vector<int>> result = solution.combinationSum(candidates, target);
    
    // 输出所有满足条件的组合
    // 例如：对于输入 4 7 和 2 3 6 7，输出：
    // 2 2 3
    // 7
    for (auto& combo : result) {
        for (int num : combo) {
            cout << num << " ";
        }
        cout << endl;
    }

    return 0;
}
