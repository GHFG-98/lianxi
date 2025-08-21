#include<bits/stdc++.h>
#include <iostream>
#include <unordered_map>
#include <vector>
using namespace std;
class solution{
public:/这里忘了
    vector<int> twosum(vector<int> & shuzu,int target)
    {
        unordered_map<int, int> chazhao;
        for (int i=0; i<(int)shuzu.size(); i++) {//出问题了
            int complemet=target-shuzu[i];
            if(chazhao.find(complemet)!=chazhao.end())
            {
                return {chazhao[complemet],i};
            }
            chazhao[shuzu[i]]=i;
        }
        return {};
    }

};
int main()
{
   int n,target;
    cin>>n>>target;
    vector<int> shuzu;
    int num;
 for(int i=0;i<n;i++)
    {  
         cin>>num;
        shuzu.push_back(num);
    }

    solution s1;//一开始不会
    vector<int> result=s1.twosum(shuzu,target);
    cout<<result[0]<<" "<<result[1];

 return 0;
}


