#include<bits/stdc++.h>
using namespace std;
struct node{
    int val;
    node* next;//是这么写吗？应该创立什么？
    node(int x):val(x),next(nullptr){}
};


int main()
{
    int n;
    cin>>n;
    vector<int> arr(n,0);
    for(int i=0;i<n;i++)
    {  int x;
        cin>>x;
       arr[i]=x;
    }
    

    node* head=new node(0);
    node* cur=head;
    
    for(int i=0;i<n;i++)
    {
       cur->next=new node(arr[i]);
        cur=cur->next;
    }
    node* prt=head->next;
    while(prt)
    {
        cout<<prt->val<<endl;
        prt=prt->next;
    }
    return 0;
}