#include <bits/stdc++.h>
// 引入标准库，包含常用的头文件 (iostream, vector, string, queue, etc.)
using namespace std;
// 使用标准命名空间，避免写 std::cout, std::vector 等

// 定义二叉树节点结构体
struct TreeNode {
    int val; // 节点存储的值
    TreeNode *left, *right; // 指向左、右子节点的指针
    // 构造函数：创建一个新节点，初始化节点值，并将左右子节点设为 nullptr
    // 例如: TreeNode* node = new TreeNode(10); 创建一个值为 10 的节点
    TreeNode(int x): val(x), left(nullptr), right(nullptr) {}
};

// 根据层次遍历结果（字符串向量）构造二叉树的函数
// 与上一个文件中的 buildTree 函数逻辑相同
// 例如: 输入 tokens = {"3", "1", "4", "null", "2"} 会构建如下结构的树：
//       3
//      / \
//     1   4
//      \
//       2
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

// 全局变量，用于在中序遍历中计数
int countK = 0; // 记录当前是中序遍历访问到的第几个节点
// 全局变量，存储找到的第 k 小的节点的值
int answer = -1; // 初始化为 -1，表示尚未找到答案

// 中序遍历函数，用于查找 BST 中第 k 小的元素
// BST 的中序遍历结果是一个递增序列
// root: 当前遍历到的节点
// k: 要查找的第 k 小
// 例如: 对于树
//       3
//      / \
//     1   4
//      \
//       2
// 中序遍历顺序是: 1 -> 2 -> 3 -> 4
// 如果 k = 1, 结果是 1
// 如果 k = 2, 结果是 2
// 如果 k = 3, 结果是 3
// 如果 k = 4, 结果是 4
// 
// 详细执行步骤 (k = 3): (root 指向节点 3)
// 1. inorder(3, 3)
// 2.   inorder(1, 3)  (进入左子树)
// 3.     inorder(nullptr, 3) (节点 1 的左子树为空，返回)
// 4.     访问节点 1: ++countK (countK=1). 1 != 3.
// 5.     inorder(2, 3)  (进入节点 1 的右子树)
// 6.       inorder(nullptr, 3) (节点 2 的左子树为空，返回)
// 7.       访问节点 2: ++countK (countK=2). 2 != 3.
// 8.       inorder(nullptr, 3) (节点 2 的右子树为空，返回)
// 9.     从 inorder(2, 3) 返回
// 10.   从 inorder(1, 3) 返回
// 11.  访问节点 3: ++countK (countK=3). 3 == 3.
// 12.    设置 answer = 3. 返回.
// 13. (由于 answer != -1, 后续对 inorder(4, 3) 的调用会直接返回，实现剪枝)
void inorder(TreeNode* root, int k) {
    // 基本情况：如果当前节点为空，或者已经找到了答案 (answer != -1)，则直接返回
    // answer != -1 用于剪枝，一旦找到第 k 小的数，后续的遍历就不需要进行了
    // 例如: 在上面的步骤 13 中，当从 inorder(3, 3) 返回后，主函数调用栈结束。
    // 如果没有剪枝，它会继续调用 inorder(4, 3)，但因为 answer=3 != -1，会立即返回。
    if(!root || answer != -1) return;
    
    // 1. 递归遍历左子树
    // 例如: 步骤 2, 3, 6
    inorder(root->left, k);
    
    // 检查是否在遍历左子树时已经找到了答案，如果是，则提前返回
    if (answer != -1) return;

    // 2. 访问当前节点 (根节点)
    // 将计数器 countK 加 1
    // 例如: 步骤 4, 7, 11
    // 检查当前节点是否是第 k 个被访问到的节点
    if(++countK == k) {
        // 如果是，将当前节点的值赋给 answer
        // 例如: 步骤 12
        answer = root->val;
        // 找到答案后，直接返回，后续的右子树遍历不再需要
        return;
    }
    
    // 3. 递归遍历右子树 (仅在当前节点不是第 k 小且答案未找到时执行)
    // 例如: 步骤 5, 8
    inorder(root->right, k);
}

// 主函数
int main(){
    // 关闭 C++ 标准流与 C 标准流的同步，提高 cin/cout 效率
    ios::sync_with_stdio(false);
    // 解除 cin 与 cout 的绑定，进一步提高效率
    cin.tie(nullptr);

    // n: 节点总数 (用于读取 tokens), k: 要查找的第 k 小
    int n, k;
    // 从标准输入读取 n 和 k
    // 例如: 输入 5 3 (表示有 5 个 token，要找第 3 小的数)
    cin >> n >> k;
    // 创建一个大小为 n 的字符串向量，用于存储树的层次遍历表示
    vector<string> arr(n);
    // 循环读取 n 个字符串 (节点值或 "null") 到 arr 中
    // 例如: 输入 "3" "1" "4" "null" "2"
    for(int i = 0; i < n; i++) cin >> arr[i];
    
    // 调用 buildTree 函数，根据输入的 arr 构建二叉树
    TreeNode* root = buildTree(arr);
    
    // 调用 inorder 函数，执行中序遍历查找第 k 小的元素
    inorder(root, k);
    
    // 输出找到的第 k 小的元素的值 (存储在全局变量 answer 中)
    // 例如: 对于上面的例子 (n=5, k=3, arr={"3", "1", "4", "null", "2"}), 输出 3
    cout << answer << "\n"; // 输出换行符
    
    // 程序正常结束
    return 0;
}
