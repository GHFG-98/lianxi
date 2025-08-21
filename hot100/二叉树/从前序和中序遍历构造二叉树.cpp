// 引入 C++ 输入输出流库
#include <iostream>
// 引入 C++ 向量（动态数组）库
#include <vector>
// 引入 C++ 队列库，用于层序遍历
#include <queue>
// 引入 C++ 字符串库，用于 to_string
#include <string>
// 引入 C++ 算法库，虽然此代码没直接用，但 bits/stdc++.h 常包含它
#include <algorithm>

// 使用 std 命名空间，避免重复写 std::
using namespace std;

// 定义二叉树节点的类
class TreeNode {
public:
    int val; // 节点存储的整数值
    TreeNode *left; // 指向左子节点的指针
    TreeNode *right; // 指向右子节点的指针
    // 构造函数，用于创建 TreeNode 对象
    // 参数 val: 节点的值
    // 初始化列表: 将传入的 val 赋值给成员变量 val, 并将左右子指针初始化为空指针
    // 示例: TreeNode* node = new TreeNode(10); 创建一个值为 10 的新节点
    TreeNode(int val) : val(val), left(nullptr), right(nullptr) {}
};

// 递归辅助函数，用于根据前序遍历和中序遍历结果构造二叉树
// 参数 preorder: 前序遍历序列的引用
// 参数 inorder: 中序遍历序列的引用
// 参数 preStart: 当前子树在前序遍历序列中的起始索引
// 参数 inStart: 当前子树在中序遍历序列中的起始索引
// 参数 inEnd: 当前子树在中序遍历序列中的结束索引
// 返回值: 指向构建好的当前子树根节点的指针
//
// 核心思想:
// 1. 前序遍历的第一个元素一定是当前子树的根节点。
// 2. 在中序遍历中找到这个根节点的值，其左边的所有元素构成左子树的中序遍历，右边的所有元素构成右子树的中序遍历。
// 3. 根据中序遍历中左子树的元素数量，可以确定前序遍历中左子树和右子树的范围。
// 4. 递归地构建左子树和右子树。
//
// 逐步执行示例:
// preorder = {3, 9, 20, 15, 7}
// inorder = {9, 3, 15, 20, 7}
//
// 1. buildTreeHelper(preorder, inorder, preStart=0, inStart=0, inEnd=4)
//    - preStart (0) < preorder.size() (5) and inStart (0) <= inEnd (4). 条件满足。
//    - rootVal = preorder[preStart] = preorder[0] = 3.
//    - 创建根节点: root = new TreeNode(3).
//    - 在 inorder 中查找 rootVal (3): 找到索引 rootIndexInInorder = 1 (inorder[1] == 3).
//    - 递归构建左子树:
//      - root->left = buildTreeHelper(preorder, inorder, preStart + 1 (1), inStart (0), rootIndexInInorder - 1 (0))
//      - 进入 buildTreeHelper(preorder, inorder, preStart=1, inStart=0, inEnd=0)
//        - preStart (1) < 5 and inStart (0) <= inEnd (0). 条件满足。
//        - rootVal = preorder[preStart] = preorder[1] = 9.
//        - 创建节点: node9 = new TreeNode(9).
//        - 在 inorder[0...0] 中查找 rootVal (9): 找到索引 rootIndexInInorder = 0.
//        - 递归构建左子树:
//          - node9->left = buildTreeHelper(preorder, inorder, preStart + 1 (2), inStart (0), rootIndexInInorder - 1 (-1))
//          - 进入 buildTreeHelper(..., preStart=2, inStart=0, inEnd=-1)
//            - inStart (0) > inEnd (-1). 条件不满足，返回 nullptr。
//          - node9->left = nullptr.
//        - 递归构建右子树:
//          - node9->right = buildTreeHelper(preorder, inorder, preStart + (rootIndexInInorder - inStart + 1) (1 + (0 - 0 + 1) = 2), rootIndexInInorder + 1 (1), inEnd (0))
//          - 进入 buildTreeHelper(..., preStart=2, inStart=1, inEnd=0)
//            - inStart (1) > inEnd (0). 条件不满足，返回 nullptr。
//          - node9->right = nullptr.
//        - 返回 node9.
//      - root->left = node9.
//    - 递归构建右子树:
//      - root->right = buildTreeHelper(preorder, inorder, preStart + (rootIndexInInorder - inStart + 1) (0 + (1 - 0 + 1) = 2), rootIndexInInorder + 1 (2), inEnd (4))
//      - 进入 buildTreeHelper(preorder, inorder, preStart=2, inStart=2, inEnd=4)
//        - preStart (2) < 5 and inStart (2) <= inEnd (4). 条件满足。
//        - rootVal = preorder[preStart] = preorder[2] = 20.
//        - 创建节点: node20 = new TreeNode(20).
//        - 在 inorder[2...4] 中查找 rootVal (20): 找到索引 rootIndexInInorder = 3 (inorder[3] == 20).
//        - 递归构建左子树:
//          - node20->left = buildTreeHelper(preorder, inorder, preStart + 1 (3), inStart (2), rootIndexInInorder - 1 (2))
//          - 进入 buildTreeHelper(..., preStart=3, inStart=2, inEnd=2)
//            - preStart (3) < 5 and inStart (2) <= inEnd (2). 条件满足。
//            - rootVal = preorder[3] = 15.
//            - 创建节点: node15 = new TreeNode(15).
//            - 在 inorder[2...2] 中查找 15: 找到索引 rootIndexInInorder = 2.
//            - node15->left = buildTreeHelper(..., preStart=4, inStart=2, inEnd=1) -> 返回 nullptr.
//            - node15->right = buildTreeHelper(..., preStart=4, inStart=3, inEnd=2) -> 返回 nullptr.
//            - 返回 node15.
//          - node20->left = node15.
//        - 递归构建右子树:
//          - node20->right = buildTreeHelper(preorder, inorder, preStart + (rootIndexInInorder - inStart + 1) (2 + (3 - 2 + 1) = 4), rootIndexInInorder + 1 (4), inEnd (4))
//          - 进入 buildTreeHelper(..., preStart=4, inStart=4, inEnd=4)
//            - preStart (4) < 5 and inStart (4) <= inEnd (4). 条件满足。
//            - rootVal = preorder[4] = 7.
//            - 创建节点: node7 = new TreeNode(7).
//            - 在 inorder[4...4] 中查找 7: 找到索引 rootIndexInInorder = 4.
//            - node7->left = buildTreeHelper(..., preStart=5, inStart=4, inEnd=3) -> 返回 nullptr.
//            - node7->right = buildTreeHelper(..., preStart=5, inStart=5, inEnd=4) -> 返回 nullptr.
//            - 返回 node7.
//          - node20->right = node7.
//        - 返回 node20.
//      - root->right = node20.
//    - 返回根节点 root (值为 3)。
//
// 最终构建的树:
//      3
//     /
//    9  20
//      /  \
//     15   7
TreeNode* buildTreeHelper(vector<int>& preorder, vector<int>& inorder, int preStart, int inStart, int inEnd) {
    // 基本情况：如果前序遍历索引越界，或者中序遍历的起始索引大于结束索引，说明当前子树为空
    if (preStart >= preorder.size() || inStart > inEnd) return nullptr;
    // 前序遍历的第一个元素 preorder[preStart] 是当前子树的根节点的值
    int rootVal = preorder[preStart];
    // 创建当前子树的根节点
    TreeNode* root = new TreeNode(rootVal);

    // 在中序遍历序列的 [inStart, inEnd] 范围内查找根节点值 rootVal 的位置
    int rootIndexInInorder = inStart;
    // 循环直到找到根节点值或超出范围（理论上总能找到，因为输入是合法的）
    while (inorder[rootIndexInInorder] != rootVal) {
        // 索引向后移动
        rootIndexInInorder++;
    }

    // 递归构造左子树
    // 左子树的前序遍历范围是 [preStart + 1, preStart + (rootIndexInInorder - inStart)]
    // 左子树的中序遍历范围是 [inStart, rootIndexInInorder - 1]
    // preStart + 1: 前序遍历中根节点后面的第一个元素是左子树的根（如果存在）
    // inStart: 左子树在中序遍历中的起始索引
    // rootIndexInInorder - 1: 左子树在中序遍历中的结束索引
    root->left = buildTreeHelper(preorder, inorder, preStart + 1, inStart, rootIndexInInorder - 1);
    
    // 递归构造右子树
    // 右子树的前序遍历范围是 [preStart + (rootIndexInInorder - inStart) + 1, ...]
    // 右子树的中序遍历范围是 [rootIndexInInorder + 1, inEnd]
    // preStart + rootIndexInInorder - inStart + 1: 计算右子树在前序遍历中的起始索引
    //   - (rootIndexInInorder - inStart) 是左子树的节点数量
    //   - preStart + 1 是左子树前序遍历的起始索引
    //   - 所以 preStart + 1 + (左子树节点数) = 右子树前序遍历的起始索引
    // rootIndexInInorder + 1: 右子树在中序遍历中的起始索引
    // inEnd: 右子树在中序遍历中的结束索引
    root->right = buildTreeHelper(preorder, inorder, preStart + rootIndexInInorder - inStart + 1, rootIndexInInorder + 1, inEnd);

    // 返回当前构建好的子树的根节点
    return root;
}

// 主函数，用于启动二叉树的构建过程
// 参数 preorder: 完整的前序遍历序列
// 参数 inorder: 完整的中序遍历序列
// 返回值: 指向构建好的整个二叉树根节点的指针
TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
    // 调用辅助函数，传入完整的序列范围
    // preStart = 0: 前序遍历从索引 0 开始
    // inStart = 0: 中序遍历从索引 0 开始
    // inEnd = inorder.size() - 1: 中序遍历到最后一个元素结束
    return buildTreeHelper(preorder, inorder, 0, 0, inorder.size() - 1);
}

// 对二叉树进行层序遍历（BFS），并将结果序列化为字符串向量
// 参数 root: 指向要遍历的二叉树根节点的指针
// 返回值: 一个字符串向量，表示树的层序遍历结果，空节点用 "null" 表示
// 示例输入树:
//      3
//     /
//    9  20
//      /  \
//     15   7
// 示例输出: {"3", "9", "20", "null", "null", "15", "7"}
vector<string> levelOrder(TreeNode* root) {
    // 存储结果的字符串向量
    vector<string> result;
    // 如果根节点为空，直接返回空向量
    if (!root) return result;

    // 创建一个队列用于层序遍历
    queue<TreeNode*> q;
    // 将根节点入队
    q.push(root);

    // 当队列不为空时，继续遍历
    while (!q.empty()) {
        // 取出队首节点
        TreeNode* node = q.front();
        // 将队首节点出队
        q.pop();
        // 如果当前节点不为空
        if (node != nullptr) {
            // 将节点值转换为字符串并添加到结果向量中
            result.push_back(to_string(node->val));
            // 将左子节点入队（即使是 nullptr）
            q.push(node->left);
            // 将右子节点入队（即使是 nullptr）
            q.push(node->right);
        } else {
            // 如果当前节点为空，添加 "null" 字符串
            result.push_back("null");
        }
    }

    // 移除结果向量末尾可能存在的连续 "null"
    // 因为层序遍历会将最后一层叶子节点的所有 null 子节点也加入，这些通常不需要显示
    while (result.size() > 0 && result.back() == "null") {
        // 从向量末尾移除元素
        result.pop_back();
    }

    // 返回序列化后的结果向量
    return result;
}

// 主函数，程序入口
int main() {
    // 声明变量用于存储前序和中序遍历的长度
    int n, m;
    // 从标准输入读取两个整数 n 和 m
    // 示例输入第一行: 5 5
    cin >> n >> m;
    // 创建两个向量，大小分别为 n 和 m，用于存储前序和中序遍历序列
    vector<int> preorder(n), inorder(m);

    // 读取前序遍历序列
    // 示例输入第二行: 3 9 20 15 7
    for (int i = 0; i < n; i++) cin >> preorder[i];
    // 读取中序遍历序列
    // 示例输入第三行: 9 3 15 20 7
    for (int i = 0; i < m; i++) cin >> inorder[i];

    // 调用 buildTree 函数，根据读取的前序和中序遍历序列构造二叉树
    TreeNode* root = buildTree(preorder, inorder);

    // 调用 levelOrder 函数，获取构建好的树的层序遍历结果
    vector<string> result = levelOrder(root);

    // 输出层序遍历结果
    // 遍历结果向量
    for (int i = 0; i < result.size(); i++) {
        // 如果不是第一个元素，先输出一个空格作为分隔符
        if (i != 0) cout << " ";
        // 输出当前元素（节点值或 "null"）
        cout << result[i];
    }
    // 输出换行符
    // 示例输出: 3 9 20 null null 15 7
    cout << endl;

    // 程序正常结束，返回 0
    return 0;
}

