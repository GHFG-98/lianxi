#include <bits/stdc++.h>
// 引入标准库，包含常用的头文件 (iostream, vector, string, queue, etc.)
using namespace std;
// 使用标准命名空间，避免写 std::cout, std::vector 等

// 定义二叉树节点结构体
struct TreeNode {
    int val; // 节点存储的值
    TreeNode *left, *right; // 指向左、右子节点的指针
    // 构造函数：创建一个新节点，初始化节点值，并将左右子节点设为 nullptr
    // 例如: TreeNode* node = new TreeNode(1); 创建一个值为 1 的节点
    TreeNode(int x): val(x), left(nullptr), right(nullptr) {}
};

// 根据层次遍历结果（字符串向量）构造二叉树的函数
// 与之前的 buildTree 函数逻辑相同
// 例如: 输入 tokens = {"1", "2", "3", "null", "5", "null", "4"} 会构建如下结构的树：
//       1
//      / \
//     2   3
//      \   \
//       5   4
TreeNode* buildTree(const vector<string>& tokens) {
    // 如果输入向量为空或第一个元素是 "null"，表示空树，返回空指针
    if (tokens.empty() || tokens[0] == "null")
        return nullptr;
    
    // 创建根节点，将第一个字符串转换为整数
    TreeNode* root = new TreeNode(stoi(tokens[0]));
    // 创建队列，用于辅助层次遍历构建
    queue<TreeNode*> q;
    // 根节点入队
    q.push(root);
    // 索引 i 指向 tokens 中下一个要处理的元素（根节点的左子节点）
    int i = 1;
    // 当队列不为空且索引 i 未超出 tokens 范围时，继续构建
    while (!q.empty() && i < tokens.size()) {
        // 取出队首节点作为当前处理的父节点
        TreeNode* current = q.front();
        // 将队首节点出队
        q.pop();
        // 构造左子节点
        // 如果索引 i 未越界且对应的字符串不是 "null"
        if (i < tokens.size() && tokens[i] != "null") {
            // 创建新的左子节点
            current->left = new TreeNode(stoi(tokens[i]));
            // 将新创建的左子节点入队
            q.push(current->left);
        }
        // 索引 i 指向下一个元素（右子节点）
        i++;
        // 构造右子节点
        // 如果索引 i 未越界且对应的字符串不是 "null"
        if (i < tokens.size() && tokens[i] != "null") {
            // 创建新的右子节点
            current->right = new TreeNode(stoi(tokens[i]));
            // 将新创建的右子节点入队
            q.push(current->right);
        }
        // 索引 i 指向下一个元素（下一层级的左子节点）
        i++;
    }
    // 返回构建好的二叉树的根节点
    return root;
}

// 获取二叉树的右视图
// 右视图是指：站在树的右侧，从上到下看到的节点
// 实现思路：使用层序遍历（BFS），在每一层遍历时，将该层的最后一个节点的值加入结果列表
// root: 树的根节点
// 返回值: 一个包含右视图节点值的向量
//
// 例如: 对于树
//       1 <---
//      / \
//     2   3 <---
//      \   \
//       5   4 <---
// 右视图为: [1, 3, 4]
//
// 详细执行步骤 (以上述树为例):
// 1. 初始化: ans = [], q = [], root = 1
// 2. root (1) 不为空，将 1 入队: q = [1]
// 3. 进入 while 循环 (q 不为空)
// 4.   第一层:
// 5.     sz = q.size() = 1
// 6.     进入 for 循环 (i 从 0 到 0)
// 7.       i = 0:
// 8.         node = q.front() (1), q.pop(). q = []
// 9.         node->left (2) 不为空, 将 2 入队. q = [2]
// 10.        node->right (3) 不为空, 将 3 入队. q = [2, 3]
// 11.        检查 i == sz - 1 (0 == 1 - 1). 条件为 true.
// 12.        将 node->val (1) 加入 ans. ans = [1]
// 13.    for 循环结束
// 14.  回到 while 循环 (q 不为空)
// 15.  第二层:
// 16.    sz = q.size() = 2
// 17.    进入 for 循环 (i 从 0 到 1)
// 18.      i = 0:
// 19.        node = q.front() (2), q.pop(). q = [3]
// 20.        node->left (null) 为空.
// 21.        node->right (5) 不为空, 将 5 入队. q = [3, 5]
// 22.        检查 i == sz - 1 (0 == 2 - 1). 条件为 false.
// 23.      i = 1:
// 24.        node = q.front() (3), q.pop(). q = [5]
// 25.        node->left (null) 为空.
// 26.        node->right (4) 不为空, 将 4 入队. q = [5, 4]
// 27.        检查 i == sz - 1 (1 == 2 - 1). 条件为 true.
// 28.        将 node->val (3) 加入 ans. ans = [1, 3]
// 29.    for 循环结束
// 30.  回到 while 循环 (q 不为空)
// 31.  第三层:
// 32.    sz = q.size() = 2
// 33.    进入 for 循环 (i 从 0 到 1)
// 34.      i = 0:
// 35.        node = q.front() (5), q.pop(). q = [4]
// 36.        node->left (null) 为空.
// 37.        node->right (null) 为空.
// 38.        检查 i == sz - 1 (0 == 2 - 1). 条件为 false.
// 39.      i = 1:
// 40.        node = q.front() (4), q.pop(). q = []
// 41.        node->left (null) 为空.
// 42.        node->right (null) 为空.
// 43.        检查 i == sz - 1 (1 == 2 - 1). 条件为 true.
// 44.        将 node->val (4) 加入 ans. ans = [1, 3, 4]
// 45.    for 循环结束
// 46.  回到 while 循环 (q 为空)
// 47. while 循环结束
// 48. 返回 ans ([1, 3, 4])
vector<int> rightSideView(TreeNode* root) {
    // 初始化结果向量
    vector<int> ans;
    // 如果根节点为空，直接返回空向量
    if(!root) return ans;
    // 创建队列用于层序遍历
    queue<TreeNode*> q;
    // 将根节点入队
    q.push(root);
    // 当队列不为空时，持续进行层序遍历
    while(!q.empty()) {
        // 获取当前层的节点数量
        int sz = q.size(); // 例如: 第一层 sz=1, 第二层 sz=2, 第三层 sz=2
        // 遍历当前层的所有节点
        for(int i = 0; i < sz; i++){
            // 取出队首节点
            TreeNode* node = q.front(); q.pop(); // 例如: 第一次循环 node=1, 第二次 node=2, 第三次 node=3 ...
            // 如果左子节点存在，将其入队，准备下一层遍历
            if(node->left) q.push(node->left); // 例如: node=1 时，将 2 入队
            // 如果右子节点存在，将其入队，准备下一层遍历
            if(node->right) q.push(node->right); // 例如: node=1 时，将 3 入队; node=2 时，将 5 入队
            // 判断当前节点是否是当前层的最后一个节点
            // 因为我们是从左到右处理每一层的节点，所以当 i 等于 sz-1 时，表示这是该层的最后一个节点
            if(i == sz - 1) ans.push_back(node->val); // 例如: i=0, sz=1 -> 加入 1; i=1, sz=2 -> 加入 3; i=1, sz=2 -> 加入 4
        }
    }
    // 返回包含右视图节点值的向量
    return ans;
}

// 主函数
int main(){
    // 关闭 C++ 标准流与 C 标准流的同步，提高 cin/cout 效率
    ios::sync_with_stdio(false);
    // 解除 cin 与 cout 的绑定，进一步提高效率
    cin.tie(nullptr);

    // n: 节点总数 (用于读取 tokens)
    int n; 
    // 从标准输入读取 n
    // 例如: 输入 7
    cin >> n;
    // 创建一个大小为 n 的字符串向量，用于存储树的层次遍历表示
    vector<string> arr(n);
    // 循环读取 n 个字符串 (节点值或 "null") 到 arr 中
    // 例如: 输入 "1" "2" "3" "null" "5" "null" "4"
    for(int i = 0; i < n; i++) cin >> arr[i];
    
    // 调用 buildTree 函数，根据输入的 arr 构建二叉树
    TreeNode* root = buildTree(arr);
    
    // 调用 rightSideView 函数获取二叉树的右视图
    auto view = rightSideView(root); // 例如: view = [1, 3, 4]
    
    // 遍历并输出右视图向量中的每个元素，以空格分隔
    // 例如: 输出 "1 3 4 "
    for(int v : view) cout << v << " ";
    
    // 程序正常结束
    return 0;
}
