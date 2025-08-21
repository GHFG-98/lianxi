#include<bits/stdc++.h>
#include <unordered_set>
#include <vector>
using namespace std;
class solution{
public:
  int jiancha(vector<int> & shuzu){
    unordered_set<int> graph(shuzu.begin(),shuzu.end());
    int zuichangxuliechangdu=0;
    for(auto x:shuzu)//没想好逻辑
    {
        if (shuzu.find(x-1)==shuzu.end()) {
         int cur=x;
         int xuliechangdu=1;
        
        while (shuzu.find(cur+1)!=shuzu.end()) {//不会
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


