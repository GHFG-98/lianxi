// 包含C++标准库中的所有常用头文件
#include <bits/stdc++.h>
using namespace std;  // 使用标准命名空间

// 定义链表节点结构体
// 链表是一种动态数据结构，由节点（Node）组成，每个节点包含数据和指向下一个节点的指针
struct ListNode {
    int val;                     // 节点存储的数据值
    ListNode* next;              // 指向下一个节点的指针
    // 节点构造函数，初始化节点时设置数据值，并将next指针设为空
    ListNode(int x) : val(x), next(nullptr) {}
};

// 创建链表函数：接收一个整数数组，将其转换为链表结构
// 参数：nums - 存储输入数据的vector数组
// 返回值：指向链表头节点的指针
ListNode* createLinkedList(const vector<int>& nums) {
    // 如果输入数组为空，返回空指针
    if (nums.empty()) return nullptr;

    // 创建头节点，使用数组第一个元素初始化
    ListNode* head = new ListNode(nums[0]);
    // 创建当前节点指针，初始指向头节点
    ListNode* curr = head;
    
    // 遍历数组剩余元素，创建新节点并链接
    for (size_t i = 1; i < nums.size(); i++) {
        // 创建新节点并链接到当前节点之后
        curr->next = new ListNode(nums[i]);
        // 将当前节点指针移动到新创建的节点
        curr = curr->next;
    }
    // 返回链表的头节点指针
    return head;
}

// 遍历并打印链表中的所有元素
// 参数：head - 指向链表头节点的指针
void printLinkedList(ListNode* head) {
    // 创建当前节点指针，初始指向头节点
    ListNode* curr = head;
    // 当当前节点不为空时，继续遍历
    while (curr) {
        // 打印当前节点的值
        cout << curr->val << endl;
        // 将当前节点指针移动到下一个节点
        curr = curr->next;
    }
}

// 主函数：程序入口
int main() {
    int n;
    cin >> n;  // 从标准输入读取数组长度

    // 创建大小为n的整数数组
    vector<int> nums(n);
    // 循环读取n个整数，存入数组
    for (int i = 0; i < n; i++) {
        cin >> nums[i];  // 读取每个数组元素
    }

    // 调用createLinkedList函数，将数组转换为链表
    ListNode* head = createLinkedList(nums);
    // 调用printLinkedList函数，打印链表中的所有元素
    printLinkedList(head);

    return 0;  // 程序正常结束
}
