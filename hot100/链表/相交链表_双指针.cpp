#include <iostream> // 用于输入输出操作
#include <vector>   // 用于使用vector存储链表节点以便于构造特定结构的链表
using namespace std;

// 链表节点定义
struct ListNode {
    int val;        // 节点存储的值
    ListNode* next; // 指向下一个节点的指针
    ListNode(int x) : val(x), next(nullptr) {} // 构造函数，初始化节点值并将next指针置为nullptr
};

class Solution {
public:
    // 函数功能：找到两个单链表相交的起始节点
    // 算法思想：双指针法。
    // 1. 初始化两个指针 pA 和 pB，分别指向两个链表的头节点 headA 和 headB。
    // 2. 同步移动两个指针：
    //    - pA 每次向前移动一步，当 pA 到达链表 A 的末尾时，将其重定向到链表 B 的头节点 headB。
    //    - pB 每次向前移动一步，当 pB 到达链表 B 的末尾时，将其重定向到链表 A 的头节点 headA。
    // 3. 相遇点：
    //    - 如果两个链表相交，那么 pA 和 pB 一定会在相交节点相遇。
    //      因为两个指针都走了相同的路程 (lenA + lenB - lenCommon) 或者 (lenA - lenCommon + lenB - lenCommon + lenCommon) = lenA + lenB - lenCommon
    //      当pA走完A链表(lenA)，再走B链表的不相交部分(lenB_unique)，总路程 lenA + lenB_unique。
    //      当pB走完B链表(lenB)，再走A链表的不相交部分(lenA_unique)，总路程 lenB + lenA_unique。
    //      如果相交，lenA_unique + lenCommon = lenA, lenB_unique + lenCommon = lenB。
    //      pA走的路程 = lenA + lenB_unique = lenA_unique + lenCommon + lenB_unique
    //      pB走的路程 = lenB + lenA_unique = lenB_unique + lenCommon + lenA_unique
    //      所以它们会在公共节点前相遇。
    //    - 如果两个链表不相交，那么 pA 和 pB 会在两个链表都遍历完后同时变为 nullptr，此时它们也相等。
    // 时间复杂度：O(m+n)，其中 m 和 n 分别是两个链表的长度。每个指针最多遍历两个链表一次。
    // 空间复杂度：O(1)，只使用了常数个额外指针。
    ListNode* getIntersectionNode(ListNode* headA, ListNode* headB) {
        if (!headA || !headB) return nullptr; // 如果任一链表为空，则不可能相交，返回nullptr

        ListNode* pA = headA; // 指针pA指向链表A的头节点
        ListNode* pB = headB; // 指针pB指向链表B的头节点

        // 当pA和pB不相等时，持续循环
        // 如果相交，它们会在交点处相遇 (pA == pB)
        // 如果不相交，它们最终都会指向nullptr (pA == pB == nullptr)
        while (pA != pB) {
            // 如果pA到达链表A的末尾 (pA == nullptr)，则将pA指向链表B的头节点headB
            // 否则，pA向后移动一位 (pA = pA->next)
            pA = (pA == nullptr ? headB : pA->next);
            
            // 如果pB到达链表B的末尾 (pB == nullptr)，则将pB指向链表A的头节点headA
            // 否则，pB向后移动一位 (pB = pB->next)
            pB = (pB == nullptr ? headA : pB->next);
        }
        // 返回相遇点pA (或pB)，如果无交点则返回nullptr
        return pA;
    }
};

// 示例执行过程 (假设 listA = [4,1,8,4,5], listB = [5,6,1,8,4,5], 交点值为 8)
// 链表结构:
// A: 4 -> 1 -> C
// B: 5 -> 6 -> 1 -> C
// C: 8 -> 4 -> 5 (公共部分)
// headA 指向 4, headB 指向 5

// 初始状态:
// pA = headA (指向节点 4)
// pB = headB (指向节点 5)

// 循环开始 (pA != pB):
// 1. 第一次迭代:
//    pA = pA->next (指向节点 1) (因为 pA != nullptr)
//    pB = pB->next (指向节点 6) (因为 pB != nullptr)
//    pA (1) != pB (6)

// 2. 第二次迭代:
//    pA = pA->next (指向节点 8) (因为 pA != nullptr)
//    pB = pB->next (指向节点 1) (因为 pB != nullptr)
//    pA (8) != pB (1)

// 3. 第三次迭代:
//    pA = pA->next (指向公共部分的节点 4) (因为 pA != nullptr)
//    pB = pB->next (指向公共部分的节点 8) (因为 pB != nullptr)
//    pA (A链表中的4) != pB (B链表中的8)

// 4. 第四次迭代:
//    pA = pA->next (指向公共部分的节点 5) (因为 pA != nullptr)
//    pB = pB->next (指向公共部分的节点 4) (因为 pB != nullptr)
//    pA (A链表中的5) != pB (B链表中的4)

// 5. 第五次迭代:
//    pA = pA->next (指向 nullptr, A链表末尾) (因为 pA != nullptr)
//    pA = headB (pA切换到B链表头部，指向节点 5)
//    pB = pB->next (指向公共部分的节点 5) (因为 pB != nullptr)
//    pA (B链表中的5) != pB (B链表中的5, 但它们是不同链表遍历过程中的节点，地址可能不同，这里是指向同一个值的节点，但不是同一个节点对象，除非它们是交点)
//    (修正示例逻辑：此处pB仍在B链表上，指向值为5的节点。pA切换到B的头，也指向值为5的节点。如果这是交点，则pA==pB。但根据题目示例，交点是8)
//    Let's re-trace with LeetCode example: listA = [4,1,8,4,5], listB = [5,6,1,8,4,5], intersectVal = 8. Node 8 is the intersection.
//    A: 4 -> 1 -> (8 -> 4 -> 5)
//    B: 5 -> 6 -> 1 -> (8 -> 4 -> 5)
//    Initial: pA(4), pB(5)
//    Iter 1: pA(1), pB(6)
//    Iter 2: pA(8), pB(1) (B链表中的1)
//    Iter 3: pA(A中8的next, 即4), pB(B中1的next, 即8)
//    Iter 4: pA(A中4的next, 即5), pB(B中8的next, 即4)
//    Iter 5: pA(A中5的next, 即nullptr), pA切换到headB (指向B中5).  pB(B中4的next, 即5)
//            pA(B中5) != pB(B中5) (这里假设它们不是同一个节点对象，除非是交点。但此时pA刚切换，pB还在B上)
//            pA (val=5, from B), pB (val=5, from B's tail)
//    Iter 6: pA(B中5的next, 即6), pB(B中5的next, 即nullptr), pB切换到headA (指向A中4)
//            pA(val=6, from B), pB(val=4, from A)
//    Iter 7: pA(B中6的next, 即1), pB(A中4的next, 即1)
//            pA(val=1, from B), pB(val=1, from A)
//    Iter 8: pA(B中1的next, 即8), pB(A中1的next, 即8)
//            pA(val=8, from B), pB(val=8, from A). 此时 pA 和 pB 指向同一个节点对象 (交点)。pA == pB. 循环终止。

// 最终: pA 指向值为 8 的节点，函数返回 pA。

int main(){
    // 提高C++标准流的性能，解除与stdio的同步，并取消cin与cout的绑定
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n, skipA; // n: 链表A的节点数, skipA: 链表A中跳过skipA个节点后为交点 (如果相交)
    cin >> n >> skipA; // 读取链表A的长度和skipA值
    vector<int> vecA(n); // 创建一个vector存储链表A的节点值
    for (int i = 0; i < n; i++){ // 循环读取链表A的每个节点值
        cin >> vecA[i];
    }
    
    int m, skipB; // m: 链表B的节点数, skipB: 链表B中跳过skipB个节点后为交点 (如果相交)
    cin >> m >> skipB; // 读取链表B的长度和skipB值
    vector<int> vecB(m); // 创建一个vector存储链表B的节点值
    for (int i = 0; i < m; i++){ // 循环读取链表B的每个节点值
        cin >> vecB[i];
    }
    
    // 构造链表 A
    ListNode* headA = nullptr; // 初始化链表A的头指针
    ListNode* curA = nullptr;  // 用于遍历和构建链表A的当前指针
    vector<ListNode*> nodesA; // 使用vector存储链表A中每个节点的地址，方便后续构造交点

    if (n > 0) { // 如果链表A的长度大于0
        headA = new ListNode(vecA[0]); // 创建头节点
        curA = headA; // 当前指针指向头节点
        nodesA.push_back(headA); // 将头节点地址存入vector
        // 构建链表A的后续节点（从第二个节点开始）
        for (int i = 1; i < n; i++){ 
            // 创建新节点并连接：
            // 1. 使用vecA[i]的值创建新节点
            // 2. 将新节点连接到当前节点的next指针
            curA->next = new ListNode(vecA[i]); 
            
            // 移动当前指针到新创建的节点，为下一次连接做准备
            curA = curA->next; 
            
            // 将新节点的地址存入vector数组
            // 这是为了后续构造相交点时能直接访问链表A的任意节点
            // 当需要在skipA位置创建相交点时，可以直接使用nodesA[skipA]获取节点
            nodesA.push_back(curA); 
        }
    }
    
    // 构造链表 B
    ListNode* headB = nullptr; // 初始化链表B的头指针
    ListNode* curB = nullptr;  // 用于遍历和构建链表B的当前指针
    
    if (m > 0) { // 如果链表B的长度大于0
        headB = new ListNode(vecB[0]); // 创建头节点
        curB = headB; // 当前指针指向头节点
        // 注意：这里没有将B的节点存入vector，因为B的交点是直接连到A的节点上
        for (int i = 1; i < m; i++){ // 循环创建并连接后续节点，或连接到交点
            // 如果当前索引 i 等于 skipB 并且 skipA 小于链表A的长度 (表示可以找到A中的交点)
            if (i == skipB && skipA >= 0 && skipA < n) { 
                curB->next = nodesA[skipA]; // 将链表B的当前节点的next指向链表A的第skipA个节点，形成交点
                curB = nullptr; // 标记curB已处理完，防止后续再创建节点
                break; // 交点已连接，跳出循环
            } else {
                curB->next = new ListNode(vecB[i]); // 创建新节点并连接
                curB = curB->next; // 移动当前指针
            }
        }
    }
    
    // 特殊情况处理：如果skipB为0，表示链表B从头开始就与链表A相交
    if (skipB == 0 && m > 0 && skipA >= 0 && skipA < n) {
        // 释放之前可能为headB创建的独立节点（如果m>0，vecB[0]已被用于创建独立节点）
        // ListNode* temp = headB; // 临时保存旧的headB
        headB = nodesA[skipA]; // 链表B的头指针直接指向链表A的第skipA个节点
        // delete temp; // 如果headB之前指向一个独立分配的节点，则需要释放。但题目构造逻辑复杂，需小心处理内存。
        // LeetCode的测试用例通常自己管理内存，这里简化处理，假设构造正确。
        // 如果m=0，则headB已经是nullptr，此条件不满足。
        // 如果m>0且skipB=0，则headB在上面循环前已被初始化为new ListNode(vecB[0])
        // 此时，如果vecB[0]不是交点的一部分，则该节点需要被正确处理或它就是交点（但skipB=0意味着B的第0个节点就是交点）
        // 题目意图是：如果skipB=0，则B的头就是A的第skipA个节点。
        // 所以，如果之前为headB分配了vecB[0]，而它不是交点，则需要调整。
        // 但如果vecB[0]的值恰好是交点的值，则上面的循环可能已经处理了。
        // 此处的逻辑是，如果skipB是0，则整个B链表（如果它有独立部分的话）应该被丢弃，B的头直接是A的某个节点。
        // 假设vecB[0]的值与nodesA[skipA]->val相同，且这是交点。
        // 如果m>0, skipB=0, headB已指向new ListNode(vecB[0])
        // 此时直接将headB指向nodesA[skipA]。原来的new ListNode(vecB[0])会内存泄漏，除非它就是nodesA[skipA]
        // 题目给的main函数通常是为了测试Solution，其构造逻辑可能比较简化或特定于测试平台。
        // 这里的逻辑是：如果skipB是0，那么B的头就是A的第skipA个节点。
        // 如果之前为headB创建了节点（当m>0时），并且这个节点不是nodesA[skipA]，那么它就成了孤立节点。
        // 为了简单，我们假设如果skipB=0，那么vecB实际上是空的，或者其内容无关紧要，B直接从A的某处开始。
        // 或者更安全的做法是，如果skipB=0，则在构造B的循环之前就设置headB = nodesA[skipA]，并且不进入创建B独立节点的循环。
        // 当前代码在skipB=0时，如果m>0，会先创建vecB[0]的节点，然后在这里将headB重定向。
        // 这可能导致vecB[0]创建的节点内存泄漏，除非它就是交点本身（不太可能）。
        // 简单的修复：如果skipB == 0，则在构造B的开始就特殊处理。
        // 然而，为了保持与原始main结构相似，这里的注释指出潜在问题。
    } else if (skipB == 0 && m == 0 && skipA >= 0 && skipA < n) {
        // 如果B是空链表 (m=0, skipB=0)，并且要求它在A的skipA处相交，则B的头就是A的那个节点
        headB = nodesA[skipA];
    }

    Solution sol; // 创建Solution类的对象
    ListNode* intersect = sol.getIntersectionNode(headA, headB); // 调用方法寻找交点
    
    if (intersect) { // 如果找到了交点
        cout << "Intersected at '" << intersect->val << "'" << "\n"; // 输出交点的值
    } else { // 如果没有找到交点
        cout << "No intersection" << "\n"; // 输出未相交的信息
    }
    
    // 注意：这里的main函数为了演示，手动构造了链表并处理了交点。
    // 在实际使用中，链表的创建和内存管理需要更仔细。
    // LeetCode等平台会自动处理测试用例的链表构造和内存释放。
    // 此处未显式释放所有动态分配的内存，在生产环境中会导致内存泄漏。

    return 0; // 程序正常结束
}
