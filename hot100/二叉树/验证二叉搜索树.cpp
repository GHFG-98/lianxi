#include <bits/stdc++.h>
// 引入标准库，包含常用的头文件
using namespace std;
// 使用标准命名空间，避免每次使用标准库函数或对象时都需要加 std:: 前缀

// 定义二叉树节点结构体
struct TreeNode {
    int val; // 节点存储的值
    TreeNode* left; // 指向左子节点的指针
    TreeNode* right; // 指向右子节点的指针
    // 构造函数，用于创建新节点，并初始化节点值和左右子节点指针
    // 例如: TreeNode* node = new TreeNode(5); 创建一个值为 5 的节点
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

// 根据层次遍历结果（字符串向量）构造二叉树的函数
// 例如: 输入 tokens = {"5", "1", "4", "null", "null", "3", "6"} 会构建如下结构的树：
//       5
//      / \
//     1   4
//        / \
//       3   6
TreeNode* buildTree(const vector<string>& tokens) {
    // 如果输入向量为空或者第一个元素是 "null"，表示空树，返回空指针
    // 例如: tokens = {} 或 tokens = {"null"} -> 返回 nullptr
    if (tokens.empty() || tokens[0] == "null")
        return nullptr;
    
    // 创建根节点，将第一个字符串转换为整数作为根节点的值
    // 例如: tokens = {"5", ...} -> root = new TreeNode(5);
    TreeNode* root = new TreeNode(stoi(tokens[0]));
    // 创建一个队列，用于辅助层次遍历构建过程
    queue<TreeNode*> q;
    // 将根节点入队
    q.push(root);
    // 初始化索引 i，指向 tokens 中下一个要处理的元素（根节点的左子节点）
    int i = 1;
    // 当队列不为空且索引 i 未超出 tokens 范围时，继续构建
    while (!q.empty() && i < tokens.size()) {
        // 取出队首节点作为当前处理的父节点
        TreeNode* current = q.front();
        // 将队首节点出队
        q.pop();
        // 构造左子节点
        // 如果索引 i 未越界且对应的字符串不是 "null"
        // 例如: current 指向 5, i=1, tokens[1] = "1" -> current->left = new TreeNode(1);
        if (i < tokens.size() && tokens[i] != "null") {
            // 创建新的左子节点，将字符串转换为整数
            current->left = new TreeNode(stoi(tokens[i]));
            // 将新创建的左子节点入队，以便后续处理其子节点
            q.push(current->left);
        }
        // 索引 i 指向下一个元素（右子节点）
        i++;
        // 构造右子节点
        // 如果索引 i 未越界且对应的字符串不是 "null"
        // 例如: current 指向 5, i=2, tokens[2] = "4" -> current->right = new TreeNode(4);
        if (i < tokens.size() && tokens[i] != "null") {
            // 创建新的右子节点，将字符串转换为整数
            current->right = new TreeNode(stoi(tokens[i]));
            // 将新创建的右子节点入队，以便后续处理其子节点
            q.push(current->right);
        }
        // 索引 i 指向下一个元素（下一层级的左子节点）
        i++;
    }
    // 返回构建好的二叉树的根节点
    return root;
}

// 递归判断是否为有效的二叉搜索树（BST）
// BST 定义：
// 1. 节点的左子树只包含小于当前节点的数。
// 2. 节点的右子树只包含大于当前节点的数。
// 3. 所有左子树和右子树自身必须也是二叉搜索树。
// root: 当前检查的节点
// min_val: 当前节点值必须大于的下界（开区间）
// max_val: 当前节点值必须小于的上界（开区间）
// 使用 long 类型避免整数溢出问题，特别是当节点值等于 INT_MIN 或 INT_MAX 时
// 例如: 对于节点 5，其左子树所有节点必须 < 5，右子树所有节点必须 > 5
//       初始调用 isValidBST(root) 时，范围是 (LONG_MIN, LONG_MAX)
//       检查左子节点 1 时，范围是 (LONG_MIN, 5)
//       检查右子节点 4 时，范围是 (5, LONG_MAX)
//       检查节点 3 时 (4 的左子节点)，范围是 (5, 4) -> 不满足条件，返回 false (如果这是 BST 的话)
//       正确的 BST 例子：
//           2
//          / \
//         1   3   -> isValidBST(root) 返回 true
//       错误的 BST 例子：
//           5
//          / \
//         1   4 
//            / \
//           3   6 -> isValidBST(root) 返回 false (因为 4 的左子节点 3 不大于 4)
bool isValidBST(TreeNode* root, long min_val = numeric_limits<long>::min(), long max_val = numeric_limits<long>::max()) {
    // 如果当前节点为空，说明到达叶子节点的子节点，是有效 BST 的一部分，返回 true
    if (!root) return true;
    // 检查当前节点的值是否在有效范围内 (min_val, max_val)
    // 例如: 节点值为 3, 范围是 (5, 4) -> !(5 < 3 && 3 < 4) 为 true -> 返回 false
    // 例如: 节点值为 6, 范围是 (5, LONG_MAX) -> (5 < 6 && 6 < LONG_MAX) 为 true -> 继续检查
    if (!(min_val < root->val && root->val < max_val)) return false;
    // 递归检查左子树：左子节点的值必须在 (min_val, root->val) 范围内
    // 递归检查右子树：右子节点的值必须在 (root->val, max_val) 范围内
    // 只有当左右子树都满足 BST 条件时，整个子树才是有效的 BST
    // 例如: 检查节点 5, 需同时满足 isValidBST(1, LONG_MIN, 5) 和 isValidBST(4, 5, LONG_MAX)
    return isValidBST(root->left, min_val, root->val) && isValidBST(root->right, root->val, max_val);
}

// 递归释放二叉树内存的函数
// 采用后序遍历的方式释放，确保子节点先被删除，父节点后被删除
void freeTree(TreeNode* root) {
    // 如果当前节点为空，直接返回
    if (!root) return;
    // 递归释放左子树内存
    freeTree(root->left);
    // 递归释放右子树内存
    freeTree(root->right);
    // 删除当前节点 (在左右子节点都已被删除后)
    delete root;
}

// 主函数，程序的入口点
int main() {
    // 定义一个字符串变量，用于存储用户输入的一行文本
    // 例如: 用户输入 "5 1 4 null null 3 6"
    string input;
    // 从标准输入读取一整行到 input 字符串中
    getline(cin, input);
    // 创建一个输入字符串流，用于方便地从 input 字符串中提取单词
    // 例如: iss 现在包含 "5 1 4 null null 3 6
    istringstream iss(input);
    // 定义一个字符串向量，用于存储从输入行中提取出的各个部分（节点值或 "null"）
    vector<string> tokens;
    // 定义一个临时字符串变量，用于存储每次提取出的单词
    string token;
    // 使用字符串流逐个提取以空格分隔的单词，并存入 tokens 向量
    while (iss >> token) {
        tokens.push_back(token);
    }
    
    // 调用 buildTree 函数，根据提取出的 tokens 构建二叉树
    TreeNode* root = buildTree(tokens);
    // 调用 isValidBST 函数判断构建的树是否为有效的二叉搜索树
    // 根据返回值输出 "true" 或 "false"
    cout << (isValidBST(root) ? "true" : "false") << endl;
    // 调用 freeTree 函数释放构建的二叉树所占用的内存，防止内存泄漏
    freeTree(root);
    // 程序正常结束，返回 0
    return 0;
}
