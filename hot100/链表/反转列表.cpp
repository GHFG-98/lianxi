#include <iostream>
using namespace std;

// 定义链表节点结构体
struct ListNode {
    int val;            // 节点的值
    ListNode* next;     // 指向下一个节点的指针
    ListNode(int x): val(x), next(nullptr) {}  // 构造函数：初始化节点值为x，下一个节点指针为空
};

class Solution {
public:
    // 反转链表函数：将链表反转，返回反转后的头节点
    // 例如：输入 1->2->3->nullptr，返回 3->2->1->nullptr
    ListNode* reverseList(ListNode* head) {
        // 示例执行过程（以输入1->2->3为例）：
        // 初始状态：prev = nullptr, curr = 1->2->3->nullptr
        // 第一次循环：保存2，1->nullptr，prev=1，curr=2->3->nullptr
        // 第二次循环：保存3，2->1->nullptr，prev=2，curr=3->nullptr
        // 第三次循环：保存nullptr，3->2->1->nullptr，prev=3，curr=nullptr
        // 循环结束，返回prev（值为3，即新的头节点）

        ListNode* prev = nullptr;  // 初始化前驱节点为nullptr（反转后的尾部）
        ListNode* curr = head;     // 当前节点指针指向头节点（待处理的节点）

        // 当还有节点需要处理时，继续循环
        while (curr != nullptr) {
            // 步骤1：保存下一个节点，因为马上要改变curr->next的指向
            ListNode* nextTemp = curr->next;

            // 步骤2：反转当前节点的指针，使其指向前一个节点
            curr->next = prev;

            // 步骤3：移动prev和curr指针，为处理下一个节点做准备
            prev = curr;        // prev移动到当前节点
            curr = nextTemp;    // curr移动到下一个节点（之前保存的节点）
        }

        // 返回反转后的头节点（原链表的最后一个节点）
        return prev;
    }
};

int main() {
    int n;
    cin >> n;  // 输入链表长度
    if(n == 0) return 0;  // 如果长度为0，直接返回

    // 创建链表的第一个节点（头节点）
    int x;
    cin >> x;
    ListNode* head = new ListNode(x);  // 创建头节点
    ListNode* tail = head;             // tail指针指向当前链表的最后一个节点

    // 逐个创建并连接后续节点
    for(int i = 1; i < n; i++) {
        cin >> x;
        tail->next = new ListNode(x);  // 创建新节点并连接到链表尾部
        tail = tail->next;             // 更新tail指针到新的尾部节点
    }

    // 创建Solution对象并调用反转链表函数
    Solution sol;
    ListNode* newHead = sol.reverseList(head);

    // 输出反转后的链表
    // 例如：输入 1 2 3，输出 3 2 1
    while(newHead != nullptr) {
        cout << newHead->val;          // 输出当前节点的值
        if(newHead->next != nullptr)   // 如果不是最后一个节点
            cout << " ";              // 输出空格分隔符
        newHead = newHead->next;       // 移动到下一个节点
    }

    return 0;  // 程序正常结束
}
