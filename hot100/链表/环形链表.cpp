#include <iostream>
#include <unordered_map>
using namespace std;

// 定义链表节点结构体
struct ListNode {
    int val;        // 节点存储的值
    ListNode *next; // 指向下一个节点的指针
    ListNode(int x) : val(x), next(nullptr) {} // 构造函数：初始化节点值和next指针
};

// 构建链表函数
// 示例输入：nodes = {1:(100,2), 2:(200,3), 3:(300,1)}, head_addr=1
// 输出：100->200->300->100（形成环）
ListNode* buildLinkedList(unordered_map<int, pair<int, int>> &nodes, int head_addr) {
    unordered_map<int, ListNode*> addressMap; // 存储已创建的节点，键是地址，值是节点指针
    
    // 创建头节点
    ListNode *head = new ListNode(nodes[head_addr].first); // 使用头节点的值创建新节点
    addressMap[head_addr] = head; // 将头节点存入map
    
    int curr_addr = nodes[head_addr].second; // 获取下一个节点的地址
    ListNode *prev = head; // 前驱指针初始指向头节点
    
    // 示例执行过程（nodes = {1:(100,2), 2:(200,3), 3:(300,1)}）：
    // 第一次循环：curr_addr=2，创建节点200，链接100->200
    // 第二次循环：curr_addr=3，创建节点300，链接200->300
    // 第三次循环：curr_addr=1，发现1已在map中，链接300->100，形成环
    while (curr_addr != -1) {
        // 检查当前地址是否已创建（检测环）
        if (addressMap.find(curr_addr) != addressMap.end()) {
            prev->next = addressMap[curr_addr]; // 链接到已存在的节点形成环
            break;
        }
        
        // 创建新节点
        ListNode *newNode = new ListNode(nodes[curr_addr].first);
        addressMap[curr_addr] = newNode; // 存入map
        prev->next = newNode; // 链接前驱节点
        prev = newNode;       // 更新前驱指针
        curr_addr = nodes[curr_addr].second; // 获取下一个地址
    }
    return head;
}

// 使用快慢指针检测链表是否有环
// 示例：输入100->200->300->100（有环），返回true
bool hasCycle(ListNode *head) {
    // 空链表或单节点无环
    if (!head || !head->next) return false;
    
    ListNode *slow = head; // 慢指针每次走1步
    ListNode *fast = head; // 快指针每次走2步
    
    // 示例执行过程（链表100->200->300->100）：
    // 第一次循环：slow=200, fast=300
    // 第二次循环：slow=300, fast=200
    // 第三次循环：slow=100, fast=300
    // 第四次循环：slow=200, fast=200（相遇，返回true）
    while (fast && fast->next) {
        slow = slow->next;      // 慢指针走1步
        fast = fast->next->next;// 快指针走2步
        
        if (slow == fast)       // 如果相遇说明有环
            return true;
    }
    return false; // 快指针走到末尾，无环
}

int main(){
    int n;
    cin >> n; // 输入节点数量
    
    // 处理空链表情况
    if(n == 0){
        cout << "false" << endl;
        return 0;
    }
    
    // 存储节点数据：{地址 : (值, 下一个地址)}
    unordered_map<int, pair<int, int>> nodes;
    int head_addr, val, next_addr;
    
    // 读取头节点
    cin >> head_addr >> val >> next_addr;
    nodes[head_addr] = {val, next_addr};
    
    // 读取剩余n-1个节点
    for (int i = 1; i < n; i++){
        int addr;
        cin >> addr >> val >> next_addr;
        nodes[addr] = {val, next_addr};
    }
    
    // 构建链表
    ListNode* head = buildLinkedList(nodes, head_addr);
    
    // 检测是否有环并输出结果
    cout << (hasCycle(head) ? "true" : "false") << endl;
    return 0;
}

