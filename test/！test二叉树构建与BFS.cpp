#include<bits/stdc++.h>
#include <cstdio>
#include <queue>
#include <vector>
using namespace std;

// 定义二叉树节点结构体
struct tree{
    int val;         // 节点存储的整数值
    tree* left;      // 指向左子节点的指针
    tree* right;     // 指向右子节点的指针
    // 构造函数：初始化新节点
    // 参数x：节点值，构造时将左右指针初始化为空
    tree(int x): val(x),left(nullptr),right(nullptr){}
};

// 层序遍历(BFS)函数
// 参数：root - 二叉树根节点指针
void bfs(tree* root)  
{
    // 创建队列用于存储待访问的节点
    queue<tree*> q;
    q.push(root);  // 根节点首先入队

    while(!q.empty())  // 当队列不为空时继续处理
    {
        tree* cur=q.front();  // 获取队首节点
        q.pop();             // 队首节点出队
        cout<<cur->val<<endl; // 输出当前节点值
        
        // 将左子节点入队（如果存在）
        if(cur->left)q.push(cur->left);
        // 将右子节点入队（如果存在）
        if(cur->right)q.push(cur->right);
    }
}

int main()
{
    // 读取输入数据
    string num;
    getline(cin,num);  // 读取整行输入
    stringstream ss(num);  // 使用字符串流分割输入
    
    vector<int> shu;  // 存储输入的数字
    int x;
    while(ss>>x)  // 逐个读取数字
    {
        shu.push_back(x);  // 存入vector
    }

    // 构建二叉树节点数组
    vector<tree*> nodes(shu.size(),nullptr);  // 初始化节点指针数组
    for(size_t i=0;i<shu.size();i++)
    {
        if(shu[i]!=-1)  // -1表示空节点
        {
            nodes[i]=new tree(shu[i]);  // 创建新节点
        }
    } 

    // 设置根节点（数组第一个元素）
    tree* root=nodes[0];

    // 建立节点间的连接关系
    for(size_t i=0;i<shu.size();i++)
    {
        if(nodes[i]) {  // 确保当前节点存在
            // 设置左子节点（索引2*i+1）
            if(2*i+1<nodes.size())nodes[i]->left=nodes[2*i+1];
            // 设置右子节点（索引2*i+2）
            if(2*i+2<nodes.size())nodes[i]->right=nodes[2*i+2];
        }
    } 

    // 执行层序遍历
    bfs(root);

    return 0;
}