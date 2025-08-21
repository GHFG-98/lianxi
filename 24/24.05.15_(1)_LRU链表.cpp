
#include <iostream>


using namespace std;

// 定义链表节点结构体
struct node{
    int val;        // 节点存储的值
    struct node * next;  // 指向下一个节点的指针，用于向后遍历
    struct node * pre;   // 指向前一个节点的指针，用于向前遍历
};

// LRU缓存的主要实现函数
// n: 缓存的最大容量
// k: 操作的总次数
int solu4(){
    int n, k;
    cin>> n>>k;

    // 创建双向链表的头尾哨兵节点
    // 使用哨兵节点可以简化边界情况的处理
    struct node* head = new(struct node);  // 头哨兵节点
    struct node* back = new(struct node);  // 尾哨兵节点
    head->next = back;  // 初始时头节点指向尾节点
    back->pre = head;   // 初始时尾节点指向头节点

    int len= 0;     // 当前链表中的节点数量
    char c;         // 操作类型：'A'-添加，'Q'-查询，'D'-删除
    int val;        // 操作的目标值
   
    // 处理k次操作
    while(k--){
        cin>>c>>val;

        // 添加操作：将值添加到缓存中
        if(c  == 'A') {
            bool a = false;  // 标记是否找到相同值的节点
            struct node *tmp = head->next;  // 从第一个实际节点开始查找
            
            // 遍历链表查找是否存在相同值的节点
            while (tmp != back) {
                if (val == tmp->val) {  // 找到相同值的节点
                    // LRU特性：将找到的节点移动到链表头部
                    // 1. 从原位置删除节点
                    tmp->pre->next = tmp->next;
                    tmp->next->pre = tmp->pre;
                    // 2. 将节点插入到头部
                    tmp->next = head->next;
                    head->next->pre = tmp;
                    tmp->pre = head;
                    head->next = tmp;
                    a = true;
                    break;
                }
                tmp = tmp->next;
            }
            
            // 如果没有找到相同值的节点
            if(!a){
                // 创建新节点并插入到链表头部
                struct node *cur = new(struct node);
                cur->val = val;
                cur->next = head->next;
                head->next->pre = cur;
                cur->pre = head;
                head->next = cur;

                len++;  // 更新链表长度
                
                // 如果超过最大容量，删除最久未使用的节点（链表尾部的节点）
                if(len>n){
                    struct node *tmp = back->pre;
                    back->pre = tmp->pre;
                    back->pre->next = back;
                    free(tmp);  // 释放被删除节点的内存
                    len--;      // 更新链表长度
                }
            }
        }
        // 查询操作：查找值并将其移动到头部（LRU特性）
        else if(c  == 'Q') {
            struct node *tmp = head->next;
            while (tmp != back) {
                if (val == tmp->val) {  // 找到目标值
                    // 将节点移动到链表头部
                    tmp->pre->next = tmp->next;
                    tmp->next->pre = tmp->pre;
                    tmp->next = head->next;
                    head->next->pre = tmp;
                    tmp->pre = head;
                    head->next = tmp;
                    break;
                }
                tmp = tmp->next;
            }
        }
        // 删除操作：从缓存中删除指定值的节点
        else if(c  == 'D') {
            struct node *dtmp = head->next;
            while (dtmp != back) {
                if (val == dtmp->val) {  // 找到要删除的节点
                    // 从链表中删除节点
                    dtmp->pre->next = dtmp->next;
                    dtmp->next->pre = dtmp->pre;
                    free(dtmp);  // 释放节点内存
                    len--;       // 更新链表长度
                    break;
                }
                dtmp = dtmp->next;
            }
        }
    }

    // 输出当前缓存中的所有值（从最近使用到最久未使用）
    // 从链表头部开始遍历输出缓存内容
    struct node* tmp = head->next;  // 临时指针指向第一个实际节点
    
    // 遍历输出直到倒数第二个节点(back->pre是最后一个实际节点)
    while(tmp != back->pre){
        cout << tmp->val << ' ';  // 输出当前节点值并加空格
        tmp = tmp->next;          // 移动到下一个节点
    }
    
    // 单独输出最后一个节点的值(不加空格)
    cout << tmp->val;
    
    return 0;  // 程序正常结束
}

int main(){
    return solu4();
}
