#include <iostream>
#include <vector>
using namespace std;

// 搜索二维矩阵函数
// 参数：matrix - 二维整数矩阵
//       target - 要查找的目标值
// 返回值：如果找到目标值返回true，否则返回false

bool searchMatrix(vector<vector<int>>& matrix, int target) {
    // 获取矩阵的行数m和列数n
    int m = matrix.size(), n = matrix[0].size();
    
    // 初始化搜索起点为矩阵右上角
    // i表示行索引，j表示列索引
    int i = 0, j = n - 1; // 从右上角出发

    // 搜索过程：当行索引小于行数且列索引大于等于0时继续搜索
    while (i < m && j >= 0) {
        // 如果当前元素等于目标值，直接返回true
        if (matrix[i][j] == target) return true;
        // 如果当前元素大于目标值，说明目标值可能在当前元素的左侧
        else if (matrix[i][j] > target) j--; // 向左移动
        // 如果当前元素小于目标值，说明目标值可能在当前元素的下方
        else i++; // 向下移动
    }

    // 遍历完整个矩阵仍未找到目标值，返回false
    return false;
}

int main() {
    // 读取矩阵的行数m和列数n
    int m, n, target;
    cin >> m >> n;
    
    // 初始化m×n的二维矩阵
    vector<vector<int>> matrix(m, vector<int>(n));

    // 读取矩阵元素
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            cin >> matrix[i][j];
        }
    }
    
    // 读取要查找的目标值
    cin >> target;

    // 调用searchMatrix函数并输出结果
    cout << (searchMatrix(matrix, target) ? "true" : "false") << endl;
    
    // 程序正常结束
    return 0;
}
