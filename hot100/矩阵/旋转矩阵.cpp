#include <iostream>   // 输入输出流库
#include <vector>     // 向量容器库

using namespace std; // 使用标准命名空间

// 旋转矩阵函数
void rotate(vector<vector<int>>& matrix) {
    int n = matrix.size(); // 获取矩阵的边长
    
    // 1. 先转置矩阵（行列互换）
    for (int i = 0; i < n; i++) {         // 遍历每一行
        for (int j = i + 1; j < n; j++) { // 遍历当前行右侧的元素
            swap(matrix[i][j], matrix[j][i]); // 交换行列元素
        }
    }

    // 2. 再水平翻转（镜像对称）
    for (int i = 0; i < n; i++) {          // 遍历每一行
        for (int j = 0; j < n / 2; j++) {  // 遍历前半列元素
            swap(matrix[i][j], matrix[i][n - j - 1]); // 对称交换元素
        }
    }
}

int main() {
    int n; // 矩阵维度
    cin >> n; // 输入矩阵大小
    
    // 创建n×n的二维vector
    vector<vector<int>> matrix(n, vector<int>(n));
    
    // 输入矩阵元素
    for (int i = 0; i < n; i++) {      // 遍历行
        for (int j = 0; j < n; j++) {  // 遍历列
            cin >> matrix[i][j];       // 读取每个元素
        }
    }

    rotate(matrix); // 调用旋转函数

    // 输出旋转后的矩阵
    for (int i = 0; i < n; i++) {      // 遍历行
        for (int j = 0; j < n; j++) {  // 遍历列
            cout << matrix[i][j] << " "; // 输出元素
        }
        cout << endl; // 每行结束换行
    }

    return 0; // 程序正常结束
}
