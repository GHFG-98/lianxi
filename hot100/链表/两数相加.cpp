#include <iostream>
#include <vector>

using namespace std;

// 定义链表节点结构
struct ListNode {
    int val;  // 存储节点的值
    ListNode* next;  // 指向下一个节点的指针

    // 构造函数，初始化节点值
    // 示例：ListNode(5) 创建值为5的节点
    ListNode(int x) : val(x), next(nullptr) {}
};

// 计算两个逆序存储的链表之和
// 示例输入：l1 = [2,4,3] (表示342), l2 = [5,6,4] (表示465)
// 输出：[7,0,8] (表示807)
ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
    ListNode dummy(-1);  // 创建虚拟头节点，简化边界条件处理
    ListNode* current = &dummy;  // 结果链表的指针
    int carry = 0;  // 进位变量，初始为0

    // 示例执行过程（l1=[2,4,3], l2=[5,6,4]）：
    // 1. 第一次循环：val1=2, val2=5, sum=7, carry=0, 创建节点7
    // 2. 第二次循环：val1=4, val2=6, sum=10, carry=1, 创建节点0
    // 3. 第三次循环：val1=3, val2=4, sum=8, carry=0, 创建节点8
    // 4. 循环结束，返回结果链表7->0->8
    while (l1 || l2 || carry) {
        int val1 = (l1) ? l1->val : 0;  // 获取 L1 当前位值，若为空则为0
        int val2 = (l2) ? l2->val : 0;  // 获取 L2 当前位值，若为空则为0
        int sum = val1 + val2 + carry;  // 计算当前位相加的值

        carry = sum / 10;  // 计算进位
        current->next = new ListNode(sum % 10);  // 存储当前位结果
        current = current->next;  // 移动指针

        if (l1) l1 = l1->next;  // 移动 L1 指针
        if (l2) l2 = l2->next;  // 移动 L2 指针
    }

    return dummy.next;  // 返回计算结果链表的头节点
}

// 通过数组构建链表
// 示例输入：[1,2,3]
// 输出：1->2->3
ListNode* buildLinkedList(vector<int>& lst) {
    if (lst.empty()) return nullptr;  // 处理空输入
    ListNode* head = new ListNode(lst[0]);  // 创建头节点
    ListNode* current = head;
    
    // 示例执行过程（输入[1,2,3]）：
    // 1. 创建节点1
    // 2. 创建节点2并连接到1
    // 3. 创建节点3并连接到2
    for (size_t i = 1; i < lst.size(); i++) {
        current->next = new ListNode(lst[i]);  // 添加新节点
        current = current->next;  // 移动指针
    }
    return head;  // 返回链表头部
}

// 打印链表
// 示例输入：1->2->3
// 输出：1 2 3
void printLinkedList(ListNode* head) {
    while (head) {
        cout << head->val;
        if (head->next) cout << " ";  // 空格分隔
        head = head->next;
    }
    cout << endl;  // 输出换行
}

int main() {
    int T;
    cin >> T;  // 读取测试用例数量

    // 示例执行过程（输入1组测试数据）：
    // 1. 输入：1
    // 2. 输入：3 2 4 3
    // 3. 输入：3 5 6 4
    // 4. 输出：7 0 8
    while (T--) {
        int n, m;
        cin >> n;  // 读取 L1 长度
        vector<int> lst1(n);
        for (int i = 0; i < n; i++) {
            cin >> lst1[i];  // 读取 L1 数据
        }

        cin >> m;  // 读取 L2 长度
        vector<int> lst2(m);
        for (int i = 0; i < m; i++) {
            cin >> lst2[i];  // 读取 L2 数据
        }

        ListNode* l1 = buildLinkedList(lst1);  // 构建 L1 链表
        ListNode* l2 = buildLinkedList(lst2);  // 构建 L2 链表

        ListNode* result = addTwoNumbers(l1, l2);  // 计算链表和
        printLinkedList(result);  // 输出结果
    }

    return 0;
}
