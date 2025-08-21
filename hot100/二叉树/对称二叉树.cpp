// 包含所需的C++标准库头文件
#include <iostream>   // 用于输入输出
#include <vector>    // 用于存储数组
#include <queue>     // 用于实现层序遍历
#include <sstream>   // 用于字符串流处理
using namespace std;

// 定义二叉树节点结构体
struct TreeNode {
    int val;                // 节点值
    TreeNode *left, *right; // 左右子节点指针
    // 构造函数：初始化节点值和指针
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

class Solution {
public:
    // 判断二叉树是否对称的主函数
    // 参数：root - 二叉树的根节点
    // 返回值：true - 对称，false - 不对称
    //
    // 示例：对于以下二叉树：
    //       1
    //      / \
    //     2   2
    //    / \ / \
    //   3  4 4  3
    // 返回true，因为它是对称的
    bool isSymmetric(TreeNode* root) {
        // 空树被认为是对称的
        if (!root) return true;
        // 调用辅助函数判断左右子树是否互为镜像
        return isMirror(root->left, root->right);
    }

private:
    // 递归判断两个子树是否互为镜像的辅助函数
    // 参数：left, right - 需要判断的两个子树的根节点
    // 返回值：true - 两子树互为镜像，false - 不互为镜像
    //
    // 递归判断过程示例（以上图为例）：
    // 1. isMirror(2, 2)  // 比较根节点下的左右两个2
    //    - 值相等(2 == 2)
    //    - 递归比较：
    //      a. isMirror(3, 3)  // 比较外侧节点
    //      b. isMirror(4, 4)  // 比较内侧节点
    bool isMirror(TreeNode* left, TreeNode* right) {
        // 递归执行流程示例（以示例树为例）：
        //       1
        //      / \
        //     2   2
        //    / \ / \
        //   3  4 4  3
        //
        // 第一层递归：isMirror(2, 2)  // 根节点1的左右子节点
        //   - 检查：两节点都不为空 ✓
        //   - 比较：2 == 2 ✓
        //   - 递归调用：
        //     1. isMirror(3, 3)  // 比较外侧节点
        //        - 检查：两节点都不为空 ✓
        //        - 比较：3 == 3 ✓
        //        - 递归调用：
        //          a. isMirror(null, null) -> true  // 左节点3的左子树和右节点3的右子树
        //          b. isMirror(null, null) -> true  // 左节点3的右子树和右节点3的左子树
        //        - 返回：true
        //     2. isMirror(4, 4)  // 比较内侧节点
        //        - 检查：两节点都不为空 ✓
        //        - 比较：4 == 4 ✓
        //        - 递归调用：
        //          a. isMirror(null, null) -> true  // 左节点4的左子树和右节点4的右子树
        //          b. isMirror(null, null) -> true  // 左节点4的右子树和右节点4的左子树
        //        - 返回：true
        //   - 返回：true（因为所有子调用都返回true）
        
        // 基准情况1：两个节点都为空，认为是对称的
        // 例如：叶子节点的子节点比较 isMirror(null, null)
        if (!left && !right) return true;
        
        // 基准情况2：只有一个节点为空，不对称
        // 例如：如果树是这样的：2 和 2
        //                      /     \
        //                     3       null  -> 不对称
        if (!left || !right) return false;
        
        // 递归判断三个条件：
        // 1. 当前节点值相等
        // 2. left的左子树和right的右子树互为镜像
        // 3. left的右子树和right的左子树互为镜像
        return (left->val == right->val) 
            && isMirror(left->left, right->right)  // 比较外侧节点
            && isMirror(left->right, right->left); // 比较内侧节点
    }
};

// 辅助函数：根据层序遍历序列构造二叉树
// 参数：nodes - 存储节点值的字符串数组，"null"表示空节点
// 返回值：构造好的二叉树的根节点
//
// 示例输入：1 2 2 3 4 4 3
// 构造二叉树过程：
//       1            第1层：创建根节点1
//      / \           第2层：创建节点2、2
//     2   2          第3层：创建节点3、4、4、3
//    / \ / \
//   3  4 4  3
//
// 构建过程说明：
// 1. 首先创建根节点1
// 2. 将1的左右子节点2、2依次创建并连接
// 3. 按从左到右顺序创建并连接剩余节点3、4、4、3
TreeNode* buildTree(const vector<string>& nodes) {
    // 处理空树的情况
    if (nodes.empty() || nodes[0] == "null") {
        return nullptr;
    }
    
    // 创建根节点
    TreeNode* root = new TreeNode(stoi(nodes[0]));
    queue<TreeNode*> q;  // 使用队列实现层序构建
    q.push(root);       // 将根节点入队
    int idx = 1;        // 从第二个节点开始处理
    
    // 当队列不为空且还有节点需要处理时继续循环
    while (!q.empty() && idx < (int)nodes.size()) {
        // 获取当前要处理的父节点
        TreeNode* current = q.front();
        q.pop();  // 父节点出队
        
        // 处理左子节点
        if (idx < (int)nodes.size() && nodes[idx] != "null") {
            current->left = new TreeNode(stoi(nodes[idx]));
            q.push(current->left);  // 新建的左子节点入队
        }
        idx++;  // 移动到下一个节点
        
        // 处理右子节点
        if (idx < (int)nodes.size() && nodes[idx] != "null") {
            current->right = new TreeNode(stoi(nodes[idx]));
            q.push(current->right);  // 新建的右子节点入队
        }
        idx++;  // 移动到下一个节点
    }
    
    return root;  // 返回构造好的树的根节点
}

// 主函数：程序入口
// 输入格式：空格分隔的节点值序列，例如："1 2 2 3 4 4 3"
// 输出："true" 如果树是对称的，"false" 如果树不是对称的
int main() {
    // 读取输入数据
    string line;
    getline(cin, line);  // 读取一行输入
    
    // 使用字符串流分割输入数据
    stringstream ss(line);
    vector<string> values;  // 存储节点值
    string val;
    while (ss >> val) values.push_back(val);  // 将输入数据存入vector
    
    // 创建解决方案对象
    Solution solution;
    
    // 构建二叉树并判断是否对称
    TreeNode* root = buildTree(values);  // 根据输入构建二叉树
    cout << (solution.isSymmetric(root) ? "true" : "false") << endl;  // 输出判断结果
    
    return 0;  // 程序正常结束
}
