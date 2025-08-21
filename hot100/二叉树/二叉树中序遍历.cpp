// 包含C++标准库中的所有常用头文件
#include <bits/stdc++.h>
using namespace std;  // 使用标准命名空间

// 定义二叉树节点结构体
// 二叉树是一种树形数据结构，每个节点最多有两个子节点（左子节点和右子节点）
struct TreeNode {
    int val;                // 节点存储的数据值
    TreeNode* left;         // 指向左子节点的指针
    TreeNode* right;        // 指向右子节点的指针
    // 节点构造函数：初始化一个新节点
    // 参数x为节点值，构造时将左右子节点指针都初始化为空（nullptr）
    TreeNode(int x): val(x), left(nullptr), right(nullptr) {}
};

// 中序遍历函数：按照左子树-根节点-右子树的顺序遍历二叉树
// 参数：root - 指向二叉树根节点的指针
// 返回值：包含中序遍历结果的整数vector
vector<int> inorderTraversal(TreeNode* root) {
    vector<int> result;  // 存储遍历结果的vector
    stack<TreeNode*> s;  // 辅助栈，用于模拟递归调用栈
    TreeNode* current = root;  // 当前访问的节点指针
    
    // 循环条件：当前节点不为空或栈不为空
    while (current || !s.empty()) {
        // 一直向左遍历，直到最左边的叶子节点
        while (current) {
            s.push(current);  // 将当前节点压入栈中
            current = current->left;  // 移动到左子节点
        }
        
        // 当到达最左边节点后，开始回溯
        current = s.top();  // 获取栈顶节点（当前子树的最左节点）
        s.pop();  // 弹出栈顶节点
        result.push_back(current->val);  // 访问当前节点的值
        
        // 处理右子树
        current = current->right;  // 移动到右子节点
    }
    return result;  // 返回遍历结果
}

// 根据层次遍历结果构造二叉树
// 根据层次遍历结果构造二叉树
// 参数：level_order - 包含层次遍历结果的字符串vector，"null"表示空节点
// 返回值：指向构建好的二叉树根节点的指针
TreeNode* buildTree(const vector<string>& level_order) {
    // 处理空输入或根节点为空的情况
    if (level_order.empty() || level_order[0] == "null")
        return nullptr;
    
    // 创建根节点
    TreeNode* root = new TreeNode(stoi(level_order[0]));
    queue<TreeNode*> q;  // 辅助队列，用于按层次构建树
    q.push(root);  // 根节点入队
    
    int i = 1;  // 从第二个元素开始处理
    while (i < level_order.size()) {
        TreeNode* current = q.front();  // 获取当前处理的节点
        q.pop();  // 当前节点出队
        
        // 构造左子节点
        if (i < level_order.size() && level_order[i] != "null") {
            current->left = new TreeNode(stoi(level_order[i]));  // 创建左子节点
            q.push(current->left);  // 左子节点入队
        }
        i++;  // 移动到下一个元素
        
        // 构造右子节点
        if (i < level_order.size() && level_order[i] != "null") {
            current->right = new TreeNode(stoi(level_order[i]));  // 创建右子节点
            q.push(current->right);  // 右子节点入队
        }
        i++;  // 移动到下一个元素
    }
    return root;  // 返回构建好的树根节点
}

// 主函数：程序入口
int main() {
    // 优化输入输出流性能
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    // 读取输入数据
    string input;
    getline(cin, input);  // 读取整行输入
    
    // 使用字符串流分割输入数据
    istringstream iss(input);
    vector<string> level_order;  // 存储层次遍历输入数据
    string token;
    while (iss >> token) {
        level_order.push_back(token);  // 逐个添加输入元素
    }
    
    // 构建二叉树
    TreeNode* root = buildTree(level_order);
    
    // 执行中序遍历并获取结果
    vector<int> result = inorderTraversal(root);
    
    // 输出遍历结果
    for (int i = 0; i < (int)result.size(); i++) {
        cout << result[i] << (i < (int)result.size() - 1 ? " " : "\n");
    }
    
    return 0;  // 程序正常结束
}

