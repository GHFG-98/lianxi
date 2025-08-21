#include<bits/stdc++.h>
#include <unordered_set>
#include <vector>
using namespace std;
class solution{
public:
  int jiancha(vector<int> & shuzu){
    unordered_set<int> graph(shuzu.begin(),shuzu.end());
    int zuichangxuliechangdu=0;
    for(int i=0; i<shuzu.size(); i++) // 改为索引i形式
    {
        int x = shuzu[i]; // 通过索引获取元素值
        if (graph.find(x-1)==graph.end()) {
         int cur=x;
         int xuliechangdu=1;
        
        while (graph.find(cur+1)!=graph.end()) {
        cur++;
        xuliechangdu++;
        
        }
        
        zuichangxuliechangdu=max(xuliechangdu,zuichangxuliechangdu);}
    }
    return zuichangxuliechangdu;
  }
};
int main()
{

   int n;
    cin>>n;
    vector<int> shuzu;
    int num;
 for(int i=0;i<n;i++)
    {
        cin>>num;
        shuzu.push_back(num);
    }
    solution s1;
    cout<<s1.jiancha(shuzu)<<endl;

 return 0;
}


