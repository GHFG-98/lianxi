#include <iostream>
#include <cstdlib>
using namespace std;

struct node {
    int val;
    struct node* next;
    struct node* pre;
};

void solve(int N, int K) {
    node* head = new node;
    node* back = new node;
    head->next = back;
    back->pre = head;
    head->pre = nullptr;
    back->next = nullptr;
    int len = 0;

    for(int i = 0; i < K; i++) {
        char caozuo;
        int bianhao;
        cin >> caozuo >> bianhao;

        if(caozuo == 'A') {
            bool found = false;
            node* curr = head->next;
            while(curr != back) {
                if(bianhao == curr->val) {
                    // 移动已存在的节点到头部
                    curr->pre->next = curr->next;
                    curr->next->pre = curr->pre;
                    curr->next = head->next;
                    curr->pre = head;
                    head->next->pre = curr;
                    head->next = curr;
                    found = true;
                    break;
                }
                curr = curr->next;
            }

            if(!found) {
                // 添加新节点到头部
                node* newNode = new node;
                newNode->val = bianhao;
                newNode->next = head->next;
                newNode->pre = head;
                head->next->pre = newNode;
                head->next = newNode;
                len++;

                // 如果超过容量限制，删除最后一个节点
                if(len > N) {
                    node* lastNode = back->pre;
                    lastNode->pre->next = back;
                    back->pre = lastNode->pre;
                    delete lastNode;
                    len--;
                }
            }
        }
        else if(caozuo == 'Q') {
            node* curr = head->next;
            while(curr != back) {
                if(bianhao == curr->val) {
                    // 移动查询的节点到头部
                    curr->pre->next = curr->next;
                    curr->next->pre = curr->pre;
                    curr->next = head->next;
                    curr->pre = head;
                    head->next->pre = curr;
                    head->next = curr;
                    break;
                }
                curr = curr->next;
            }
        }
        else if(caozuo == 'D') {
            node* curr = head->next;
            while(curr != back) {
                if(bianhao == curr->val) {
                    curr->pre->next = curr->next;
                    curr->next->pre = curr->pre;
                    node* temp = curr;
                    curr = curr->next;
                    delete temp;
                    len--;
                } else {
                    curr = curr->next;
                }
            }
        }
    }

    // 所有操作完成后，输出最终结果
    node* curr = head->next;
    if(curr != back) {
        cout << curr->val;
        curr = curr->next;
        while(curr != back) {
            cout << " " << curr->val;
            curr = curr->next;
        }
    }

    // 清理内存
    curr = head->next;
    while(curr != back) {
        node* temp = curr;
        curr = curr->next;
        delete temp;
    }
    delete head;
    delete back;
}

int main() {
    int N = 0, K = 0;
    cin >> N >> K;
    solve(N, K);
    return 0;
}