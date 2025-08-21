// 链表节点结构体定义
struct ListNode {
    int val;        // 节点存储的整数值
    ListNode* next; // 指向下一个节点的指针
    ListNode(int x) : val(x), next(nullptr) {} // 构造函数，初始化节点值和next指针为空
};

// 交换链表中相邻的两个节点
ListNode* swapPairs(ListNode* head) {
    // 创建虚拟头节点，简化头节点处理
    ListNode dummy(-1); 
    dummy.next = head;
    ListNode* prev = &dummy; // prev指针指向当前处理的前驱节点

    // 示例执行过程（以链表1->2->3->4为例）：
    // 1. 初始状态：dummy(-1)->1->2->3->4, prev指向dummy
    // 2. 第一次循环：
    //    - first=1, second=2
    //    - 交换1和2：dummy->2->1->3->4
    //    - prev移动到1
    // 3. 第二次循环：
    //    - first=3, second=4
    //    - 交换3和4：dummy->2->1->4->3
    //    - prev移动到3
    // 4. 循环结束，返回dummy.next(2)

    while (prev->next && prev->next->next) {
        // 1. 获取要交换的两个节点
        ListNode* first = prev->next;     // first指向当前要交换的第一个节点
        ListNode* second = prev->next->next; // second指向当前要交换的第二个节点
        
        // 2. 执行交换操作
        first->next = second->next; // 第一个节点的next指向第二个节点的next
                                    // 断开第一个节点与原第二个节点的连接
                                    // 示例：原1->2->3变为1->3
        
        second->next = first;       // 第二个节点的next指向第一个节点
                                    // 建立反向连接
                                    // 示例：原2->3变为2->1
        
        prev->next = second;        // 前驱节点指向新的第一个节点(原第二个节点)
                                    // 完成节点交换
                                    // 示例：dummy->1->2变为dummy->2->1
        
        // 3. 更新前驱指针
        prev = first;               // 将prev移动到交换后的第二个节点位置
                                    // 为下一轮交换做准备
    }

    return dummy.next; // 返回交换后的链表头
}

// 根据整数数组构建链表
ListNode* buildLinkedList(vector<int>& lst) {
    if (lst.empty()) return nullptr; // 空数组返回空链表
    ListNode* head = new ListNode(lst[0]); // 创建头节点
    ListNode* current = head; // 当前节点指针
    
    // 示例执行过程（以数组[1,2,3]为例）：
    // 1. 创建头节点1
    // 2. 创建节点2并连接到1后面
    // 3. 创建节点3并连接到2后面
    
    for (size_t i = 1; i < lst.size(); i++) {
        current->next = new ListNode(lst[i]); // 创建新节点并连接到当前节点
        current = current->next; // 移动当前指针到新节点
    }
    return head;
}

// 打印链表内容
void printLinkedList(ListNode* head) {
    // 示例执行过程（以链表1->2->3为例）：
    // 1. 打印1
    // 2. 打印空格和2
    // 3. 打印空格和3
    // 4. 打印换行
    
    while (head) {
        cout << head->val; // 打印当前节点值
        if (head->next) cout << " "; // 如果不是最后一个节点，打印空格
        head = head->next; // 移动到下一个节点
    }
    cout << endl; // 打印换行
}

int main() {
    int sz;
    cin >> sz; // 读取链表长度

    if (sz == 0) {
        cout << endl; // 空链表直接换行
        return 0;
    }

    vector<int> lst(sz);
    for (int i = 0; i < sz; i++) {
        cin >> lst[i]; // 读取链表元素
    }

    // 示例执行过程（以输入4 1 2 3 4为例）：
    // 1. 构建链表1->2->3->4
    // 2. 交换相邻节点得到2->1->4->3
    // 3. 打印结果"2 1 4 3"
    
    ListNode* head = buildLinkedList(lst); // 构建链表
    head = swapPairs(head); // 交换相邻节点
    printLinkedList(head); // 打印结果

    return 0;
}
