#include <iostream>
#include <unordered_map>
#include <string>
#include <vector>
#include <climits>

using namespace std;
vector<char>shortestpath;

vector<bool>visited;

int total_time=0;
int minitime=INT_MAX;
unordered_map<char, unordered_map<char,int>> graph;
char start_station,end_station;

void dfs(char cur,vector<char> &path,int total_time)
{
  if(total_time>=minitime) return;
  if(cur==end_station)
  {
    if (total_time<minitime) 
    {
      minitime=total_time;
      shortestpath=path;
    }
    return;
  }
  for(const auto&[next,time]:graph[cur])
  {
    if(!visited[next])
    {
      visited[next]=true;
      path.push_back(next);
      dfs(next,path,total_time+time);
      path.pop_back();
      visited[next]=false;
    }
  }
   
}

int main()
{
    int N;
    cin >> N;
    // 读取起始站和终点站
    cin >> start_station >> end_station;
    
    // 初始化visited数组，大小设为128以覆盖所有ASCII字符
    visited.resize(128, false);
    visited[start_station] = true;
    
    string ss;
    while(1)
    {   
        string u_str;
        cin >> u_str;  // 读取起始站点或结束标志
        if (u_str == "0000") break;
        
        char u = u_str[0];
        char v;
        int t;
        cin >> v >> t;  // 读取终点站和乘坐时间
        
        // 因为地铁线路是双向的，所以添加两个方向的边
        graph[u][v] = t;
        graph[v][u] = t;
    }
    
    vector<char> path = {start_station};
    dfs(start_station, path, 0);
    
    // 输出最短路径
    for(size_t i = 0; i < shortestpath.size(); i++)
    {
        cout << shortestpath[i];
        if(i != shortestpath.size()-1) cout << " ";
    }
    cout << endl;
    return 0;
}