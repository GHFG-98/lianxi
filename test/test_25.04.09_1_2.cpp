// 错误1: 头文件包含方式错误，标准库应使用<>而不是""
#include <iostream>
#include <string>
#include <algorithm>
#include <vector>
#include <unordered_map>
using namespace std;

// 错误2: 全局变量初始化值应该为0，与参考代码保持一致
int longest = 0;

// 错误3: unordered_map声明语法错误，正确语法应为：
// unordered_map<key_type, value_type>
vector<string> res;  // 存储结果的向量
unordered_map<string, vector<string>> edge;  // 存储图的邻接表

// 错误4: dfs函数声明和实现有问题
// 1) 参数类型错误：应该传入string而不是vector指针
// 2) 缺少返回值类型void
// 3) 函数体的花括号位置不正确
void dfs(const string &u, int depth)
{
    if(depth > longest)
    {
        longest = depth;
        res.clear();  // 清空之前的结果
        res.push_back(u);
    }
    else if(depth == longest)
    {
        res.push_back(u);
    }
    
    // 遍历所有子节点
    if(edge.find(u) != edge.end())
    {
        for(auto &v : edge[u])
        {
            dfs(v, depth + 1);
        }
    }
}

int main()
{   
    // 错误5: 输入处理错误
    // 1) cin>>"" 语法错误
    // 2) 需要先读取节点数量n
    int n;
    cin >> n;
    
    // 读取边的信息
    for(int i = 0; i < n; i++)
    {
        string cur, pre;
        cin >> cur >> pre;
        if(pre == "NA")
        {
            res.push_back(cur);  // 根节点
        }
        else
        {
            edge[pre].push_back(cur);
        }
    }

    // 错误6: sort函数使用了错误的方法名
    // 1) begain() 应该是 begin()
    // 2) last() 应该是 end()
    sort(res.begin(), res.end());

    // 错误7: 输出格式不正确，需要空格分隔
    for(int i = 0; i < res.size(); i++)
    {
        if(i > 0) cout << " ";
        cout << res[i];
    }
    cout << "\n";
    return 0;
}