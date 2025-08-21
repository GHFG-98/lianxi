#include<bits/stdc++.h>
using namespace std;
struct node
{
    int val;
    struct node* next;
    struct node* pre;
};
int main()
{
    int total_page,caozuoshu;
    cin>>total_page>>caozuoshu;
    node* head=new node;
    node* back=new node; 
    head->next=back;
    back->pre=head;
    int len=0;
    char op;
    int number;
    for(int i=0;i<caozuoshu;i++)
    {  
        
        cin>>op>>number;
        if(op=='A')
        {  
            struct node* tmp=head->next;
            bool a=false;
            while(tmp!=back)
            {
                if (tmp->val==number) {
                    //node* cur=new node;
                    tmp->next->pre= tmp->pre;
                    tmp->pre->next= tmp->next;
                    tmp->next=head->next;
                    head->next->pre=tmp;
                    tmp->pre=head;
                    head->next=tmp;
                    a=true;
                    break;
                }
                tmp=tmp->next;
            }
                if (!a) 
                {
                    node* cur=new node;
                    cur->val=number;
                    cur->next=head->next;
                    head->next->pre=cur;
                    cur->pre=head;
                    head->next=cur;
                    len++;
                }
                if(len>total_page)
                {
                    
                    struct node* qfree=back->pre;
                    back->pre=qfree->pre;
                    back->pre->next= qfree->next;
                    delete qfree;
                    len--;
                }

                tmp=tmp->next;
            
        }
        else if(op=='Q')
        {
            
            struct node* tmp=head->next;
            while(tmp!=back)
            {
                if (tmp->val==number) {
                    //node* cur=new node;
                    tmp->next->pre= tmp->pre;
                    tmp->pre->next= tmp->next;
                    tmp->next=head->next;
                    head->next->pre=tmp;
                    tmp->pre=head;
                    head->next=tmp;
                    break;
                }
                tmp=tmp->next;
            }
        }
        else if(op=='D')
        {
            node* todelete=new node;
            todelete=head->next;
            while(todelete!=back)
            {
                if (todelete->val==number) {
                    //node* cur=new node;
                    todelete->next->pre= todelete->pre;
                    todelete->pre->next= todelete->next;
                    delete todelete;
                    len--;
                    break;
                    
                }
                todelete=todelete->next;
            }
        }

    }
    
    struct node* tmp = head->next;  // 临时指针指向第一个实际节点
    while(tmp != back->pre)
    {
        cout<<tmp->val<<' ';
        tmp = tmp->next; 
    }
     cout << tmp->val;
     return 0;
}