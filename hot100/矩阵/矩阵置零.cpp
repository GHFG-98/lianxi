#include <iostream>    // 用于输入输出流操作
#include <vector>     // 用于使用vector动态数组

using namespace std;

class Solution {
public:
    // 矩阵置零函数：如果矩阵中某个元素为0，则将其所在的行和列都置为0
    // 参数：matrix - 输入的二维整数矩阵（通过引用传递以便修改原矩阵）
    // 空间复杂度：O(1) - 使用矩阵的第一行和第一列作为标记，不使用额外空间
    void setZeroes(vector<vector<int>>& matrix) {
        // 获取矩阵的行数m和列数n
        int m = matrix.size(), n = matrix[0].size();
        // 用两个布尔变量记录第一行和第一列是否原本包含0
        bool rowZero = false, colZero = false;

        // 第一步：检查第一列是否包含0
        for (int i = 0; i < m; i++) {
            if (matrix[i][0] == 0) {
                colZero = true;  // 标记第一列需要置零
                break;
            }
        }

        // 第二步：检查第一行是否包含0
        for (int j = 0; j < n; j++) {
            if (matrix[0][j] == 0) {
                rowZero = true;  // 标记第一行需要置零
                break;
            }
        }

        // 第三步：使用第一行和第一列作为标记
        // 如果matrix[i][j]=0，则将第i行和第j列的第一个元素设为0
        for (int i = 1; i < m; i++) {
            for (int j = 1; j < n; j++) {
                if (matrix[i][j] == 0) {
                    matrix[i][0] = 0;  // 标记该行需要置零
                    matrix[0][j] = 0;  // 标记该列需要置零
                }
            }
        }

        // 第四步：根据第一行和第一列的标记，将对应的行和列置零
        // 从(1,1)开始，避免干扰标记信息
        for (int i = 1; i < m; i++) {
            for (int j = 1; j < n; j++) {
                if (matrix[i][0] == 0 || matrix[0][j] == 0) {
                    matrix[i][j] = 0;  // 将元素置零
                }
            }
        }

        // 第五步：根据之前的标记处理第一行
        if (rowZero) {
            fill(matrix[0].begin(), matrix[0].end(), 0);  // 使用STL函数将第一行全部置零
        }

        // 第六步：根据之前的标记处理第一列
        if (colZero) {
            for (int i = 0; i < m; i++) {
                matrix[i][0] = 0;  // 将第一列的元素置零
            }
        }
    }
};

int main() {
    // 声明变量用于存储矩阵的行数m和列数n
    int m, n;
    cin >> m >> n;  // 从标准输入读取矩阵的维度

    // 创建m×n的二维vector数组，初始化为0
    // vector<vector<int>>表示二维整数数组，第一个参数m表示行数
    // 第二个参数vector<int>(n)表示每行有n个整数
    vector<vector<int>> matrix(m, vector<int>(n));

    // 通过两层循环读入矩阵中的每个元素
    for (int i = 0; i < m; i++)      // 外层循环遍历每一行
        for (int j = 0; j < n; j++)  // 内层循环遍历每一列
            cin >> matrix[i][j];     // 读入矩阵中的每个元素

    // 创建Solution类的临时对象并调用setZeroes方法处理矩阵
    // Solution()创建临时对象，.setZeroes(matrix)调用对象的成员函数
    Solution().setZeroes(matrix);

    // 使用范围for循环输出处理后的矩阵
    for (const auto& row : matrix) {        // 外层循环遍历每一行
        for (int num : row) cout << num << " ";  // 内层循环输出该行的每个元素
        cout << endl;  // 每行输出完成后换行
    }

    return 0;  // 程序正常结束
}
