// 包含必要的C++标准库头文件
#include <iostream>   // 用于输入输出操作
#include <vector>    // 用于存储动态数组
#include <string>    // 用于字符串处理
#include <sstream>   // 用于字符串流处理
#include <queue>     // 用于实现层序遍历
using namespace std;

// 定义二叉树节点结构体
struct TreeNode {
    int val;                // 节点值
    TreeNode* left;         // 左子节点指针
    TreeNode* right;        // 右子节点指针
    // 构造函数：初始化节点值和指针
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

class Solution {
private:
    // 类成员变量：记录遍历过程中找到的最大直径
    int maxDiameter = 0;

    // 递归计算节点的深度并更新最大直径
    // 参数：node - 当前处理的节点
    // 返回值：以当前节点为根的子树的最大深度
    //
    // 示例：对于以下二叉树
    //       1
    //      / \
    //     2   3
    //    / \
    //   4   5
    //
    // 递归执行流程：
    // 1. depth(1)
    //    - 计算左子树depth(2)
    //      * 计算depth(4) -> 返回1
    //      * 计算depth(5) -> 返回1
    //      * 更新maxDiameter = max(0, 1+1) = 2
    //      * 返回max(1,1)+1 = 2
    //    - 计算右子树depth(3) -> 返回1
    //    - 更新maxDiameter = max(2, 2+1) = 3
    //    - 返回max(2,1)+1 = 3
    int depth(TreeNode* node) {
        // 基准情况：空节点深度为0
        if (!node) return 0;
        
        // 递归计算左子树的深度
        int leftDepth = depth(node->left);
        // 递归计算右子树的深度
        int rightDepth = depth(node->right);
        
        // 更新最大直径
        // 直径 = 左子树深度 + 右子树深度
        maxDiameter = max(maxDiameter, leftDepth + rightDepth);
        
        // 返回当前子树的最大深度
        // 深度 = max(左子树深度, 右子树深度) + 1
        return max(leftDepth, rightDepth) + 1;
    }

public:
    // 计算二叉树的直径
    // 直径定义：任意两个节点之间的最长路径的长度
    // 参数：root - 二叉树的根节点
    // 返回值：整棵树的最大直径
    int diameterOfBinaryTree(TreeNode* root) {
        depth(root);        // 调用递归函数计算深度并更新最大直径
        return maxDiameter; // 返回计算得到的最大直径
    }
};

// 根据层次遍历结果构造二叉树
// 参数：tokens - 存储节点值的字符串数组，"null"表示空节点
// 返回值：构造好的二叉树的根节点
TreeNode* buildTree(const vector<string>& tokens) {
    // 处理空树的情况
    if (tokens.empty() || tokens[0] == "null")
        return nullptr;
    
    // 创建根节点
    TreeNode* root = new TreeNode(stoi(tokens[0]));
    queue<TreeNode*> q;     // 使用队列实现层序构建
    q.push(root);          // 将根节点入队
    int i = 1;             // 从第二个节点开始处理
    
    // 当队列不为空且还有节点需要处理时继续循环
    while (i < tokens.size()) {
        // 获取当前要处理的父节点
        TreeNode* current = q.front();
        q.pop();           // 父节点出队
        
        // 处理左子节点
        if (i < tokens.size() && tokens[i] != "null") {
            current->left = new TreeNode(stoi(tokens[i]));
            q.push(current->left);  // 新建的左子节点入队
        }
        i++;               // 移动到下一个节点
        
        // 处理右子节点
        if (i < tokens.size() && tokens[i] != "null") {
            current->right = new TreeNode(stoi(tokens[i]));
            q.push(current->right);  // 新建的右子节点入队
        }
        i++;               // 移动到下一个节点
    }
    return root;           // 返回构造好的树的根节点
}

// 主函数：程序入口
int main() {
    // 读取输入数据
    string input;
    getline(cin, input);   // 读取一行输入
    
    // 使用字符串流分割输入数据
    istringstream iss(input);
    vector<string> data;    // 存储节点值
    string val;
    
    // 将输入数据存入vector
    while (iss >> val) {
        data.push_back(val);
    }

    // 构建二叉树并计算直径
    TreeNode* root = buildTree(data);           // 根据输入构建二叉树
    Solution solution;
    cout << solution.diameterOfBinaryTree(root) << endl;  // 计算并输出直径
    
    return 0;              // 程序正常结束
}

