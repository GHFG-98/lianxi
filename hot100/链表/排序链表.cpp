// 链表节点结构体定义
struct ListNode {
    int val;        // 节点存储的整数值
    ListNode* next; // 指向下一个节点的指针
    ListNode(int x) : val(x), next(nullptr) {} // 构造函数，初始化节点值和指针
};

// 归并排序主函数
ListNode* sortList(ListNode* head) {
    // 递归终止条件：链表为空或只有一个节点
    if(!head || !head->next) return head;

    // 使用快慢指针找到链表中点
    ListNode* slow = head;  // 慢指针每次走一步
    ListNode* fast = head->next; // 快指针每次走两步
    while(fast && fast->next){
        slow = slow->next;
        fast = fast->next->next;
    }

    // 分割链表为两部分
    ListNode* mid = slow->next; // 后半部分的头节点
    slow->next = nullptr; // 切断前后两部分连接

    // 递归排序前后两部分
    ListNode* left = sortList(head);  // 排序前半部分
    ListNode* right = sortList(mid);  // 排序后半部分

    // 合并两个有序链表
    ListNode dummy(0); // 虚拟头节点简化操作
    ListNode* cur = &dummy; // 当前节点指针
    while(left && right){
        if(left->val <= right->val){
            cur->next = left;  // 连接较小值的节点
            left = left->next;  // 移动左链表指针
        } else {
            cur->next = right; // 连接较小值的节点
            right = right->next; // 移动右链表指针
        }
        cur = cur->next; // 移动当前指针
    }
    // 连接剩余节点
    cur->next = left ? left : right;
    return dummy.next; // 返回排序后的链表头
}

// 示例执行过程（以链表4->2->1->3为例）：
// 1. 初始调用：sortList(4->2->1->3)
// 2. 分割链表：
//    - 前半部分：4->2
//    - 后半部分：1->3
// 3. 递归排序前半部分：sortList(4->2)
//    - 分割为4和2
//    - 合并后得到2->4
// 4. 递归排序后半部分：sortList(1->3)
//    - 分割为1和3
//    - 合并后得到1->3
// 5. 合并两个有序链表2->4和1->3：
//    - 第一次比较：连接1
//    - 第二次比较：连接2
//    - 第三次比较：连接3
//    - 连接剩余节点4
// 6. 最终结果：1->2->3->4

int main() {
    // 读取输入构建链表
    string line;
    getline(cin, line); // 读取一行输入
    stringstream ss(line); // 使用字符串流处理输入
    int num;
    ListNode dummy(0), *cur = &dummy; // 使用虚拟头节点简化操作
    while(ss >> num){
        cur->next = new ListNode(num); // 创建新节点
        cur = cur->next; // 移动当前指针
    }

    // 排序链表
    ListNode* res = sortList(dummy.next);

    // 输出排序结果
    while(res){
        cout << res->val;
        if(res->next) cout << " "; // 节点间用空格分隔
        res = res->next;
    }
    cout << endl;
    return 0;
}
