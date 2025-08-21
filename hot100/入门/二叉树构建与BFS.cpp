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
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

// 构建二叉树函数：将输入的数组转换为二叉树结构
// 参数：nums - 存储输入数据的vector数组，其中-1表示空节点
// 返回值：指向二叉树根节点的指针
TreeNode* buildTree(const vector<int>& nums) {
    // 如果输入数组为空或第一个元素为-1，返回空指针
    if (nums.empty() || nums[0] == -1) return nullptr;

    // 创建一个vector数组存储所有节点的指针
    // 这样可以方便地通过索引访问任意节点
    vector<TreeNode*> nodes(nums.size(), nullptr);
    // 第一次遍历：创建所有非空节点
    for (size_t i = 0; i < nums.size(); i++) {
        // 当数组元素不为-1时，创建新节点
        if (nums[i] != -1) nodes[i] = new TreeNode(nums[i]);
    }

    // 第二次遍历：建立节点之间的连接关系
    for (size_t i = 0; i < nums.size(); i++) {
        if (nodes[i]) {  // 如果当前节点不为空
            // 对于索引i，其左子节点的索引为2*i+1
            if (2 * i + 1 < nums.size()) nodes[i]->left = nodes[2 * i + 1];
            // 对于索引i，其右子节点的索引为2*i+2
            if (2 * i + 2 < nums.size()) nodes[i]->right = nodes[2 * i + 2];
        }
    }
    
    return nodes[0];  // 返回根节点（第一个节点）
}

// 层序遍历函数：按层次顺序遍历并打印二叉树中的所有节点
// 参数：root - 指向二叉树根节点的指针
// 层序遍历使用队列实现，先将根节点入队，然后循环处理队列中的节点
void levelOrder(TreeNode* root) {
    // 如果树为空，直接返回
    if (!root) return;
    // 创建队列用于存储待访问的节点
    queue<TreeNode*> q;
    // 将根节点入队
    q.push(root);
    // 当队列不为空时，继续遍历
    while (!q.empty()) {
        // 取出队首节点
        TreeNode* curr = q.front();
        q.pop();  // 将该节点从队列中移除
        // 打印当前节点的值
        cout << curr->val << endl;
        // 如果左子节点存在，将其加入队列
        if (curr->left) q.push(curr->left);
        // 如果右子节点存在，将其加入队列
        if (curr->right) q.push(curr->right);
    }
}

// 主函数：程序入口
int main() {
    // 从标准输入读取一行数据
    string line;
    getline(cin, line);  // 使用getline读取整行输入，包含空格
    
    // 使用字符串流处理输入数据
    // istringstream用于将字符串按空格分割成多个数值
    istringstream iss(line);
    vector<int> nums;  // 存储输入的数值
    int val;
    // 循环读取数值，直到没有更多输入
    while (iss >> val) {
        nums.push_back(val);  // 将读取的数值添加到vector中
    }

    // 调用buildTree函数构建二叉树
    TreeNode* root = buildTree(nums);
    // 调用levelOrder函数进行层序遍历并打印结果
    levelOrder(root);

    return 0;  // 程序正常结束
}
