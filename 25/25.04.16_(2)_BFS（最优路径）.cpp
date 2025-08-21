// 地铁线路最短换乘路径查找
#include <bits/stdc++.h>                         // 包含所有常用C++标准库头文件
using namespace std;                             // 使用标准命名空间

// 定义站点结构体，包含线路号、站点位置和换乘次数
struct S{ 
    int l;  // 线路号
    int p;  // 站点在该线路中的位置
    int t;  // 到达该站点的换乘次数
}; 

int main(){
    ios::sync_with_stdio(false);                 // 关闭C++和C的流同步，加快输入输出速度
    cin.tie(nullptr);                            // 解除cin和cout的绑定，加快输入输出速度
    
    // 读取地铁线路数量
    int N; cin>>N; cin.ignore();                 // 读取地铁线路数N，并忽略换行符
    
    // 存储所有地铁线路信息，L[i]表示第i条线路包含的所有站点
    vector<vector<string>> L(N);                 // L[i]表示第i条线路包含的所有站点名（字符串），共N条线路
    for(int i=0;i<N;i++){                        // 遍历每一条线路
        string ln; getline(cin,ln);              // 读取一整行地铁线路信息到ln
        istringstream ss(ln);                    // 用ln初始化字符串输入流，方便逐个读取站点名
        string st;
        while(ss>>st) L[i].push_back(st);        // 按空格分割，将每个站点名加入第i条线路
    }
    
    // 读取起点站和终点站
    string A,B; cin>>A>>B;                       // 读取起点站A和终点站B
    
    // 建立站点到线路位置的映射，M[站点名]存储该站点在所有线路中的{线路号,位置}对
    unordered_map<string,vector<pair<int,int>>> M; // M[站点名]存储该站点在所有线路中的{线路号,位置}对
    for(int i=0;i<N;i++)                           // 遍历每一条线路
        for(int j=0;j<(int)L[i].size();j++)        // 遍历该线路的每一个站点
            M[L[i][j]].push_back({i,j});           // 将该站点在第i条线路第j个位置的信息加入映射
    
    // 检查起点和终点是否存在
    if(!M.count(A)||!M.count(B)){                  // 如果起点或终点不存在于所有线路中
        cout<<"NA"; return 0;                      // 输出NA并结束程序
    }
    
    const int INF = 1e9;                           // 定义一个很大的数，表示无穷大
    // D[i][j]表示到达第i条线路第j个站点的最小换乘次数
    vector<vector<int>> D(N);                      // D[i][j]表示到达第i条线路第j个站点的最小换乘次数
    // P[i][j]记录最短路径的前驱节点，用于路径回溯
    vector<vector<pair<int,int>>> P(N);            // P[i][j]记录到达第i条线路第j个站点的前驱节点（用于路径回溯）
    for(int i=0;i<N;i++){                          // 遍历每一条线路
        D[i].assign(L[i].size(),INF);              // 初始化D[i]，每个站点的最小换乘次数设为INF
        P[i].assign(L[i].size(),{-1,-1});          // 初始化P[i]，每个站点的前驱节点设为{-1,-1}（表示无前驱）
    }
    
    // 使用双端队列进行BFS搜索
    deque<S> dq;                                   // 定义一个双端队列，用于BFS搜索
    // 将起点的所有位置加入队列
    for(auto &pr:M[A]){                            // 遍历起点A在所有线路中的位置
        int l=pr.first, p=pr.second;               // l为线路号，p为该线路中的位置
        D[l][p]=0;                                 // 起点的最小换乘次数为0
        dq.push_back({l,p,0});                     // 将起点加入队列
    }
    
    bool ok=false; int el,ep;                      // ok表示是否找到终点，el和ep记录终点的位置
    while(!dq.empty()){                            // 当队列不为空时循环
        auto c=dq.front(); dq.pop_front();         // 取出队首元素
        // 找到终点，记录位置并退出
        if(L[c.l][c.p]==B){                        // 如果当前站点是终点B
            ok=true; el=c.l; ep=c.p; break;        // 记录终点位置并退出循环
        }
        if(c.t> D[c.l][c.p]) continue;             // 如果当前换乘次数大于已知最优值，跳过
        
        // 同一线路上向前移动
        if(c.p>0 && c.t< D[c.l][c.p-1]){           // 如果可以向前走
            D[c.l][c.p-1]=c.t;                     // 更新前一个站点的最小换乘次数
            P[c.l][c.p-1]={c.l,c.p};               // 记录前一个站点的前驱节点
            dq.push_front({c.l,c.p-1,c.t});         // 将前一个站点加入队列前端
        }
        // 同一线路上向后移动
        if(c.p+1<(int)L[c.l].size() && c.t< D[c.l][c.p+1]){  // 检查是否可以向后移动且路径更优
            D[c.l][c.p+1]=c.t;                     // 更新后一个站点的最小换乘次数
            P[c.l][c.p+1]={c.l,c.p};               // 记录后一个站点的前驱节点
            dq.push_front({c.l,c.p+1,c.t});         // 将后一个站点加入队列前端
        }
        
        // 尝试换乘到其他线路的同名站点
        string cur=L[c.l][c.p];                    // 获取当前站点名称
        for(auto &pr:M[cur]){                      // 遍历该站点在所有线路中的位置
            int nl=pr.first, np=pr.second;        // nl为新线路号，np为新位置
            if(nl==c.l) continue;                  // 如果是同一条线路则跳过
            if(c.t+1< D[nl][np]){                  // 如果换乘后的路径更优
                D[nl][np]=c.t+1;                   // 更新新站点的最小换乘次数
                P[nl][np]={c.l,c.p};               // 记录新站点的前驱节点
                dq.push_back({nl,np,c.t+1});        // 将新站点加入队列后端
            }
        }
    }
    
    // 如果没有找到路径
    if(!ok){                                       // 如果未找到有效路径
        cout<<"NA"; return 0;                      // 输出NA并结束程序
    }
    
    // 从终点回溯到起点，构建路径
    vector<pair<int,int>> path;                   // 存储路径的容器
    for(int l=el,p=ep; l!=-1; ){                  // 从终点开始回溯
        path.push_back({l,p});                     // 将当前站点加入路径
        auto pr=P[l][p];                          // 获取前驱节点
        l=pr.first; p=pr.second;                  // 移动到前驱节点
    }
    reverse(path.begin(),path.end());              // 反转路径，使其从起点到终点
    
    // 提取路径上的关键站点（起点、换乘点和终点）
    vector<string> R;                              // 存储关键站点的容器
    int pl=path[0].first, pp=path[0].second;       // 获取起点位置
    R.push_back(L[pl][pp]);                       // 将起点加入关键站点
    for(int i=1;i<(int)path.size();i++){          // 遍历路径中的每个站点
        int cl=path[i].first, cp=path[i].second;   // 当前站点位置
        if(cl!=pl) R.push_back(L[cl][cp]);        // 如果是换乘点则加入关键站点
        pl=cl; pp=cp;                             // 更新前一个站点位置
    }
    if(R.back()!=B) R.push_back(B);                // 确保终点在关键站点中
    
    // 计算票价：基础票价2元 + 换乘次数
    int tr=(int)R.size()-2;                        // 计算换乘次数（总站点数-2）
    int fare=2+tr;                                 // 计算总票价
    
    // 输出路径和票价
    for(int i=0;i<(int)R.size();i++){             // 遍历关键站点
        cout<<R[i]<<(i+1==(int)R.size()?"":"-");  // 输出站点名称，用"-"连接
    }
    cout<<"\n"<<fare;                             // 输出票价
    return 0;
}

