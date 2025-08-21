#include <bits/stdc++.h>
#include <cstdio>

using namespace std;
int main()
{
    int n;
    cin>>n;
    cin.ignore();
    string log;
    vector<vector<string>> message(n,vector<string>());//迷糊了
    map<int,map<string,int>> graph;
    for (int i=0;i<n;i++)
    {   
        getline(cin, log);

        stringstream ss(log);
        string suiji;
        while(getline(ss, suiji, ','))
        message[i].push_back(suiji);
       
    }
    int m;
    cin>>m;
    map<string,int> graph2;
    cin.ignore();
    string log2;
    vector<vector<string>> factor(n,vector<string>());//迷糊了
    for (int i=0;i<n;i++)
    {   
        getline(cin, log2);

        stringstream ss(log2);
        string suiji2;
        while(getline(ss, suiji2, ','))
        factor[i].push_back(suiji2);
       
    }

    for (int i=0;i<n;i++)
    {   
        int cur =stoi(message[i][3]);
        if (cur>=0&&cur<=100) {
            graph[message[i][1]][message[i][2]]+=cur;
        }
        else {
            graph[message[i][1]][message[i][2]]+=0;
        }
       
    }

    for(int j=0;j<m;j++)
    {
        graph2[factor[j][1]]=stoi(factor[j][1]);
    }

    int num=graph.size();
    int ccc=0;

    for(const auto &mmm: graph)
    {
        int res=0;
        ccc++;
        for(const auto &bbb:mmm.second)
        {
            if (value.count(bbb.first))
            {
                res+=bbb.second*value[bbb.first];
            }
        }
        cout<<graph.first<<',';<<res;
        if (t != num) cout << endl;
    }

    return 0;
  

}