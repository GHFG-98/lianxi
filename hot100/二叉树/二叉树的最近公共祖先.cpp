// 引入 C++ 标准库，用于输入输出、字符串流、队列、字符串处理、哈希表和向量
#include <iostream>
#include <sstream> // 用于字符串流处理
#include <queue>   // 用于层序遍历构建树
#include <string>  // 用于字符串操作
#include <unordered_map> // 用于存储节点值到节点指针的映射
#include <vector>  // 用于存储节点值列表

// 使用标准命名空间，避免重复写 std::
using namespace std;

// 定义二叉树节点结构体
struct TreeNode {
    int val;                // 节点存储的值
    TreeNode *left;         // 指向左子节点的指针
    TreeNode *right;        // 指向右子节点的指针
    // 构造函数，初始化节点值，并将左右子节点指针设为 nullptr
    // 示例: TreeNode* node = new TreeNode(5); 创建一个值为 5 的节点
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

// 递归方法寻找两个指定节点 p 和 q 的最近公共祖先 (Lowest Common Ancestor, LCA)
// 函数签名: TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q)
// 参数:
//   root: 当前子树的根节点
//   p: 第一个目标节点
//   q: 第二个目标节点
// 返回值:
//   p 和 q 的最近公共祖先节点指针；如果 p 或 q 不在以 root 为根的树中，行为未定义（但根据 LeetCode 题目假设总存在）
// 核心思想: 从根节点开始递归遍历
// 1. 如果当前节点是 null，或者等于 p 或 q，那么它本身就是 LCA（或者是 LCA 的候选者，需要上一层判断）
// 2. 递归地在左子树和右子树中查找 LCA
// 3. 分析左右子树的查找结果:
//    a. 如果左子树找到了 LCA (left != nullptr)，右子树也找到了 LCA (right != nullptr)，说明 p 和 q 分别位于当前节点的左右子树中，那么当前节点就是它们的 LCA。
//    b. 如果只有左子树找到了 LCA (left != nullptr)，说明 p 和 q 都在左子树中，LCA 就是左子树返回的结果。
//    c. 如果只有右子树找到了 LCA (right != nullptr)，说明 p 和 q 都在右子树中，LCA 就是右子树返回的结果。
//    d. 如果左右子树都没找到 (left == nullptr && right == nullptr)，说明 p 和 q 都不在当前子树中。
//
// 逐步执行示例:
// 假设树结构:     3
//              /   \
//             5     1
//            / \   / \
//           6   2 0   8
//              / \
//             7   4
// 目标节点: p = 节点 5, q = 节点 1
// 调用: lowestCommonAncestor(3, 5, 1)
// 1. root = 3 (非空, 非 p, 非 q)
// 2. left = lowestCommonAncestor(5, 5, 1)
//    a. root = 5 (等于 p), 返回节点 5
// 3. right = lowestCommonAncestor(1, 5, 1)
//    a. root = 1 (等于 q), 返回节点 1
// 4. left (节点 5) != nullptr && right (节点 1) != nullptr
// 5. 返回 root (节点 3) -> 节点 3 是 5 和 1 的 LCA
//
// 目标节点: p = 节点 5, q = 节点 4
// 调用: lowestCommonAncestor(3, 5, 4)
// 1. root = 3 (非空, 非 p, 非 q)
// 2. left = lowestCommonAncestor(5, 5, 4)
//    a. root = 5 (等于 p), 返回节点 5
// 3. right = lowestCommonAncestor(1, 5, 4)
//    a. root = 1 (非空, 非 p, 非 q)
//    b. left = lowestCommonAncestor(0, 5, 4)
//       i. root = 0 (非空, 非 p, 非 q)
//       ii. left = lowestCommonAncestor(nullptr, 5, 4) -> 返回 nullptr
//       iii. right = lowestCommonAncestor(nullptr, 5, 4) -> 返回 nullptr
//       iv. left == nullptr && right == nullptr, 返回 nullptr
//    c. right = lowestCommonAncestor(8, 5, 4)
//       i. root = 8 (非空, 非 p, 非 q)
//       ii. left = lowestCommonAncestor(nullptr, 5, 4) -> 返回 nullptr
//       iii. right = lowestCommonAncestor(nullptr, 5, 4) -> 返回 nullptr
//       iv. left == nullptr && right == nullptr, 返回 nullptr
//    d. left == nullptr && right == nullptr, 返回 nullptr (节点 1 的递归调用结果)
// 4. left (节点 5) != nullptr && right (nullptr) == nullptr
// 5. 返回 left (节点 5) -> 节点 5 是 5 和 4 的 LCA (因为 4 在 5 的子树中)
TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
    // 基准情况 1: 如果当前节点为空，说明在这条路径上没找到 p 或 q，返回空指针
    // 基准情况 2: 如果当前节点就是 p 或 q，那么它本身就是 LCA（或者至少是 LCA 的候选者），返回当前节点
    if (root == nullptr || root == p || root == q)
        return root;
    
    // 递归在左子树中查找 p 和 q 的 LCA
    // 如果 p 和 q 都在左子树，left 将会是它们的 LCA
    // 如果只有 p 或 q 在左子树，left 将会是 p 或 q
    // 如果 p 和 q 都不在左子树，left 将会是 nullptr
    TreeNode* left = lowestCommonAncestor(root->left, p, q);
    
    // 递归在右子树中查找 p 和 q 的 LCA
    // 逻辑同上
    TreeNode* right = lowestCommonAncestor(root->right, p, q);
    
    // 分析左右子树的查找结果
    // 情况 1: 左子树找到了一个目标节点（或 LCA），右子树也找到了一个目标节点（或 LCA）
    // 这意味着 p 和 q 分别位于当前节点的左右两侧，因此当前节点 root 就是它们的最近公共祖先
    if (left != nullptr && right != nullptr)
        return root;
    
    // 情况 2: 如果左子树找到了目标节点（或 LCA），而右子树没有找到 (right is nullptr)
    // 这意味着 p 和 q 都在左子树中，LCA 必然也在左子树中，所以返回左子树的查找结果 left
    // 情况 3: 如果右子树找到了目标节点（或 LCA），而左子树没有找到 (left is nullptr)
    // 这意味着 p 和 q 都在右子树中，LCA 必然也在右子树中，所以返回右子树的查找结果 right
    // 情况 4: 如果左右子树都没有找到 (left is nullptr and right is nullptr)
    // 这意味着 p 和 q 都不在以 root 为根的子树中，返回 nullptr
    // 这两种情况 (情况 2 和 3) 以及情况 4 可以合并为一个返回语句：
    // 如果 left 非空，返回 left；否则返回 right (无论 right 是非空还是空)
    return left != nullptr ? left : right;
}

// 根据层次遍历（BFS）的节点值列表（包含 "null"）构造二叉树
// 同时，建立一个哈希表 `mapping`，用于存储节点值到对应 TreeNode 指针的映射，方便后续查找 p 和 q
// 函数签名: TreeNode* buildTree(const vector<string>& nodes, unordered_map<int, TreeNode*>& mapping)
// 参数:
//   nodes: 包含节点值的字符串向量，"null" 表示空节点。顺序是标准的层序遍历顺序。
//          示例: {"3", "5", "1", "6", "2", "0", "8", "null", "null", "7", "4"}
//   mapping: 一个引用传递的哈希表，用于存储构建过程中节点值到节点指针的映射。
// 返回值:
//   构建好的二叉树的根节点指针。
// 示例:
// 输入 nodes = {"3", "5", "1", "null", "2", "0"}
// 构建过程:
// 1. 创建根节点 3, mapping[3] = node3, queue = [node3], i = 1
// 2. 取出 node3, 处理左孩子: nodes[1] = "5", 创建 node5, node3->left = node5, mapping[5] = node5, queue = [node5], i = 2
// 3. 处理右孩子: nodes[2] = "1", 创建 node1, node3->right = node1, mapping[1] = node1, queue = [node5, node1], i = 3
// 4. 取出 node5, 处理左孩子: nodes[3] = "null", i = 4
// 5. 处理右孩子: nodes[4] = "2", 创建 node2, node5->right = node2, mapping[2] = node2, queue = [node1, node2], i = 5
// 6. 取出 node1, 处理左孩子: nodes[5] = "0", 创建 node0, node1->left = node0, mapping[0] = node0, queue = [node2, node0], i = 6
// 7. 处理右孩子: i = 6 >= nodes.size(), 结束
// 8. 取出 node2, i = 6 >= nodes.size(), 结束
// 9. 取出 node0, i = 6 >= nodes.size(), 结束
// 返回 node3
// 最终 mapping = {3: node3, 5: node5, 1: node1, 2: node2, 0: node0}
TreeNode* buildTree(const vector<string>& nodes, unordered_map<int, TreeNode*>& mapping) {
    // 如果输入为空或第一个节点是 "null"，则树为空
    if (nodes.empty() || nodes[0] == "null")
        return nullptr;
    
    // 创建根节点，并将根节点值和指针存入 mapping
    TreeNode* root = new TreeNode(stoi(nodes[0]));
    mapping[root->val] = root;
    
    // 使用队列进行层序遍历构建
    queue<TreeNode*> q;
    q.push(root); // 将根节点入队
    
    int i = 1; // 索引，指向 nodes 向量中下一个要处理的节点值
    
    // 当队列不为空且索引未越界时，继续构建
    while (!q.empty() && i < nodes.size()) {
        // 取出队首节点作为当前父节点
        TreeNode* curr = q.front();
        q.pop();
        
        // 尝试构建左子节点
        // 检查索引是否越界，以及当前位置的值是否为 "null"
        if (i < nodes.size() && nodes[i] != "null") {
            // 创建左子节点
            TreeNode* leftNode = new TreeNode(stoi(nodes[i]));
            // 将新节点连接到父节点的左侧
            curr->left = leftNode;
            // 将新节点信息存入 mapping
            mapping[leftNode->val] = leftNode;
            // 将新节点入队，以便后续处理它的子节点
            q.push(leftNode);
        }
        i++; // 索引向后移动一位，准备处理右子节点或下一个父节点的左子节点
        
        // 尝试构建右子节点 (逻辑同左子节点)
        if (i < nodes.size() && nodes[i] != "null") {
            TreeNode* rightNode = new TreeNode(stoi(nodes[i]));
            curr->right = rightNode;
            mapping[rightNode->val] = rightNode;
            q.push(rightNode);
        }
        i++; // 索引向后移动一位
    }
    // 返回构建好的树的根节点
    return root;
}

// 主函数
int main() {
    // 优化 C++ 输入输出流性能，对于大量输入输出时效果显著
    ios::sync_with_stdio(false); // 关闭 C++ 标准流与 C 标准流的同步
    cin.tie(nullptr); // 解除 cin 与 cout 的绑定
    
    string line; // 用于存储读取的整行输入
    
    // --- 读取输入 --- 
    // 读取第一行：包含树的层序遍历节点值的字符串，以空格分隔
    // 示例输入: 3 5 1 6 2 0 8 null null 7 4
    getline(cin, line);
    istringstream iss(line); // 使用字符串流解析该行
    vector<string> nodes; // 用于存储解析出的节点值字符串
    string token; // 临时存储每个解析出的值
    // 循环读取字符串流中的每个单词（以空格分隔）
    while (iss >> token) {
        nodes.push_back(token); // 将读取到的字符串添加到 nodes 向量中
    }
    
    // 读取第二行：包含两个目标节点的值 pVal 和 qVal，以空格分隔
    // 示例输入: 5 1
    getline(cin, line);
    istringstream iss2(line); // 使用新的字符串流解析第二行
    int pVal, qVal; // 存储两个目标节点的值
    iss2 >> pVal >> qVal; // 从字符串流中读取两个整数
    
    // --- 构建树和查找节点 --- 
    // 创建一个哈希表，用于存储节点值到 TreeNode 指针的映射
    unordered_map<int, TreeNode*> mapping;
    // 调用 buildTree 函数，根据输入的 nodes 向量构建二叉树，并填充 mapping
    TreeNode* root = buildTree(nodes, mapping);
    
    // 使用 mapping 查找输入值 pVal 和 qVal 对应的 TreeNode 指针
    // 假设输入的 pVal 和 qVal 一定存在于树中
    TreeNode* p = mapping[pVal];
    TreeNode* q = mapping[qVal];
    
    // --- 求解并输出结果 --- 
    // 调用 lowestCommonAncestor 函数，传入树的根节点 root 以及目标节点 p 和 q 的指针
    TreeNode* ancestor = lowestCommonAncestor(root, p, q);
    
    // 输出结果
    // 如果找到了最近公共祖先 (ancestor 不为 nullptr)
    if (ancestor)
        cout << ancestor->val << "\n"; // 输出祖先节点的值
    else
        // 理论上根据题目假设，总能找到，但可以加上错误处理
        cout << "未找到公共祖先" << "\n";
    
    // 程序正常结束
    return 0;
}
