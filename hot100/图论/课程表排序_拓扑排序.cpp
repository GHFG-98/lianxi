// 引入 C++ 标准库，用于输入输出操作
#include <iostream>
// 引入 C++ 标准库，用于使用 vector（动态数组）
#include <vector>
// 引入 C++ 标准库，用于使用 queue（队列）
#include <queue>
// 使用 std 命名空间，避免每次使用标准库成员时写 std::
using namespace std;

// 函数 canFinish 判断给定的课程依赖关系是否允许完成所有课程
// numCourses: 总课程数，编号从 0 到 numCourses - 1
// prerequisites: 一个二维向量，表示课程的先修关系。
//                每个元素 prerequisites[i] = [ai, bi] 表示课程 ai 必须在课程 bi 之后才能上。
// 返回值: 如果可以完成所有课程，返回 true；否则（存在循环依赖），返回 false。
bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
    // 构建邻接表表示的图
    // graph[i] 存储所有以课程 i 为先修课的后续课程列表
    // 例如，如果 prerequisites 包含 [1, 0]，表示课程 1 依赖课程 0，
    // 则 graph[0] 中会包含 1，表示 0 指向 1。
    vector<vector<int>> graph(numCourses);
    // 记录每个课程的入度（有多少门先修课指向它）
    // in_degree[i] 表示课程 i 的入度
    vector<int> in_degree(numCourses, 0);

    // 遍历所有的先修关系，构建图并计算入度
    for (auto& pre : prerequisites) {
        // pre[1] 是先修课，pre[0] 是后续课
        // 添加一条从 pre[1] 到 pre[0] 的边
        graph[pre[1]].push_back(pre[0]);
        // 后续课 pre[0] 的入度加 1
        in_degree[pre[0]]++;
    }

    // 创建一个队列，用于存储所有入度为 0 的课程（这些课程没有先修课要求，可以立即开始学习）
    queue<int> q;
    // 遍历所有课程，找到初始入度为 0 的课程并加入队列
    for (int i = 0; i < numCourses; i++) {
        if (in_degree[i] == 0) {
            q.push(i);
        }
    }

    // 记录已经完成（或者说可以安排）的课程数量
    int count = 0;
    // 开始拓扑排序过程 (Kahn's Algorithm)
    while (!q.empty()) { // 当队列不为空时，说明还有可以学习的课程
        // 从队列中取出一个入度为 0 的课程
        int course = q.front();
        q.pop();
        // 完成（安排）这门课程，计数加 1
        count++;

        // 遍历所有以当前课程 course 为先修课的后续课程 next
        for (int next : graph[course]) {
            // 将后续课程 next 的入度减 1，因为它的先修课 course 已经完成了
            // 使用前缀 -- 操作符，先减 1 再判断
            if (--in_degree[next] == 0) {
                // 如果后续课程 next 的入度变为 0，说明它的所有先修课都已完成
                // 将 next 加入队列，准备后续处理
                q.push(next);
            }
        }
    }

    // 如果最终完成的课程数量等于总课程数，说明所有课程都可以安排，没有循环依赖
    // 否则，存在循环依赖，无法完成所有课程
    return count == numCourses;
}

// 主函数，程序的入口点
int main() {
    // 声明总课程数 numCourses 和先修关系的数量 m
    int numCourses, m;
    // 从标准输入读取总课程数和先修关系数量
    // 例如，输入: 2 1  (表示有 2 门课，1 条依赖关系)
    cin >> numCourses >> m;
    // 创建一个二维向量 prerequisites，用于存储 m 条先修关系
    // 每个元素是大小为 2 的向量 [后续课, 先修课]
    vector<vector<int>> prerequisites(m, vector<int>(2));

    // 从标准输入读取 m 条先修关系
    // 例如，对于上面的输入，接着输入: 1 0 (表示课程 1 依赖课程 0)
    for (int i = 0; i < m; i++) {
        // 注意输入的顺序：先输入后续课，再输入先修课
        cin >> prerequisites[i][0] >> prerequisites[i][1];
    }

    // 调用 canFinish 函数判断是否能完成所有课程
    // 使用三元运算符根据返回值输出 "true" 或 "false"
    // 对于上面的例子 (2 门课，1 依赖 0)，输出应为 true
    // 如果输入是: 2 2, 1 0, 0 1 (课程 1 依赖 0，课程 0 依赖 1，形成循环)，输出应为 false
    cout << (canFinish(numCourses, prerequisites) ? "true" : "false") << endl;
    // main 函数返回 0，表示程序正常结束
    return 0;
}
