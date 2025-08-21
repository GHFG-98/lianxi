// 链表节点结构体定义
struct ListNode {
    int val;        // 节点存储的整数值
    ListNode *next; // 指向下一个节点的指针
    ListNode(int x): val(x), next(nullptr) {} // 构造函数，初始化节点值和next指针为空
};

// 以k个节点为一组反转链表
ListNode* reverseKGroup(ListNode* head, int k) {
    // 创建虚拟头节点简化操作
    ListNode* dummy = new ListNode(0);
    dummy->next = head;
    ListNode* prev = dummy; // prev指向当前组的前驱节点

    // 示例执行过程（以链表1->2->3->4->5，k=2为例）：
    // 1. 初始状态：dummy->1->2->3->4->5
    // 2. 第一组反转：
    //    - 找到tail=2
    //    - 反转1<->2，得到dummy->2->1->3->4->5
    //    - prev移动到1
    // 3. 第二组反转：
    //    - 找到tail=4
    //    - 反转3<->4，得到dummy->2->1->4->3->5
    //    - prev移动到3
    // 4. 最后一组不足k个，不反转
    
    while(true){
        // 检查剩余节点是否足够k个
        ListNode* tail = prev;
        for(int i=0; i<k; i++){
            tail = tail->next;
            if(!tail) return dummy->next; // 不足k个直接返回
        }
        
        // 记录下一组的起始节点
        ListNode* nextGroup = tail->next;
        
        // 反转当前组
        ListNode* pre = nextGroup; // pre初始指向下一组的第一个节点
        ListNode* cur = prev->next; // cur指向当前组的第一个节点
        while(cur != nextGroup){
            ListNode* tmp = cur->next; // 保存下一个节点
            cur->next = pre; // 反转当前节点的next指针
            pre = cur;       // pre前移
            cur = tmp;       // cur后移
        }
        
        // 连接前驱节点
        ListNode* tmp = prev->next; // 保存原组的第一个节点
        prev->next = tail; // 前驱节点指向反转后的新头节点
        prev = tmp;        // 更新prev为原组的第一个节点（反转后的最后一个节点）
    }
}

int main(){
    // 读取输入值构建链表
    string line;
    getline(cin, line);
    stringstream ss(line);
    vector<int> vals;
    int num;
    while(ss >> num) vals.push_back(num);

    // 读取k值
    int k;
    cin >> k;

    // 构建链表
    ListNode dummy(0), *cur = &dummy;
    for(int v : vals){
        cur->next = new ListNode(v);
        cur = cur->next;
    }

    // 执行分组反转
    ListNode* res = reverseKGroup(dummy.next, k);

    // 输出结果
    vector<int> ans;
    while(res){
        ans.push_back(res->val);
        res = res->next;
    }
    for(int i = 0; i < ans.size(); i++){
        if(i) cout << " ";
        cout << ans[i];
    }
    cout << endl;

    return 0;
}

