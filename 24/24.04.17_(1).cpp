#include<bits/stdc++.h>

using namespace std;

typedef long long LL;



int main (){
    int n; cin >> n;
    vector<string> s;
    for(int i = 0; i < n; i ++)
    {
               string ch; cin >> ch;
               s.push_back(ch);
        int m = s.size();
        while(s.size() >= 3 && (s[m - 1] == s[m - 2] && s[m - 2] == s[m - 3]))//重复判断是否存在三消
        {
            for(int j = 0; j < 3; j ++)
                s.pop_back();
            m = s.size();
        }
    }
    int m = s.size();
    if(!m)
            cout << 0 << "\n";
    else
    {
            for(int i = 0; i < m; i ++)
                    cout << s[i] << " \n"[i == m - 1];
    }
    
    return 0;
}
