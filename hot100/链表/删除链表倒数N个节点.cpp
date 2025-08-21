#include <iostream>
#include <vector>

using namespace std;

// 定义链表节点结构
struct ListNode {
    int val;        // 节点存储的值
    ListNode* next; // 指向下一个节点的指针
    ListNode(int x) : val(x), next(nullptr) {} // 构造函数：初始化节点值和next指针
};

// 删除链表倒数第n个节点
// 示例输入：head = [1,2,3,4,5], n = 2
// 输出：[1,2,3,5]
ListNode* removeNthFromEnd(ListNode* head, int n) {
    ListNode dummy(-1); // 创建虚拟头节点，简化边界条件处理
    dummy.next = head;
    ListNode* fast = &dummy, * slow = &dummy; // 初始化快慢指针

    // 示例执行过程（head=[1,2,3,4,5], n=2）：
    // 1. 快指针先移动3步（n+1），到达节点3
    // 2. 快慢指针同时移动，直到快指针到达末尾
    //    - 快指针在3，慢指针在dummy
    //    - 快指针在4，慢指针在1
    //    - 快指针在5，慢指针在2
    // 3. 此时慢指针指向要删除节点的前驱节点2
    for (int i = 0; i <= n; i++) {
        fast = fast->next; // 快指针先移动n+1步
    }

    while (fast) {
        fast = fast->next; // 快指针继续移动
        slow = slow->next; // 慢指针移动
    }

    slow->next = slow->next->next; // 删除目标节点
    return dummy.next; // 返回新的链表头部
}

// 通过数组构建链表
// 示例输入：[1,2,3]
// 输出：1->2->3
ListNode* buildLinkedList(vector<int>& lst) {
    if (lst.empty()) return nullptr; // 处理空输入
    ListNode* head = new ListNode(lst[0]); // 创建头节点
    ListNode* current = head;
    
    // 示例执行过程（输入[1,2,3]）：
    // 1. 创建节点1
    // 2. 创建节点2并连接到1
    // 3. 创建节点3并连接到2
    for (size_t i = 1; i < lst.size(); i++) {
        current->next = new ListNode(lst[i]); // 添加新节点
        current = current->next; // 移动指针
    }
    return head; // 返回链表头部
}

// 打印链表
// 示例输入：1->2->3
// 输出：1 2 3
void printLinkedList(ListNode* head) {
    while (head) {
        cout << head->val;
        if (head->next) cout << " "; // 空格分隔
        head = head->next;
    }
    cout << endl; // 输出换行
}

int main() {
    int sz;
    cin >> sz; // 读取链表长度

    vector<int> lst(sz);
    for (int i = 0; i < sz; i++) {
        cin >> lst[i]; // 读取链表数据
    }

    int n;
    cin >> n; // 读取要删除的倒数第n个节点

    ListNode* head = buildLinkedList(lst); // 构建链表
    head = removeNthFromEnd(head, n); // 删除节点
    printLinkedList(head); // 输出结果

    return 0;
}
