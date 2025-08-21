#include <algorithm>
#include<bits/stdc++.h>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

class solution{
public:
    /**
     * @brief 将字母异位词分组
     * @param cizu 输入的字符串数组
     * @return 分组后的二维字符串数组，每组包含字母相同的单词
     * @details 算法步骤：
     * 1. 创建哈希表，键为排序后的字符串，值为原始字符串列表
     * 2. 对每个单词的字符进行排序，生成标准化键
     * 3. 将原始单词存入对应键的列表中
     * 4. 将哈希表的值转换为结果二维数组
     */
    vector<vector<string>> chuli(vector<string> & cizu){
        // 哈希表存储结构：{"排序后字符串": ["原始字符串1", "原始字符串2"...]}
        unordered_map<string, vector<string>> graph;
        
        // 遍历处理每个单词
        // 示例输入: ["eat","tea","tan","ate","nat","bat"]
        for(auto x:cizu)
        {
            // 复制当前单词用于排序处理
            // 示例1: x = "eat", key = "eat"
            // 示例2: x = "tea", key = "tea"
            string key=x;
            
            // 标准化处理：将单词字母排序
            // 示例1: "eat" → "aet"
            // 示例2: "tea" → "aet"
            // 示例3: "tan" → "ant"
            sort(key.begin(),key.end());
            
            // 将原始单词存入对应分组
            // 处理后graph内容示例:
            // {
            //   "aet": ["eat","tea","ate"],
            //   "ant": ["tan","nat"],
            //   "abt": ["bat"]
            // }
            graph[key].push_back(x);   
        }
        
        // 准备最终结果容器
        // 最终结果示例:
        // [
        //   ["eat","tea","ate"],
        //   ["tan","nat"],
        //   ["bat"]
        // ]
        vector<vector<string>> res;
        
        // 遍历哈希表，转换格式
        for(auto &s:graph)
        {
            // 将每个分组添加到结果中
            res.push_back(s.second);
        }

        // 返回最终分组结果
        // 例如：[ ["ate","eat","tea"], ["bat"], ["nat","tan"] ]
        return res;
    }
};

int main()
{
    // 读取输入单词数量
    int n;
    cin>>n;
    
    string danci;
    vector<string> cizu;
    
    // 读取所有单词输入
    for(int i=0;i<n;i++)
    {
        cin>>danci;
        cizu.push_back(danci);
    }

    // 创建解决方案实例并处理输入
    solution s1;
    auto res=s1.chuli(cizu);
    
    // 格式化输出结果
    for(auto &ss:res)
    {   
        // 使用索引控制空格输出
        for(int i=0; i<ss.size(); i++)
        {
            // 非第一个单词前加空格
            if(i>0) cout<<" ";
            cout<<ss[i];
        }
        cout<<endl;
    }

    return 0;
}


