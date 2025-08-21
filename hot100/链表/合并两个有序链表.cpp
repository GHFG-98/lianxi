#include <iostream>
#include <vector>

using namespace std;

// 定义链表节点结构体
struct ListNode {
    int val;        // 节点存储的值
    ListNode* next; // 指向下一个节点的指针
    ListNode(int val) : val(val), next(nullptr) {} // 构造函数：初始化节点值和next指针
};

// 合并两个有序链表
// 示例输入：l1 = [1,3,5], l2 = [2,4,6]
// 输出：[1,2,3,4,5,6]
ListNode* mergeTwoLists(ListNode* l1, ListNode* l2) {
    ListNode dummy(0); // 创建虚拟头节点，简化边界条件处理
    ListNode* current = &dummy; // 当前指针，用于构建新链表

    // 示例执行过程（l1=[1,3,5], l2=[2,4,6]）：
    // 1. 比较1和2，选择1，current->next指向1，current移动到1
    // 2. 比较3和2，选择2，current->next指向2，current移动到2
    // 3. 比较3和4，选择3，current->next指向3，current移动到3
    // 4. 比较5和4，选择4，current->next指向4，current移动到4
    // 5. 比较5和6，选择5，current->next指向5，current移动到5
    // 6. l1为空，连接剩余l2节点6
    while (l1 && l2) {
        if (l1->val < l2->val) {
            current->next = l1; // 选择较小节点
            l1 = l1->next;      // 移动l1指针
        } else {
            current->next = l2; // 选择较小节点
            l2 = l2->next;      // 移动l2指针
        }
        current = current->next; // 移动current指针
    }

    current->next = l1 ? l1 : l2; // 连接剩余链表
    return dummy.next; // 返回合并后的链表头节点
}

// 构造链表
// 示例输入：[1,2,3]
// 输出：1->2->3
ListNode* buildLinkedList(const vector<int>& values) {
    if (values.empty()) return nullptr; // 处理空输入
    ListNode* head = new ListNode(values[0]); // 创建头节点
    ListNode* current = head;
    for (size_t i = 1; i < values.size(); i++) {
        current->next = new ListNode(values[i]); // 创建并连接新节点
        current = current->next; // 移动指针
    }
    return head;
}

// 输出链表（空格分隔）
// 示例输入：1->2->3
// 输出：1 2 3
void printLinkedList(ListNode* head) {
    bool first = true; // 标记是否为第一个元素
    while (head) {
        if (!first) cout << " "; // 非首元素前加空格
        cout << head->val;
        head = head->next;
        first = false;
    }
    cout << "\n";
}

int main() {
    int t;
    cin >> t; // 读取测试用例数量
    while (t--) {
        int n;
        cin >> n; // 读取第一个链表大小
        vector<int> l1(n);
        for (int i = 0; i < n; i++) cin >> l1[i]; // 读取第一个链表元素

        int m;
        cin >> m; // 读取第二个链表大小
        vector<int> l2(m);
        for (int i = 0; i < m; i++) cin >> l2[i]; // 读取第二个链表元素

        ListNode* l1Head = buildLinkedList(l1); // 构造链表1
        ListNode* l2Head = buildLinkedList(l2);  // 构造链表2
        ListNode* mergedHead = mergeTwoLists(l1Head, l2Head); // 合并链表
        printLinkedList(mergedHead); // 输出结果
    }
    return 0;
}
