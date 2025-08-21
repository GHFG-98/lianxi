// 包含所需的C++标准库头文件
#include <iostream>   // 用于输入输出
#include <sstream>   // 用于字符串流处理
#include <queue>     // 用于实现层序遍历的队列
#include <vector>    // 用于存储数组
using namespace std;

// 定义二叉树节点结构体
// 二叉树的每个节点包含一个值和两个指向子节点的指针
struct TreeNode {
    int val;                // 存储节点的值
    TreeNode *left;         // 指向左子节点的指针
    TreeNode *right;        // 指向右子节点的指针
    // 构造函数：初始化节点
    // 参数x为节点值，构造时将左右子节点指针都初始化为空（nullptr）
    TreeNode(int x): val(x), left(nullptr), right(nullptr) {}
};

class Solution {
public:
    // 翻转二叉树的递归方法
    // 参数：root - 当前处理的节点指针
    // 返回值：翻转后的子树根节点指针
    //
    // 示例：对于以下二叉树：
    //       4
    //      / \
    //     2   7
    //    / \ / \
    //   1  3 6  9
    //
    // 翻转后变为：
    //       4
    //      / \
    //     7   2
    //    / \ / \
    //   9  6 3  1
    TreeNode* invertTree(TreeNode* root) {
        // 递归执行流程示例（以根节点4为例）：
        // invertTree(4) 
        //   | 
        //   +--> leftInverted = invertTree(2)     // 第一次递归调用 
        //   |     | 
        //   |     +--> leftInverted = invertTree(1)   // 第二次递归调用 
        //   |     |     | 
        //   |     |     +--> 返回nullptr（左子树） 
        //   |     |     +--> 返回nullptr（右子树） 
        //   |     |     +--> 返回节点1（未改变，因为没有子节点） 
        //   |     | 
        //   |     +--> rightInverted = invertTree(3)  // 继续处理2的右子树 
        //   |     |     | 
        //   |     |     +--> 返回nullptr（左子树） 
        //   |     |     +--> 返回nullptr（右子树） 
        //   |     |     +--> 返回节点3（未改变） 
        //   |     | 
        //   |     +--> 交换2的子节点（1和3互换） 
        //   |     +--> 返回节点2 
        //   | 
        //   +--> rightInverted = invertTree(7)    // 处理4的右子树 
        //         | 
        //         +--> leftInverted = invertTree(6)   // 处理7的左子树 
        //         |     | 
        //         |     +--> 返回nullptr（左右子树） 
        //         |     +--> 返回节点6（未改变） 
        //         | 
        //         +--> rightInverted = invertTree(9)  // 处理7的右子树 
        //         |     | 
        //         |     +--> 返回nullptr（左右子树） 
        //         |     +--> 返回节点9（未改变） 
        //         | 
        //         +--> 交换7的子节点（6和9互换） 
        //         +--> 返回节点7 
        //   
        //   +--> 最后交换4的子节点（2和7互换） 
        //   +--> 返回节点4（整棵树完成翻转）

        // 基准情况：如果当前节点为空，直接返回空指针
        if (root == nullptr) return nullptr;
        
        // 递归步骤1：递归翻转左子树
        TreeNode* leftInverted = invertTree(root->left);

        // 递归步骤2：递归翻转右子树
        TreeNode* rightInverted = invertTree(root->right);
        
        // 递归步骤3：交换当前节点的左右子树
        root->left = rightInverted;    // 将翻转后的右子树作为新的左子树
        root->right = leftInverted;    // 将翻转后的左子树作为新的右子树
        
        return root;  // 返回翻转后的当前子树根节点
    }
};

// 根据层次遍历结果构造二叉树
// 参数：tokens - 存储树节点值的字符串数组，"null"表示空节点
// 返回值：构造好的二叉树的根节点指针
TreeNode* buildTree(const vector<string>& tokens) {
    // 处理空树的情况：如果输入数组为空或第一个元素为"null"，返回空指针
    if (tokens.empty() || tokens[0] == "null")
        return nullptr;
    
    // 创建根节点：将第一个元素转换为整数作为根节点的值
    TreeNode* root = new TreeNode(stoi(tokens[0]));
    // 创建队列用于层序构建树
    queue<TreeNode*> q;
    q.push(root);  // 将根节点入队
    
    // 遍历剩余的节点值
    int i = 1;  // 从第二个元素开始
    while (i < tokens.size()) {
        // 获取当前要处理的父节点
        TreeNode* current = q.front();
        q.pop();  // 将父节点出队
        
        // 处理左子节点
        if (i < tokens.size() && tokens[i] != "null") {
            // 如果当前位置的值不是"null"，创建左子节点
            current->left = new TreeNode(stoi(tokens[i]));
            q.push(current->left);  // 将新创建的左子节点入队
        }
        i++;  // 移动到下一个位置
        
        // 处理右子节点
        if (i < tokens.size() && tokens[i] != "null") {
            // 如果当前位置的值不是"null"，创建右子节点
            current->right = new TreeNode(stoi(tokens[i]));
            q.push(current->right);  // 将新创建的右子节点入队
        }
        i++;  // 移动到下一个位置
    }
    return root;  // 返回构造好的树的根节点
}

// 层序遍历二叉树并输出结果
// 参数：root - 二叉树的根节点指针
// 功能：按层次顺序访问并打印树中的所有节点值
void levelOrder(TreeNode* root) {
    // 处理空树的情况
    if (root == nullptr) return;
    
    // 创建队列用于层序遍历
    queue<TreeNode*> q;
    q.push(root);  // 将根节点入队
    
    // 当队列不为空时，继续遍历
    while (!q.empty()) {
        // 获取并移除队首节点
        TreeNode* node = q.front();
        q.pop();
        
        // 打印当前节点的值
        cout << node->val << " ";
        
        // 如果左子节点存在，将其加入队列
        if (node->left) q.push(node->left);
        // 如果右子节点存在，将其加入队列
        if (node->right) q.push(node->right);
}

int main(){
    // 从标准输入读取一行数据
    string line;
    getline(cin, line);  // 读取包含空格的整行输入
    
    // 处理空输入的情况
    if(line.empty()) return 0;
    
    // 使用字符串流处理输入数据
    istringstream iss(line);
    vector<int> vals;  // 存储输入的数值
    int num;
    // 循环读取每个数值
    while(iss >> num) {
        vals.push_back(num);  // 将数值添加到vector中
    }
    
    // 构造二叉树
    TreeNode* root = buildTree(vals);  // 根据输入数据构建原始二叉树
    
    Solution solution;
    // 翻转二叉树
    TreeNode* invertedRoot = solution.invertTree(root);  // 获取翻转后的二叉树
    
    // 层序遍历输出结果
    levelOrder(invertedRoot);  // 按层次顺序打印翻转后的树
    
    return 0;  // 程序正常结束
}
