#include <iostream>
using namespace std;

// 定义链表节点结构体
struct ListNode {
    int val;        // 节点存储的值
    ListNode *next; // 指向下一个节点的指针
    ListNode(int x) : val(x), next(nullptr) {} // 构造函数：初始化节点值和next指针
};

// 反转链表函数
// 示例：输入 1->2->3->nullptr，返回 3->2->1->nullptr
ListNode* reverseList(ListNode* head) {
    ListNode* prev = nullptr; // 前驱节点初始化为空
    ListNode* curr = head;    // 当前节点从头节点开始
    
    // 示例执行过程（输入1->2->3）：
    // 第一次循环：nextNode=2, 1->nullptr, prev=1, curr=2
    // 第二次循环：nextNode=3, 2->1, prev=2, curr=3
    // 第三次循环：nextNode=nullptr, 3->2, prev=3, curr=nullptr
    while (curr) {
        ListNode* nextNode = curr->next; // 保存下一个节点
        curr->next = prev;              // 反转当前节点的指针
        prev = curr;                    // 前驱节点前进
        curr = nextNode;                // 当前节点前进
    }
    return prev; // 返回反转后的头节点
}

// 判断是否是回文链表
// 示例：输入 1->2->2->1->nullptr，返回 true
bool isPalindrome(ListNode* head) {
    // 空链表或单节点链表直接返回true
    if (!head || !head->next) return true;

    // 快慢指针找到中点
    // 示例（1->2->2->1）：slow停在第二个2，fast停在nullptr
    ListNode* slow = head, *fast = head;
    while (fast && fast->next) {
        slow = slow->next;      // 慢指针每次走一步
        fast = fast->next->next;// 快指针每次走两步
    }

    // 反转后半部分链表
    // 示例：反转2->1得到1->2
    ListNode* secondHalf = reverseList(slow);
    ListNode* firstHalf = head; // 前半部分链表头
    ListNode* temp = secondHalf; // 用于比较的临时指针
    bool isPalin = true;        // 回文标志

    // 比较前半部分和后半部分
    // 示例：比较1->2和1->2
    while (temp) {
        if (firstHalf->val != temp->val) {
            isPalin = false;    // 发现不匹配
            break;
        }
        firstHalf = firstHalf->next;
        temp = temp->next;
    }

    // 恢复链表（可选操作）
    reverseList(secondHalf);

    return isPalin;
}

int main() {
    int n;
    cin >> n; // 输入链表长度
    
    // 创建链表
    ListNode* head = nullptr, *tail = nullptr;
    // 示例输入（n=4）：1 2 2 1
    for (int i = 0; i < n; i++) {
        int val;
        cin >> val;
        ListNode* newNode = new ListNode(val); // 创建新节点
        if (!head) head = tail = newNode;      // 第一个节点
        else {
            tail->next = newNode; // 连接到链表尾部
            tail = newNode;       // 更新尾指针
        }
    }
    
    // 输出判断结果
    cout << (isPalindrome(head) ? "true" : "false") << endl;
    return 0;
}
