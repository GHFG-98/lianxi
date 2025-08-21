// 包含所需的C++标准库头文件
#include <iostream>   // 用于输入输出操作
#include <sstream>   // 用于字符串流处理
#include <queue>     // 用于实现层序遍历的队列
#include <vector>    // 用于存储节点数组
using namespace std;

// 定义二叉树节点结构体
// 示例：对于节点值为1，左子节点为2，右子节点为3的节点结构如下：
//      1
//     / \
//    2   3
struct TreeNode {
    int val;                // 存储节点的值（如上例中的1、2、3）
    TreeNode* left;         // 指向左子节点的指针（如上例中1指向2）
    TreeNode* right;        // 指向右子节点的指针（如上例中1指向3）
    // 构造函数：初始化节点
    // 参数x为节点值，构造时将左右子节点指针都初始化为空（nullptr）
    TreeNode(int x): val(x), left(nullptr), right(nullptr) {}
};

// 根据层次遍历结果构造二叉树
// 参数：level_order - 存储节点值的字符串数组，"null"表示空节点
// 返回值：构造好的二叉树的根节点指针
//
// 示例：输入数组 ["1","2","3","4","5","null","7"]
// 构造二叉树过程：
//       1            第1层：创建根节点1
//      / \           第2层：创建节点2、3
//     2   3          第3层：创建节点4、5、null、7
//    / \   \
//   4   5   7
//
// 构建过程说明：
// 1. 首先创建根节点1
// 2. 将1的左右子节点2、3依次创建并连接
// 3. 按从左到右顺序创建并连接剩余节点4、5、null、7
TreeNode* buildTree(const vector<string>& level_order) {
    // 处理空树的情况
    if (level_order.empty() || level_order[0] == "null")
        return nullptr;
    
    // 创建根节点
    TreeNode* root = new TreeNode(stoi(level_order[0]));
    queue<TreeNode*> q;  // 使用队列实现层序构建
    q.push(root);       // 将根节点入队
    int i = 1;          // 从第二个节点开始处理
    
    // 当队列不为空且还有节点需要处理时继续循环
    while (i < level_order.size()) {
        // 获取当前要处理的父节点
        TreeNode* current = q.front();
        q.pop();  // 父节点出队
        
        // 处理左子节点
        if (i < level_order.size() && level_order[i] != "null") {
            current->left = new TreeNode(stoi(level_order[i]));
            q.push(current->left);  // 新建的左子节点入队
        }
        i++;  // 移动到下一个节点
        
        // 处理右子节点
        if (i < level_order.size() && level_order[i] != "null") {
            current->right = new TreeNode(stoi(level_order[i]));
            q.push(current->right);  // 新建的右子节点入队
        }
        i++;  // 移动到下一个节点
    }
    
    return root;  // 返回构造好的树的根节点
}

// 层次遍历二叉树，并打印每层结果
// 参数：root - 二叉树的根节点指针
// 功能：按层次顺序访问并打印树中的所有节点值，每层节点值之间用空格分隔，每层结束后换行
//
// 示例：对于以下二叉树：
//       1
//      / \
//     2   3
//    / \   \
//   4   5   7
//
// 输出结果：
// 1
// 2 3
// 4 5 7
//
// 遍历过程说明：
// 1. 第一层：访问节点1
// 2. 第二层：依次访问节点2、3
// 3. 第三层：依次访问节点4、5、7
void levelOrderTraversal(TreeNode* root) {
    // 处理空树的情况
    if (root == nullptr)
        return;
    
    // 创建队列用于层序遍历
    queue<TreeNode*> q;
    q.push(root);  // 将根节点入队
    
    // 当队列不为空时，继续遍历
    while (!q.empty()) {
        int levelSize = q.size();  // 当前层的节点数
        
        // 处理当前层的所有节点
        for (int i = 0; i < levelSize; i++) {
            // 获取并移除队首节点
            TreeNode* node = q.front();
            q.pop();
            
            // 打印当前节点的值
            cout << node->val;
            // 如果不是当前层的最后一个节点，打印空格
            if (i < levelSize - 1) {
                cout << " ";
            }
            
            // 将当前节点的子节点加入队列（如果存在）
            if (node->left) {
                q.push(node->left);  // 左子节点入队
            }
            if (node->right) {
                q.push(node->right);  // 右子节点入队
            }
        }
        cout << endl;  // 当前层遍历完成，换行
    }
}

int main() {
    // 示例：输入格式为空格分隔的节点值，"null"表示空节点
    // 例如输入："1 2 3 4 5 null 7"
    // 将构造如下二叉树：
    //       1
    //      / \
    //     2   3
    //    / \   \
    //   4   5   7
    
    // 读取输入数据
    string input;
    getline(cin, input);  // 读取一行输入
    
    // 用字符串流处理输入，以空格分隔各个节点
    istringstream iss(input);
    vector<string> nodes;  // 存储节点值
    string val;
    while (iss >> val) {
        nodes.push_back(val);  // 将输入数据存入vector
    }
    
    // 构造二叉树
    TreeNode* root = buildTree(nodes);  // 根据输入构建二叉树
    
    // 层次遍历并输出结果
    // 输出格式：每层节点值用空格分隔，每层结束后换行
    levelOrderTraversal(root);
    
    return 0;  // 程序正常结束
}

