#include <iostream>
#include <sstream>
#include <vector>
#include <queue>
#include <string>
using namespace std;

// 定义链表节点结构体
struct ListNode {
    int val;        // 节点存储的整数值
    ListNode* next; // 指向下一个节点的指针
    ListNode(int x) : val(x), next(nullptr) {} // 构造函数，初始化节点值和指针
};

// 比较器，用于优先队列（小顶堆）
struct cmp {
    bool operator()(ListNode* a, ListNode* b) {
        return a->val > b->val; // 值越小优先级越高
    }
};

// 合并 k 个有序链表
ListNode* mergeKLists(vector<ListNode*>& lists) {
    // 创建优先队列（最小堆）
    priority_queue<ListNode*, vector<ListNode*>, cmp> pq;
    
    // 将每个链表的头节点（非空）入堆
    for (auto node : lists) {
        if (node)
            pq.push(node);
    }
    
    // 创建虚拟头节点简化操作
    ListNode* dummy = new ListNode(0);
    ListNode* current = dummy;
    
    // 不断从堆中取出最小节点，连接到结果链表
    while (!pq.empty()) {
        ListNode* node = pq.top(); // 获取当前最小节点
        pq.pop(); // 弹出最小节点
        current->next = node; // 连接到结果链表
        current = current->next; // 移动当前指针
        if (node->next) // 如果该节点还有下一个节点
            pq.push(node->next); // 将下一个节点入堆
    }
    
    ListNode* head = dummy->next; // 获取真正的头节点
    delete dummy; // 释放虚拟头节点
    return head; // 返回合并后的链表头
}

// 示例执行过程（以3个链表为例）：
// 输入链表：
// 链表1: 1->4->5
// 链表2: 1->3->4
// 链表3: 2->6
//
// 执行过程：
// 1. 初始堆状态：[1(链表1), 1(链表2), 2(链表3)]
// 2. 取出1(链表1)，连接后堆状态：[1(链表2), 2(链表3), 4(链表1)]
// 3. 取出1(链表2)，连接后堆状态：[2(链表3), 3(链表2), 4(链表1)]
// 4. 取出2(链表3)，连接后堆状态：[3(链表2), 4(链表1), 6(链表3)]
// 5. 取出3(链表2)，连接后堆状态：[4(链表1), 4(链表2), 6(链表3)]
// 6. 取出4(链表1)，连接后堆状态：[4(链表2), 5(链表1), 6(链表3)]
// 7. 取出4(链表2)，连接后堆状态：[5(链表1), 6(链表3)]
// 8. 取出5(链表1)，连接后堆状态：[6(链表3)]
// 9. 取出6(链表3)，连接后堆状态：[]
// 最终结果：1->1->2->3->4->4->5->6

int main() {
    int k;
    string line;
    
    // 读取第一行 k 的值（链表数量）
    getline(cin, line);
    k = stoi(line);
    vector<ListNode*> lists;
    
    // 逐行读取每个链表的数据
    for (int i = 0; i < k; i++) {
        getline(cin, line);
        if(line.empty()){
            lists.push_back(nullptr); // 空链表
            continue;
        }
        istringstream iss(line);
        int val;
        ListNode* dummy = new ListNode(0); // 虚拟头节点
        ListNode* current = dummy;
        // 读取当前行的所有整数并构建链表
        while (iss >> val) {
            current->next = new ListNode(val);
            current = current->next;
        }
        lists.push_back(dummy->next); // 添加链表头
        delete dummy; // 释放虚拟头节点
    }
    
    // 合并链表
    ListNode* merged = mergeKLists(lists);
    
    // 输出结果
    while (merged) {
        cout << merged->val;
        merged = merged->next;
        if(merged) cout << " "; // 节点间用空格分隔
    }
    cout << endl;
    
    return 0;
}

