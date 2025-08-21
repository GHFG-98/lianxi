#include <algorithm>
#include<bits/stdc++.h>
#include <vector>
using namespace std;
int main()
{   int n;
    cin>>n;
    vector<vector<int>> Alin(n),Blin(n);
    int Anum;
    for(int i=0;i<n;i++)
    {   
        for(int j=0;j<n;j++)
     {   
        cin>>Anum;
        if(Anum==1)
        {
            Alin[i].push_back(j+1);
        }
     }
    }

    for(int i=0;i<n;i++)
    {   
      int node;
      int k;
      cin>>node>>k;
      int Bnum;
      for(int j=0;j<k;j++)
     {   
        cin>>Bnum;
        Blin[i].push_back(Bnum);
     }
    }

    for(int i=0;i<n;i++)
    {   
     sort(Alin[i].begin(),Alin[i].end());
     sort(Blin[i].begin(),Blin[i].end());
    }

    bool check=true;

    for(int i=0;i<n;i++)
    {   
       
        cout << "图A: ";
        for(const auto &x : Alin[i]) {
            cout << x << " ";
        }
        cout << endl;
        cout << "图B: ";
        for(const auto &x : Blin[i]) {
            cout << x << " ";
        }
        cout << endl << endl;
     if(Alin[i]!=Blin[i])
     {check=false;}
    }
    
    cout<<(check? "YES":"NO")<<endl;


 return 0;
}