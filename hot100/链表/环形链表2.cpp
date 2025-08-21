#include <iostream>
#include <vector>
using namespace std;

// 定义链表节点结构体
struct ListNode {
    int val;        // 节点存储的值
    ListNode *next; // 指向下一个节点的指针
    ListNode(int x) : val(x), next(NULL) {} // 构造函数：初始化节点值和next指针
};

// 检测环并返回环的入口节点
// 示例输入：1->2->3->4->2（环在节点2处）
// 输出：返回节点2
ListNode* detectCycle(ListNode *head) {
    ListNode *slow = head, *fast = head; // 初始化快慢指针

    // 第一阶段：判断是否有环
    // 示例执行过程（链表1->2->3->4->2）：
    // 第一次循环：slow=2, fast=3
    // 第二次循环：slow=3, fast=2
    // 第三次循环：slow=4, fast=4（相遇，说明有环）
    while (fast && fast->next) {
        slow = slow->next;        // 慢指针走一步
        fast = fast->next->next;  // 快指针走两步
        if (slow == fast) break;  // 相遇，说明有环
    }
    
    // 如果fast或fast->next为空，说明无环
    if (!fast || !fast->next) return NULL;

    // 第二阶段：找到环的入口
    // 数学原理：相遇点到入口的距离 = 头节点到入口的距离
    // 示例执行过程（继续上面的例子）：
    // slow重新指向head(1), fast保持在相遇点(4)
    // 第一次循环：slow=2, fast=2（相遇，返回节点2）
    slow = head;  // 重新指向头部
    while (slow != fast) {
        slow = slow->next;
        fast = fast->next;
    }

    return slow;  // 返回入环点
}

int main() {
    int n;
    cin >> n; // 输入节点数量
    
    // 处理空链表情况
    if(n == 0) {
        cout << "null" << endl;
        return 0;
    }
    
    // 读取节点值
    vector<int> vals(n);
    for (int i = 0; i < n; i++) {
        cin >> vals[i];
    }
    
    // 读取环的入口位置
    int pos;
    cin >> pos;
    
    // 构造链表
    vector<ListNode*> nodes;
    for (int i = 0; i < n; i++) {
        nodes.push_back(new ListNode(vals[i])); // 创建所有节点
    }
    
    // 连接节点
    for (int i = 0; i < n - 1; i++) {
        nodes[i]->next = nodes[i+1]; // 连接普通节点
    }
    
    // 处理环
    if (pos != -1) {
        nodes[n-1]->next = nodes[pos]; // 最后一个节点指向pos位置节点形成环
    }
    
    ListNode* head = nodes[0]; // 获取头节点
    
    // 查找环入口
    ListNode* entry = detectCycle(head);
    
    // 输出结果
    if (entry == nullptr) {
        cout << "null" << endl;
    } else {
        // 计算入口节点的索引
        int idx = 0;
        ListNode* cur = head;
        while (cur != entry) {
            cur = cur->next;
            idx++;
        }
        cout << idx << endl;
    }
    
    return 0;
}
