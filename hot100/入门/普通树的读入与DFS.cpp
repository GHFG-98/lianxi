#include <iostream> // 引入输入输出流库，用于处理标准输入（cin）和标准输出（cout）
#include <vector>   // 引入向量库，用于使用动态数组（vector）
#include <algorithm>// 引入算法库，用于使用排序函数（sort）
using namespace std; // 使用标准命名空间，避免每次使用标准库函数时都需要加 std:: 前缀

// 定义一个宏常量 MAX，表示图中节点数量的最大值
// #define 是预处理指令，用于定义宏。这里定义 MAX 为 100005
#define MAX 100005 // 假设最大节点数为10^5

// 声明邻接表，用于存储树的结构
// vector<int> adjList[MAX]; 定义了一个数组，数组的每个元素是一个 vector<int>
// adjList[i] 存储节点 i 的所有邻居（子节点或父节点）
vector<int> adjList[MAX]; // 邻接表

// 声明一个向量，用于存储先序遍历的结果
// vector<int> traversalResult; 定义了一个空的整数向量
vector<int> traversalResult; // 存储先序遍历结果

// 深度优先搜索（DFS）的递归实现函数
// void 表示函数不返回任何值
// DFS 是图遍历算法的一种，用于访问图中的所有节点
// 参数 node: 当前正在访问的节点
// 参数 parent: 当前节点的父节点，用于防止在无向图中回溯到父节点
void DFS(int node, int parent) {
	// 将当前访问的节点添加到遍历结果向量中
	// push_back() 是 vector 的成员函数，用于在向量末尾添加元素
	traversalResult.push_back(node); // 访问当前节点

	// 遍历当前节点的所有邻居
	// for(auto &child : adjList[node]) 是 C++11 引入的范围 기반 for 循环
	// auto 自动推断类型，& 表示引用，避免复制
	// 遍历 adjList[node] 中的每一个元素（邻居节点），将其赋值给 child
	for(auto &child : adjList[node]) {
		// 检查邻居节点是否是父节点
		// 如果邻居节点不是父节点，说明它是子节点（在树的遍历中）
		if(child != parent) { // 避免回到父节点
			// 递归调用 DFS 函数，访问子节点
			// 将子节点作为新的当前节点，当前节点作为新的父节点传入
			DFS(child, node); // 递归访问子节点
		}
	}
}

// 主函数，程序的入口点
// int main() 是 C++ 程序的标准入口函数，返回一个整数表示程序退出状态
int main(){
	
	// 声明两个整型变量 n 和 type
	int n, type;
	// 从标准输入读取节点数 n 和树的表示方式 type
	// cin 是标准输入流对象，>> 是提取运算符
	cin >> n >> type; // 读取节点数和表示方式
	
	// 根据输入的表示方式 type 构建邻接表
	if(type == 1){
		// 方式一：通过边的形式输入
		// 对于一个 n 个节点的树，有 n-1 条边
		// 循环 n-1 次，每次读取一条边
		for(int i = 0; i < n-1; i++){
			// 声明两个整型变量 u 和 v，表示一条边的两个端点
			int u, v;
			// 从标准输入读取边的两个端点 u 和 v
			cin >> u >> v;
			// 在邻接表中添加边
			// adjList[u].push_back(v); 表示节点 v 是节点 u 的邻居
			adjList[u].push_back(v); // 添加子节点（或邻居）
			// adjList[v].push_back(u); 表示节点 u 是节点 v 的邻居
			// 对于无向树，边是双向的
			adjList[v].push_back(u); // 添加父节点（或邻居）
		}
	}
	// 如果 type 不等于 1，则检查是否等于 2
	else if(type == 2){
		// 方式二：通过父节点数组输入
		// father[i] 存储节点 i 的父节点
		// father[1] = 0，表示节点 1 是根节点（没有父节点）
		// 声明一个大小为 n+1 的整数向量 father，并初始化
		// vector<int> father(n+1); 创建一个包含 n+1 个整数的向量，默认值为 0
		vector<int> father(n+1);
		// 循环读取每个节点的父节点信息
		// 节点编号从 1 到 n
		for(int i = 1; i <= n; i++){
			// 从标准输入读取节点 i 的父节点
			cin >> father[i];
			// 如果父节点不为 0（即当前节点不是根节点）
			if(father[i] != 0){
				// 在邻接表中添加边
				// adjList[father[i]].push_back(i); 表示节点 i 是其父节点 father[i] 的子节点
				adjList[father[i]].push_back(i); // 添加子节点
				// adjList[i].push_back(father[i]); 表示节点 father[i] 是节点 i 的父节点
				adjList[i].push_back(father[i]); // 添加父节点
			}
		}
	}
	
	// 为了保证先序遍历时子节点的访问顺序是固定的（通常按节点编号从小到大）
	// 需要对每个节点的邻接列表进行排序
	// 循环遍历所有节点（从 1 到 n）
	for(int i = 1; i <= n; i++){
		// 调用 sort 函数对 adjList[i] 中的元素进行升序排序
		// sort 是 <algorithm> 库中的函数
		// adjList[i].begin() 返回指向向量第一个元素的迭代器
		// adjList[i].end() 返回指向向量末尾之后位置的迭代器
		sort(adjList[i].begin(), adjList[i].end());
	}
	
	// 从根节点 1 开始执行深度优先搜索（DFS）
	// 根节点 1 的父节点设为 0（表示没有父节点）
	DFS(1, 0);
	
	// 输出先序遍历的结果
	// 循环遍历存储遍历结果的向量 traversalResult
	for(int i = 0; i < traversalResult.size(); i++){
		// 如果不是第一个输出的节点，则在前面加一个空格作为分隔符
		if(i > 0) cout << ' ';
		// 输出当前遍历到的节点
		// cout 是标准输出流对象，<< 是插入运算符
		cout << traversalResult[i];
	}
	
	// 主函数返回 0，表示程序正常结束
	return 0;
}
