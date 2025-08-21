// 引入 C++ 标准库
#include <iostream> // 用于标准输入输出 (cin, cout)
#include <sstream>  // 用于字符串流处理 (istringstream)
#include <string>   // 用于字符串操作 (string)
#include <vector>   // 用于动态数组 (vector)
#include <queue>    // 用于队列 (queue)，在 buildTree 中进行层序遍历
#include <algorithm>// 用于算法函数，例如 max
#include <climits>  // 用于整数限制，例如 INT_MIN (整型的最小值)

// 使用标准命名空间，避免重复写 std::
using namespace std;

// 定义二叉树节点结构体
struct TreeNode {
    int val;        // 节点存储的值
    TreeNode* left; // 指向左子节点的指针
    TreeNode* right;// 指向右子节点的指针
    // 构造函数，初始化节点值，并将左右子节点指针设为 nullptr
    // 示例: TreeNode* node = new TreeNode(10); 创建一个值为 10 的节点
    TreeNode(int x): val(x), left(nullptr), right(nullptr) {}
};

// 根据层次遍历（BFS）的节点值列表（包含 "null"）构造二叉树
// 函数签名: TreeNode* buildTree(const vector<string>& tokens)
// 参数:
//   tokens: 包含节点值的字符串向量，"null" 表示空节点。顺序是标准的层序遍历顺序。
//           示例: {"1", "2", "3"} 表示根是 1, 左孩子是 2, 右孩子是 3
//           示例: {"-10", "9", "20", "null", "null", "15", "7"}
// 返回值:
//   构建好的二叉树的根节点指针。
// 示例:
// 输入 tokens = {"1", "2", "3", "null", "4"}
// 构建过程:
// 1. 创建根节点 1, queue = [node1], i = 1
// 2. 取出 node1, 处理左孩子: tokens[1] = "2", 创建 node2, node1->left = node2, queue = [node2], i = 2
// 3. 处理右孩子: tokens[2] = "3", 创建 node3, node1->right = node3, queue = [node2, node3], i = 3
// 4. 取出 node2, 处理左孩子: tokens[3] = "null", i = 4
// 5. 处理右孩子: tokens[4] = "4", 创建 node4, node2->right = node4, queue = [node3, node4], i = 5
// 6. 取出 node3, i = 5 >= tokens.size(), 结束
// 7. 取出 node4, i = 5 >= tokens.size(), 结束
// 返回 node1
TreeNode* buildTree(const vector<string>& tokens) {
    // 如果输入为空或第一个节点是 "null"，则树为空
    if (tokens.empty() || tokens[0] == "null")
        return nullptr;
    
    // 创建根节点
    TreeNode* root = new TreeNode(stoi(tokens[0]));
    // 使用队列进行层序遍历构建
    queue<TreeNode*> q;
    q.push(root); // 将根节点入队
    int i = 1; // 索引，指向 tokens 向量中下一个要处理的节点值
    
    // 当队列不为空且索引未越界时，继续构建
    while (i < tokens.size()) {
        // 取出队首节点作为当前父节点
        TreeNode* current = q.front();
        q.pop();
        
        // 尝试构建左子节点
        // 检查索引是否越界，以及当前位置的值是否为 "null"
        if (i < tokens.size() && tokens[i] != "null") {
            // 创建左子节点
            current->left = new TreeNode(stoi(tokens[i]));
            // 将新创建的左子节点入队，以便后续处理它的子节点
            q.push(current->left);
        }
        i++; // 索引向后移动一位，准备处理右子节点或下一个父节点的左子节点
        
        // 尝试构建右子节点 (逻辑同左子节点)
        if (i < tokens.size() && tokens[i] != "null") {
            // 创建右子节点
            current->right = new TreeNode(stoi(tokens[i]));
            // 将新创建的右子节点入队
            q.push(current->right);
        }
        i++; // 索引向后移动一位
    }
    // 返回构建好的树的根节点
    return root;
}

// 全局变量，用于记录遍历过程中遇到的最大路径和
// 初始化为整型的最小值，确保任何有效的路径和都能更新它
int maxSum = INT_MIN;

// 递归函数，计算以 `node` 为根的子树能为父节点提供的最大“单边”贡献值
// 同时，在这个过程中，更新全局的 `maxSum` (考虑以 `node` 为路径拐点的情况)
// 函数签名: int maxGain(TreeNode* node)
// 参数:
//   node: 当前正在处理的节点
// 返回值:
//   从 `node` 出发向下（只能走左或右其一，或不走）能获得的最大路径和（贡献值）。这个值会返回给调用它的父节点。
//   注意：这个返回值不一定是包含 `node` 的最大路径和，因为最大路径可能完全在 `node` 的某个子树内部。
// 核心思想 (后序遍历): 
// 1. 对于一个节点，它能给父节点贡献的最大值，是它自身的值，加上它左右子树中贡献值较大的那一个（如果子树贡献值为负，则不如不选，贡献值为 0）。
// 2. 在计算贡献值的同时，考虑以当前节点作为“拐点”（即路径的最高点）的情况，计算 `当前节点值 + 左子树最大贡献(>=0) + 右子树最大贡献(>=0)`，这个值是穿过当前节点的一条路径的最大和。用这个值去更新全局 `maxSum`。
//
// 逐步执行示例:
// 假设树结构:    -10
//              /   \
//             9     20
//                  /  \
//                 15   7
// 初始: maxSum = INT_MIN
// 调用: maxGain(-10)
// 1. leftGain = maxGain(9)
//    a. node = 9
//    b. leftGain = maxGain(nullptr) -> 返回 0
//    c. rightGain = maxGain(nullptr) -> 返回 0
//    d. priceNewPath = 9 + 0 + 0 = 9. 更新 maxSum = max(INT_MIN, 9) = 9.
//    e. 返回 9 + max(0, 0) = 9.
// 2. rightGain = maxGain(20)
//    a. node = 20
//    b. leftGain = maxGain(15)
//       i. node = 15
//       ii. leftGain = maxGain(nullptr) -> 0
//       iii. rightGain = maxGain(nullptr) -> 0
//       iv. priceNewPath = 15 + 0 + 0 = 15. 更新 maxSum = max(9, 15) = 15.
//       v. 返回 15 + max(0, 0) = 15.
//    c. rightGain = maxGain(7)
//       i. node = 7
//       ii. leftGain = maxGain(nullptr) -> 0
//       iii. rightGain = maxGain(nullptr) -> 0
//       iv. priceNewPath = 7 + 0 + 0 = 7. 更新 maxSum = max(15, 7) = 15.
//       v. 返回 7 + max(0, 0) = 7.
//    d. node = 20, leftGain (来自 15) = 15, rightGain (来自 7) = 7.
//    e. priceNewPath = 20 + 15 + 7 = 42. 更新 maxSum = max(15, 42) = 42.
//    f. 返回 20 + max(15, 7) = 20 + 15 = 35.
// 3. node = -10, leftGain (来自 9) = 9, rightGain (来自 20) = 35.
// 4. priceNewPath = -10 + 9 + 35 = 34. 更新 maxSum = max(42, 34) = 42.
// 5. 返回 -10 + max(9, 35) = -10 + 35 = 25. (这个返回值在顶层调用中未使用)
// 最终 maxSum = 42
int maxGain(TreeNode* node) {
    // 基准情况：如果节点为空，它不能提供任何贡献值，返回 0
    if (node == nullptr)
        return 0;
    
    // 递归计算左子树能提供的最大贡献值
    // 如果左子树的贡献值为负数，那么包含左子树的路径还不如不包含，所以取 max(..., 0)
    int leftGain = max(maxGain(node->left), 0);
    
    // 递归计算右子树能提供的最大贡献值，逻辑同上
    int rightGain = max(maxGain(node->right), 0);
    
    // 计算以当前节点 `node` 作为路径“拐点”（最高点）时的路径和
    // 这条路径包含了当前节点值、左子树提供的最大正贡献、右子树提供的最大正贡献
    int priceNewPath = node->val + leftGain + rightGain;
    
    // 使用这条以当前节点为拐点的路径和，尝试更新全局的最大路径和 `maxSum`
    maxSum = max(maxSum, priceNewPath);
    
    // 计算并返回当前节点能为 *父节点* 提供的最大贡献值
    // 这个贡献值只能是 “当前节点值 + 左右子树中较大的那一个贡献值”
    // 因为路径向上延伸时，不能同时走左右两边
    return node->val + max(leftGain, rightGain);
}

// 主函数
int main() {
    // 优化 C++ 输入输出流性能
    ios::sync_with_stdio(false); // 关闭 C++ 标准流与 C 标准流的同步
    cin.tie(nullptr); // 解除 cin 与 cout 的绑定
    
    string input; // 用于存储读取的整行输入
    // 从标准输入读取一行字符串，代表树的层序遍历结果
    // 示例输入: -10 9 20 null null 15 7
    getline(cin, input);
    
    // 使用字符串流解析输入行
    istringstream iss(input);
    vector<string> tokens; // 用于存储解析出的节点值字符串
    string token; // 临时存储每个解析出的值
    // 循环读取字符串流中的每个单词（以空格分隔）
    while (iss >> token) {
        tokens.push_back(token); // 将读取到的字符串添加到 tokens 向量中
    }
    
    // 调用 buildTree 函数，根据解析出的 tokens 构建二叉树
    TreeNode* root = buildTree(tokens);
    
    // 调用 maxGain 函数，从根节点开始递归计算
    // 这个函数会递归遍历整个树，并在过程中更新全局变量 maxSum
    // 函数本身的返回值（根节点的单边贡献）在这里不重要
    maxGain(root);
    
    // 输出最终计算得到的全局最大路径和
    cout << maxSum;
    
    // 程序正常结束
    return 0;
}


