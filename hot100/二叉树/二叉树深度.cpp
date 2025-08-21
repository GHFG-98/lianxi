// 包含必要的C++标准库头文件
#include <iostream>   // 输入输出流
#include <sstream>    // 字符串流处理
#include <string>     // 字符串操作
#include <vector>     // 动态数组容器
#include <queue>      // 队列数据结构
#include <algorithm>  // 算法操作(如max函数)
using namespace std;  // 使用标准命名空间，避免std::前缀

// 定义二叉树节点结构体
// 每个节点包含:
// - val: 节点存储的整数值
// - left: 指向左子节点的指针
// - right: 指向右子节点的指针
struct TreeNode {
    int val;                // 节点存储的数据值
    TreeNode* left;         // 左子节点指针，初始化为nullptr
    TreeNode* right;        // 右子节点指针，初始化为nullptr
    TreeNode(int x): val(x), left(nullptr), right(nullptr) {}  // 构造函数
};

// 根据层次遍历结果构造二叉树
// 参数: tokens - 包含层次遍历结果的字符串vector，"null"表示空节点
// 返回值: 指向构建好的二叉树根节点的指针
TreeNode* buildTree(const vector<string>& tokens) {
    // 处理空输入或根节点为空的情况
    if (tokens.empty() || tokens[0] == "null")
        return nullptr;
    
    // 创建根节点，将第一个元素转换为整数
    TreeNode* root = new TreeNode(stoi(tokens[0]));
    queue<TreeNode*> q;  // 辅助队列，用于按层次构建树
    q.push(root);        // 根节点入队
    
    int i = 1;  // 从第二个元素开始处理
    while (i < tokens.size()) {
        TreeNode* current = q.front();  // 获取当前处理的节点
        q.pop();  // 当前节点出队
        
        // 构造左子节点
        if (i < tokens.size() && tokens[i] != "null") {
            current->left = new TreeNode(stoi(tokens[i]));  // 创建新节点
            q.push(current->left);  // 左子节点入队
        }
        i++;  // 移动到下一个元素
        
        // 构造右子节点
        if (i < tokens.size() && tokens[i] != "null") {
            current->right = new TreeNode(stoi(tokens[i]));  // 创建新节点
            q.push(current->right);  // 右子节点入队
        }
        i++;  // 移动到下一个元素
    }
    return root;  // 返回构建好的树根节点
}

// 递归计算二叉树的最大深度
// 参数: root - 指向二叉树根节点的指针
// 返回值: 树的最大深度(根节点到最远叶子节点的路径长度)
// 递归终止条件: 空节点的深度为0
// 递归过程: 当前节点的深度 = 1 + max(左子树深度, 右子树深度)
int maxDepth(TreeNode* root) {
    if (root == nullptr)  // 空树深度为0
        return 0;
    // 递归计算左右子树深度，取较大值加1
    return 1 + max(maxDepth(root->left), maxDepth(root->right));
}

int main() {
    // 优化输入输出流性能
    ios::sync_with_stdio(false);  // 取消C++与C标准库的同步
    cin.tie(nullptr);             // 解除cin与cout的绑定
    
    // 读取输入数据
    string input;
    getline(cin, input);  // 读取整行输入
    
    // 使用字符串流分割输入数据
    istringstream iss(input);
    vector<string> tokens;  // 存储分割后的字符串
    string token;
    while (iss >> token) {  // 逐个读取分割的字符串
        tokens.push_back(token);
    }
    
    // 构建二叉树
    TreeNode* root = buildTree(tokens);
    
    // 计算并输出最大深度
    cout << maxDepth(root);
    
    return 0;  // 程序正常结束
}
