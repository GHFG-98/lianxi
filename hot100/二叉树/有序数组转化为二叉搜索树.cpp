// 包含所需的C++标准库头文件
#include <iostream>   // 用于输入输出
#include <vector>    // 用于存储数组
#include <queue>     // 用于实现层序遍历

using namespace std;  // 使用标准命名空间

class Solution {
public:
    // 定义二叉树节点结构体
    struct TreeNode {
        int val;                // 节点值
        TreeNode* left;         // 左子节点指针
        TreeNode* right;        // 右子节点指针
        // 构造函数：初始化节点值和指针
        TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    };

    // 示例：对于输入数组 [-10,-3,0,5,9]
    // 构造的平衡BST如下：
    //       0
    //      / \
    //    -3   9
    //    /   /
    //  -10   5

    // 递归构建平衡二叉搜索树的辅助函数
    // 参数说明：
    // - nums: 有序数组
    // - left: 当前处理的数组左边界
    // - right: 当前处理的数组右边界
    // 返回值：构建好的子树的根节点
    //
    // 递归构建过程示例（以[-10,-3,0,5,9]为例）：
    // 1. 第一次调用：left=0, right=4
    //    mid=2, nums[2]=0作为根节点
    //    /                      \
    // 2. left=0, right=1    3. left=3, right=4
    //    mid=0, nums[0]=-10     mid=3, nums[3]=5
    //    /           \          /           \
    // null    nums[1]=-3    null     nums[4]=9
    TreeNode* sortedArrayToBST(vector<int>& nums, int left, int right) {
        // 基准情况：如果左边界大于右边界，返回空节点
        if (left > right) return nullptr;
        
        // 选择中间位置作为根节点
        // 使用(right-left)/2避免整数溢出
        int mid = left + (right - left) / 2;
        
        // 创建根节点
        TreeNode* root = new TreeNode(nums[mid]);
        
        // 递归构建左子树：使用mid左边的元素
        root->left = sortedArrayToBST(nums, left, mid - 1);
        
        // 递归构建右子树：使用mid右边的元素
        root->right = sortedArrayToBST(nums, mid + 1, right);
        
        return root;  // 返回构建好的子树根节点
    }

    // 将有序数组转换为平衡二叉搜索树的主函数
    // 参数：nums - 输入的有序数组
    // 返回值：构建好的平衡BST的根节点
    TreeNode* sortedArrayToBST(vector<int>& nums) {
        // 调用辅助函数，传入数组和初始范围[0, size-1]
        return sortedArrayToBST(nums, 0, nums.size() - 1);
    }

    // 层序遍历输出二叉搜索树
    // 参数：root - BST的根节点
    // 返回值：包含层序遍历结果的字符串数组
    //
    // 示例：对于如下BST：
    //       0
    //      / \
    //    -3   9
    //    /   /
    //  -10   5
    // 输出：["0", "-3", "9", "-10", "null", "5"]
    vector<string> levelOrder(TreeNode* root) {
        // 处理空树的情况
        if (!root) return {};
        
        vector<string> result;     // 存储遍历结果
        queue<TreeNode*> q;        // 用于层序遍历的队列
        q.push(root);              // 根节点入队

        // 当队列不为空时继续处理
        while (!q.empty()) {
            // 获取并移除队首节点
            TreeNode* node = q.front();
            q.pop();
            
            if (node) {  // 如果当前节点不为空
                // 将节点值转换为字符串并添加到结果中
                result.push_back(to_string(node->val));
                // 将左右子节点入队（无论是否为空）
                q.push(node->left);
                q.push(node->right);
            } else {  // 如果当前节点为空
                result.push_back("null");  // 添加"null"标记
            }
        }

        // 去除末尾的"null"值，使输出更简洁
        while (!result.empty() && result.back() == "null") {
            result.pop_back();
        }

        return result;  // 返回层序遍历结果
    }
};

// 主函数：程序入口
// 输入格式：
// 第一行：数组长度n
// 第二行：n个升序排列的整数
//
// 示例输入：
// 5
// -10 -3 0 5 9
//
// 示例输出：
// 0 -3 9 -10 null 5
//
// 输出说明：表示构建的BST结构为：
//       0
//      / \
//    -3   9
//    /   /
//  -10   5
int main() {
    // 读取数组长度
    int n;
    cin >> n;
    
    // 读取有序数组
    vector<int> nums(n);
    for (int i = 0; i < n; i++) cin >> nums[i];

    // 创建解决方案对象并构建平衡BST
    Solution solution;
    Solution::TreeNode* root = solution.sortedArrayToBST(nums);
    
    // 获取层序遍历结果
    vector<string> output = solution.levelOrder(root);

    // 输出结果，节点值之间用空格分隔
    for (size_t i = 0; i < output.size(); i++) {
        if (i > 0) cout << " ";  // 除第一个值外，其他值前加空格
        cout << output[i];
    }
    cout << endl;  // 输出换行

    return 0;  // 程序正常结束
}

