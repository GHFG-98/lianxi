// 引入 C++ 标准库，bits/stdc++.h 是一个包含了大多数标准库头文件的便捷头文件（非标准，但在竞赛和一些编译器中常用）
#include <bits/stdc++.h>
// 使用 std 命名空间，这样就不需要在标准库类型前写 std::
using namespace std;

// 定义二叉树节点的结构体
struct TreeNode {
    int val; // 节点存储的值
    TreeNode *left; // 指向左子节点的指针
    TreeNode *right; // 指向右子节点的指针
    // 构造函数，用于创建一个新的 TreeNode 对象
    // 参数 x: 节点的值
    // 初始化列表: val(x) 将传入的 x 赋值给成员变量 val, left(nullptr) 和 right(nullptr) 将左右子指针初始化为空
    // 示例: TreeNode* node = new TreeNode(5); 创建一个值为 5 的新节点
    TreeNode(int x): val(x), left(nullptr), right(nullptr) {}
};

// 根据层次遍历（Level Order Traversal）的字符串数组结果构造二叉树
// 参数 tokens: 一个字符串向量，表示二叉树的层次遍历序列，"null" 表示空节点
// 返回值: 指向构建好的二叉树根节点的指针
// 示例输入: tokens = {"1", "2", "3", "null", "4", "null", "5"}
// 对应树结构:
//      1
//     / \
//    2   3
//     \   \
//      4   5
TreeNode* buildTree(const vector<string>& tokens) {
    // 如果输入为空或第一个元素是 "null"，表示空树，返回空指针
    if (tokens.empty() || tokens[0] == "null")
        return nullptr;
    
    // 创建根节点，值为 tokens[0] 转换成的整数
    TreeNode* root = new TreeNode(stoi(tokens[0]));
    // 创建一个队列，用于辅助层次遍历构建
    queue<TreeNode*> q;
    // 将根节点入队
    q.push(root);
    // 初始化索引 i，指向 tokens 中下一个要处理的元素（根节点后的第一个元素）
    int i = 1;
    // 当索引 i 未越界时，继续处理
    while (i < tokens.size()) {
        // 取出队首节点作为当前处理的父节点
        TreeNode* current = q.front();
        // 将队首节点出队
        q.pop();
        // 构造左子节点
        // 如果索引 i 未越界且 tokens[i] 不为 "null"
        if (i < tokens.size() && tokens[i] != "null") {
            // 创建新的左子节点，值为 tokens[i] 转换成的整数
            current->left = new TreeNode(stoi(tokens[i]));
            // 将新创建的左子节点入队，以便后续处理它的子节点
            q.push(current->left);
        }
        // 索引 i 向后移动一位，准备处理右子节点或下一个父节点的左子节点
        i++;
        // 构造右子节点
        // 如果索引 i 未越界且 tokens[i] 不为 "null"
        if (i < tokens.size() && tokens[i] != "null") {
            // 创建新的右子节点，值为 tokens[i] 转换成的整数
            current->right = new TreeNode(stoi(tokens[i]));
            // 将新创建的右子节点入队
            q.push(current->right);
        }
        // 索引 i 向后移动一位，准备处理下一个父节点的左子节点
        i++;
    }
    // 返回构建好的二叉树的根节点
    return root;
}

// 将二叉树原地展开为单链表（前序遍历顺序）
// 参数 root: 指向二叉树根节点的指针
// 返回值: 指向展开后链表的最后一个节点的指针（即原树最右下角的节点）
// 核心思想：
// 1. 递归地展开左子树，得到左子树展开后的尾节点 leftTail。
// 2. 递归地展开右子树，得到右子树展开后的尾节点 rightTail。
// 3. 如果左子树存在 (leftTail 不为空):
//    a. 将左子树展开后的尾节点 (leftTail) 的右指针指向原子树的右子树 (root->right)。
//    b. 将原子树的右子树移动到原子树的左子树展开后的链表的末尾 (root->right = root->left)。
//    c. 将原子树的左子节点设置为空 (root->left = nullptr)。
// 4. 返回整个展开链表的尾节点。优先返回 rightTail，如果它不存在则返回 leftTail，如果两者都不存在则返回 root 本身。
//
// 逐步执行示例：
// 假设输入树为：
//      1
//     / \
//    2   5
//   / \   \
//  3   4   6
//
// 1. flatten(1) 调用:
//    - flatten(2) 调用:
//      - flatten(3) 调用:
//        - flatten(nullptr) 返回 nullptr (leftTail of 3)
//        - flatten(nullptr) 返回 nullptr (rightTail of 3)
//        - leftTail (nullptr) 为空，不执行 if(leftTail) 块
//        - 返回 root (节点 3) 作为 flatten(3) 的结果 (tail of subtree 3)
//      - flatten(4) 调用:
//        - flatten(nullptr) 返回 nullptr (leftTail of 4)
//        - flatten(nullptr) 返回 nullptr (rightTail of 4)
//        - leftTail (nullptr) 为空，不执行 if(leftTail) 块
//        - 返回 root (节点 4) 作为 flatten(4) 的结果 (tail of subtree 4)
//      - flatten(2) 继续执行:
//        - leftTail = flatten(3) 的结果 (节点 3)
//        - rightTail = flatten(4) 的结果 (节点 4)
//        - leftTail (节点 3) 不为空，执行 if(leftTail) 块:
//          - leftTail->right (3->right) = root->right (2->right，即节点 4)
//          - root->right (2->right) = root->left (2->left，即节点 3)
//          - root->left (2->left) = nullptr
//          - 此时以 2 为根的子树变为: 2 -> 3 -> 4
//        - 返回 rightTail (节点 4) 作为 flatten(2) 的结果 (tail of subtree 2)
//    - flatten(5) 调用:
//      - flatten(nullptr) 返回 nullptr (leftTail of 5)
//      - flatten(6) 调用:
//        - flatten(nullptr) 返回 nullptr (leftTail of 6)
//        - flatten(nullptr) 返回 nullptr (rightTail of 6)
//        - leftTail (nullptr) 为空，不执行 if(leftTail) 块
//        - 返回 root (节点 6) 作为 flatten(6) 的结果 (tail of subtree 6)
//      - flatten(5) 继续执行:
//        - leftTail = flatten(nullptr) 的结果 (nullptr)
//        - rightTail = flatten(6) 的结果 (节点 6)
//        - leftTail (nullptr) 为空，不执行 if(leftTail) 块
//        - 返回 rightTail (节点 6) 作为 flatten(5) 的结果 (tail of subtree 5)
//    - flatten(1) 继续执行:
//      - leftTail = flatten(2) 的结果 (节点 4)
//      - rightTail = flatten(5) 的结果 (节点 6)
//      - leftTail (节点 4) 不为空，执行 if(leftTail) 块:
//        - leftTail->right (4->right) = root->right (1->right，即节点 5)
//        - root->right (1->right) = root->left (1->left，即节点 2)
//        - root->left (1->left) = nullptr
//        - 此时以 1 为根的树变为: 1 -> 2 -> 3 -> 4 -> 5 -> 6
//      - 返回 rightTail (节点 6) 作为 flatten(1) 的最终结果 (tail of the entire flattened list)
//
// 最终结果 (从 root=1 开始的链表): 1 -> 2 -> 3 -> 4 -> 5 -> 6
TreeNode* flatten(TreeNode* root) {
    // 如果当前节点为空，直接返回空指针
    if(!root) return nullptr;
    // 递归展开左子树，并获取左子树展开后的尾节点
    TreeNode* leftTail = flatten(root->left);
    // 递归展开右子树，并获取右子树展开后的尾节点
    TreeNode* rightTail = flatten(root->right);
    // 如果左子树展开后存在（即左子树不为空）
    if(leftTail) {
        // 将左子树的尾节点的右指针指向原子树的右子树
        leftTail->right = root->right;
        // 将原子树的右指针指向原子树的左子树（现在是展开后的左链表头）
        root->right = root->left;
        // 将原子树的左指针设置为空，因为左子树已经移到右边了
        root->left = nullptr;
    }
    // 返回整个展开链表的尾节点
    // 优先返回右子树的尾节点，如果右子树为空，则返回左子树的尾节点
    // 如果左右子树都为空，则返回当前节点 root 本身作为尾节点
    return rightTail ? rightTail : (leftTail ? leftTail : root);
}

// 将二叉树序列化为层次遍历的字符串数组（主要用于验证 flatten 的结果）
// 参数 root: 指向二叉树（或已展开的链表头）根节点的指针
// 返回值: 表示二叉树层次遍历序列的字符串向量
// 示例: 对于 flatten 后的链表 1 -> 2 -> 3 -> 4 -> 5 -> 6
// 输出: {"1", "null", "2", "null", "3", "null", "4", "null", "5", "null", "6"}
vector<string> serialize(TreeNode* root) {
    // 存储结果的字符串向量
    vector<string> res;
    // 用于层次遍历的队列
    queue<TreeNode*> q;
    // 将根节点（或链表头）入队
    q.push(root);
    // 当队列不为空时，继续遍历
    while(!q.empty()) {
        // 取出队首节点
        TreeNode* node = q.front(); q.pop();
        // 如果节点不为空
        if(node) {
            // 将节点值转换为字符串并添加到结果向量中
            res.push_back(to_string(node->val));
            // 将其左右子节点（即使是 null）入队，以保持层次结构
            q.push(node->left);
            q.push(node->right);
        } else {
            // 如果节点为空，添加 "null" 字符串到结果向量中
            res.push_back("null");
        }
    }
    // 移除结果向量末尾连续的 "null"，因为它们不表示实际的结构
    while(!res.empty() && res.back() == "null")
        res.pop_back();
    // 返回序列化后的字符串向量
    return res;
}

// 主函数，程序的入口点
int main(){
    // 关闭 C++ 标准输入输出流与 C 标准输入输出流的同步，提高cin/cout效率
    ios::sync_with_stdio(false);
    // 解除 cin 与 cout 的绑定，进一步提高效率
    cin.tie(nullptr);

    // 存储从标准输入读取的字符串（表示树的层次遍历）
    vector<string> arr;
    // 用于临时存储读取的每个字符串
    string s;
    // 循环读取标准输入，直到没有更多输入，将每个字符串存入 arr
    // 示例输入 (在命令行或通过管道): 1 2 5 3 4 null 6
    while(cin >> s) arr.push_back(s);
    // 使用 buildTree 函数根据输入的字符串数组构建二叉树
    TreeNode* root = buildTree(arr);
    // 调用 flatten 函数将构建好的二叉树原地展开为单链表
    flatten(root);
    // 使用 serialize 函数将展开后的链表（仍视为树结构）序列化为字符串数组
    auto ans = serialize(root);
    // 遍历序列化后的结果数组
    for(int i = 0; i < ans.size(); i++){
        // 输出当前元素
        cout << ans[i] << 
        // 如果不是最后一个元素，则输出一个空格作为分隔符，否则不输出空格
        (i+1<ans.size() ? " " : "");
    }
    // 示例输出: 1 null 2 null 3 null 4 null 5 null 6
    // 程序正常结束，返回 0
    return 0;
}
