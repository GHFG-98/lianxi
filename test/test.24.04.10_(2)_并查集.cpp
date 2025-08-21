#include <algorithm>
#include <bits/stdc++.h>
#include <sstream>
#include <vector>
using namespace std;
vector<int> fa;
int find (int x)
{
    return x==fa[x]? x: fa[x]=find(fa[x]);
}

int main()
{
    int N;
    cin>>N;
    cout<<N;
    cin.ignore();
    fa.resize(N+1); 
   //vector<vector<int>> matrix(N,vector<int>(N,0));
   vector<vector<int>> matrix(N,vector<int>());
    vector<int> ans(N,0);
    for (int i = 0; i <= N; ++i) {
        fa[i] = i;         // 初始时每个节点的父节点是自己
    }
    for(int i=0;i<N;i++)
    {
        string hang;
        getline(cin,hang);//又迷糊了，逗号与空格？
        stringstream ss(hang);
        int num;
        while (ss >> num) {
            matrix[i].push_back(num);
        }
        for(int j = 0; j <= N; ++j)
        {   
            
           // ss>>matrix[i][j];
            if(matrix[i][j]!=0)
            {
                int fax=find(i);
                int fay=find(j);
                if (fax!=fay)
                {
                    fa[fax]=fay;
                }
            }

        }
    }

    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            if(matrix[i][j]&&find(i)==find(j))
            {ans[find(i)]+=matrix[i][j];
            matrix[i][j] = 0;  // 清零已经计算过的相似度，防止重复计算
            matrix[j][i] = 0;
            }
            }
            cout << ans[i] <<endl;
        }
    

    sort(ans.begin(),ans.end());
    for (int i = N-1; i > -1; --i) {  // 从大到小输出每个类别的相似度之和
        if(ans[i] == 0) break;  // 遇到-1说明后面都是无效值，停止输出
        cout << ans[i] << " ";  // 输出相似度之和
    }

    return 0;


}