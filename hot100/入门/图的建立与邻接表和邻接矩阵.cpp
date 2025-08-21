/*
 * 文件说明：本程序实现了图的两种表示方法（邻接矩阵和邻接表）的转换和比较
 * 主要功能：
 * 1. 从邻接矩阵输入构建图A的邻接表
 * 2. 直接输入图B的邻接表
 * 3. 比较两个图的邻接表是否相同
 */

#include <iostream>
#include <vector>  // 使用vector实现可变长数组
#include <algorithm>  // 使用sort函数
using namespace std;

int main() {
    // n表示图中顶点的数量，从输入读取
    int n;
    cin >> n;
    
    // 创建两个邻接表，使用vector<vector<int>>表示
    // 下标0不使用，所以大小设为n+1
    // adjA存储从邻接矩阵转换而来的图
    // adjB存储直接以邻接表形式输入的图
    vector<vector<int>> adjA(n + 1), adjB(n + 1);
    
    // 读取并转换图A的邻接矩阵
    // 外层循环遍历每个顶点i
    for (int i = 1; i <= n; i++) {
        // 内层循环遍历顶点i到其他顶点j的边
        for (int j = 1; j <= n; j++) {
            int val;
            cin >> val;  // 读取邻接矩阵中的值
            // 如果val为1，表示顶点i和j之间有边
            // 将j添加到顶点i的邻接表中
            if (val == 1) adjA[i].push_back(j);
        }
    }
    
    // 读取图B的邻接表
    // 对于每个顶点，先读取顶点编号和它的邻接点数量
    for (int i = 0; i < n; i++) {
        int node;  // 当前顶点的编号
        int k;     // 当前顶点的邻接点数量
        cin >> node >> k;
        // 预分配空间，提高效率
        adjB[node].resize(k);
        // 读取该顶点的所有邻接点
        for (int j = 0; j < k; j++) {
            cin >> adjB[node][j];
        }
    }
    
    // 对两个图的邻接表进行排序
    // 这样可以保证相同的图具有相同的邻接表表示
    for (int i = 1; i <= n; i++) {
        // 使用C++标准库的sort函数
        // 默认按升序排序
        sort(adjA[i].begin(), adjA[i].end());
        sort(adjB[i].begin(), adjB[i].end());
    }
    
    // 比较两个图是否相同
    // 只需要比较对应顶点的邻接表是否完全相同
    bool same = true;
    for (int i = 1; i <= n; i++) {
        // vector重载了!=运算符，可以直接比较两个vector是否相同
        if (adjA[i] != adjB[i]) {
            same = false;
            break;
        }
    }
    
    // 输出比较结果
    // 使用三目运算符简化if-else语句
    cout << (same ? "YES" : "NO") << endl;
    return 0;
}

