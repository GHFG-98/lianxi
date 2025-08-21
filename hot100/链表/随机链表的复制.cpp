// 链表节点结构体定义
struct Node {
    int val;        // 节点存储的整数值
    Node *next;     // 指向下一个节点的指针
    Node *random;   // 指向随机节点的指针
    Node(int x) : val(x), next(nullptr), random(nullptr) {} // 构造函数，初始化节点值和指针
};

// 复制带有随机指针的链表
Node* copyRandomList(Node* head) {
    if (!head) return nullptr; // 空链表直接返回
    Node* cur = head;

    // 示例执行过程（以链表1->2->3，random指针1->3, 2->1, 3->2为例）：
    // 1. 初始链表：1(->3)->2(->1)->3(->2)
    // 2. 第一步：复制节点
    //    - 创建1'插入1后面：1->1'->2->2'->3->3'
    // 3. 第二步：复制random指针
    //    - 1'的random指向1的random的next(3')
    //    - 2'的random指向2的random的next(1')
    //    - 3'的random指向3的random的next(2')
    // 4. 第三步：拆分链表
    //    - 原链表：1->2->3
    //    - 新链表：1'->2'->3'

    // 第一步：复制节点并插入原节点后面
    while (cur) {
        Node* copy = new Node(cur->val); // 创建新节点
        copy->next = cur->next;         // 新节点指向原节点的next
        cur->next = copy;               // 原节点指向新节点
        cur = copy->next;               // 移动到下一个原节点
    }

    // 第二步：复制random指针
    cur = head;
    while (cur) {
        if (cur->random)
            cur->next->random = cur->random->next; // 新节点的random指向原节点random的next
        cur = cur->next->next; // 跳过新节点，处理下一个原节点
    }

    // 第三步：拆分链表
    Node* oldCur = head, *newHead = head->next, *newCur = newHead;
    while (oldCur) {
        oldCur->next = oldCur->next->next; // 恢复原链表的next指针
        newCur->next = newCur->next ? newCur->next->next : nullptr; // 设置新链表的next指针
        oldCur = oldCur->next;    // 移动到原链表的下一个节点
        newCur = newCur->next;    // 移动到新链表的下一个节点
    }

    return newHead; // 返回新链表的头节点
}

int main() {
    // 读取输入构建链表
    int n;
    cin >> n; // 节点数量
    vector<Node*> nodes(n); // 存储节点指针
    vector<int> randomIdx(n); // 存储random指针索引

    // 示例输入（n=3）：
    // 3
    // 1 2
    // 2 0
    // 3 1
    // 表示：
    // 节点0(值1)的random指向节点2
    // 节点1(值2)的random指向节点0
    // 节点2(值3)的random指向节点1

    for (int i = 0; i < n; i++) {
        int val, r;
        cin >> val >> r; // 读取节点值和random指针索引
        nodes[i] = new Node(val); // 创建新节点
        randomIdx[i] = r; // 存储random指针索引
    }

    // 设置next和random指针
    for (int i = 0; i < n; i++) {
        if (i < n - 1) nodes[i]->next = nodes[i + 1]; // 设置next指针
        nodes[i]->random = randomIdx[i] == -1 ? nullptr : nodes[randomIdx[i]]; // 设置random指针
    }

    // 复制链表
    Node* res = copyRandomList(n > 0 ? nodes[0] : nullptr);

    // 输出新链表节点值与random索引
    Node* cur = res;
    while (cur) {
        int random_index = -1;
        if (cur->random) {
            random_index = 0;
            Node* tmp = res;
            while (tmp && tmp != cur->random) {
                tmp = tmp->next;
                random_index++;
            }
        }
        cout << cur->val << " " << random_index << endl;
        cur = cur->next;
    }

    return 0;
}