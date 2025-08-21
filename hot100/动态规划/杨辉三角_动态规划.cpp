#include <iostream> // 引入输入输出流库，用于控制台输入输出 (cin, cout)
#include <vector>   // 引入向量库，用于使用动态数组 (vector)

using namespace std; // 使用标准命名空间，简化代码 (如可以直接使用 cout 而不是 std::cout)

// 定义一个名为 Solution 的类，通常用于封装解题方法
class Solution {
public: // 公有成员，可以在类外部访问
    // 生成杨辉三角的前 numRows 行
    // 参数 numRows: 需要生成的杨辉三角的行数
    // 返回值: 一个二维向量 (vector<vector<int>>)，包含生成的杨辉三角
    vector<vector<int>> generate(int numRows) {
        // 初始化一个二维向量 res 用于存储最终的杨辉三角结果
        vector<vector<int>> res;
        
        // 循环生成每一行，从第 0 行到第 numRows - 1 行
        for (int i = 0; i < numRows; i++) {
            // 创建当前行 row，大小为 i + 1 (第 i 行有 i+1 个元素)，并全部初始化为 1
            // 因为杨辉三角每行的第一个和最后一个元素总是 1
            vector<int> row(i + 1, 1); 
            
            // 计算当前行 (row) 中间的元素值
            // j 从 1 开始，到 i - 1 结束 (不包括第一个和最后一个元素，因为它们已经是 1)
            for (int j = 1; j < i; j++) {
                // 核心动态规划步骤：当前行的第 j 个元素等于上一行 (res[i-1]) 的第 j-1 个元素与第 j 个元素的和
                // 例如：第 3 行的第 1 个元素 = 第 2 行的第 0 个元素 + 第 2 行的第 1 个元素
                row[j] = res[i-1][j-1] + res[i-1][j]; 
            }
            // 将计算好的一整行 (row) 添加到结果二维向量 (res) 中
            res.push_back(row);
        }
        // 返回包含所有行的杨辉三角结果
        return res;
    }
    /*
    // 示例执行过程（以 numRows = 4 为例）：
    // 1. i = 0:
    //    - 创建 row = [1] (大小为 0+1=1)
    //    - 中间元素循环 (j=1 to -1) 不执行
    //    - res = [[1]]
    // 2. i = 1:
    //    - 创建 row = [1, 1] (大小为 1+1=2)
    //    - 中间元素循环 (j=1 to 0) 不执行
    //    - res = [[1], [1, 1]]
    // 3. i = 2:
    //    - 创建 row = [1, 1] (大小为 2+1=3)
    //    - 中间元素循环 (j=1 to 1):
    //      - j = 1: row[1] = res[1][0] + res[1][1] = 1 + 1 = 2
    //    - row 变为 [1, 2, 1]
    //    - res = [[1], [1, 1], [1, 2, 1]]
    // 4. i = 3:
    //    - 创建 row = [1, 1, 1] (大小为 3+1=4)
    //    - 中间元素循环 (j=1 to 2):
    //      - j = 1: row[1] = res[2][0] + res[2][1] = 1 + 2 = 3
    //      - j = 2: row[2] = res[2][1] + res[2][2] = 2 + 1 = 3
    //    - row 变为 [1, 3, 3, 1]
    //    - res = [[1], [1, 1], [1, 2, 1], [1, 3, 3, 1]]
    // 5. 循环结束，返回 res
    */
};

// 主函数，程序的入口点
int main() {
    int numRows; // 声明一个整型变量用于存储用户输入的行数
    cout << "请输入要生成的杨辉三角的行数: "; // 提示用户输入
    cin >> numRows;  // 从控制台读取用户输入的行数，并存入 numRows 变量
    
    Solution sol; // 创建 Solution 类的一个实例 (对象)
    // 调用 sol 对象的 generate 方法，传入用户输入的行数 numRows
    // 将返回的杨辉三角结果存储在二维向量 triangle 中
    vector<vector<int>> triangle = sol.generate(numRows);
    
    cout << "生成的杨辉三角如下:" << endl; // 输出提示信息
    // 遍历生成的杨辉三角 (triangle)
    // 外层循环遍历每一行 (i 从 0 到 triangle.size() - 1)
    for (int i = 0; i < triangle.size(); i++) {
        // 内层循环遍历当前行 (triangle[i]) 的每一个元素 (j 从 0 到 triangle[i].size() - 1)
        for (int j = 0; j < triangle[i].size(); j++) {
            // 输出当前元素的值
            cout << triangle[i][j];
            // 如果不是当前行的最后一个元素，则输出一个空格用于分隔
            if(j < triangle[i].size() - 1) {
                cout << " ";
            }
        }
        // 当前行所有元素输出完毕后，输出一个换行符，移动到下一行
        cout << endl;
    }
    // 主函数返回 0，表示程序正常结束
    return 0;
}
