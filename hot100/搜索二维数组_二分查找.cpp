// 引入必要的C++标准库
#include <iostream>  // 用于输入输出操作
#include <vector>    // 用于使用动态数组

// 使用标准命名空间
using namespace std;

// 定义解决方案类
class Solution {
public:
    // 在二维矩阵中搜索目标值的函数
    // 参数说明：
    // - matrix: 二维整数矩阵，每行元素从左到右升序排列，每行的第一个元素大于前一行的最后一个元素
    // - target: 要搜索的目标值
    // 返回值：如果找到目标值返回true，否则返回false
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        // 检查矩阵是否为空
        if(matrix.empty() || matrix[0].empty()) return false;
        
        // 获取矩阵的行数和列数
        int m = matrix.size();        // 行数
        int n = matrix[0].size();     // 列数
        
        // 初始化二分查找的左右边界
        // 将二维矩阵视为一个一维数组，索引范围从0到m*n-1
        int left = 0, right = m * n - 1;
        
        // 二分查找
        while(left <= right) {
            // 计算中间位置
            int mid = left + (right - left) / 2;
            
            // 将一维索引映射回二维矩阵的行和列
            int row = mid / n;   // 映射为二维数组行下标
            int col = mid % n;   // 映射为二维数组列下标
            
            // 获取中间位置的值
            int midValue = matrix[row][col];
            
            // 比较中间值与目标值
            if(midValue == target) {
                return true;  // 找到目标值，返回true
            } else if(midValue < target) {
                left = mid + 1;  // 目标值在右半部分，更新左边界
            } else {
                right = mid - 1;  // 目标值在左半部分，更新右边界
            }
        }
        
        // 循环结束仍未找到目标值，返回false
        return false;
    }
};

// 主函数：程序入口
int main() {
    // 声明变量：m表示矩阵行数，n表示矩阵列数
    int m, n;
    // 从标准输入读取矩阵的行数 m 和列数 n
    cin >> m >> n;
    
    // 创建m行n列的二维矩阵
    vector<vector<int>> matrix(m, vector<int>(n));
    
    // 读取矩阵数据
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            cin >> matrix[i][j];
        }
    }
    
    // 声明目标值变量
    int target;
    // 读取目标值 target
    cin >> target;
    
    // 创建Solution类的实例
    Solution solution;
    // 调用searchMatrix方法并获取结果
    bool result = solution.searchMatrix(matrix, target);
    
    // 输出结果：true 或 false
    cout << (result ? "true" : "false") << endl;
    
    // 程序正常结束
    return 0;
}

// 示例执行过程（以矩阵 [[1,3,5,7],[10,11,16,20],[23,30,34,60]]，target=3 为例）：
// 
// 1. 初始状态：
//    - matrix = [[1,3,5,7],[10,11,16,20],[23,30,34,60]]
//    - m = 3, n = 4
//    - target = 3
//    - left = 0, right = 11 (m*n-1 = 3*4-1 = 11)
// 
// 2. 第一次迭代：
//    - mid = 0 + (11 - 0) / 2 = 5
//    - row = 5 / 4 = 1, col = 5 % 4 = 1
//    - midValue = matrix[1][1] = 11
//    - 11 > 3，所以目标在左半部分
//    - 更新 right = mid - 1 = 4
// 
// 3. 第二次迭代：
//    - mid = 0 + (4 - 0) / 2 = 2
//    - row = 2 / 4 = 0, col = 2 % 4 = 2
//    - midValue = matrix[0][2] = 5
//    - 5 > 3，所以目标在左半部分
//    - 更新 right = mid - 1 = 1
// 
// 4. 第三次迭代：
//    - mid = 0 + (1 - 0) / 2 = 0
//    - row = 0 / 4 = 0, col = 0 % 4 = 0
//    - midValue = matrix[0][0] = 1
//    - 1 < 3，所以目标在右半部分
//    - 更新 left = mid + 1 = 1
// 
// 5. 第四次迭代：
//    - mid = 1 + (1 - 1) / 2 = 1
//    - row = 1 / 4 = 0, col = 1 % 4 = 1
//    - midValue = matrix[0][1] = 3
//    - 3 == 3，找到目标值
//    - 返回 true
// 
// 最终结果：true（表示在矩阵中找到了目标值3）
// 
// 另一个示例（以相同矩阵，target=13 为例）：
// 
// 1. 初始状态：
//    - matrix = [[1,3,5,7],[10,11,16,20],[23,30,34,60]]
//    - m = 3, n = 4
//    - target = 13
//    - left = 0, right = 11
// 
// 2. 经过多次迭代后，left > right
//    - 循环结束，未找到目标值
//    - 返回 false
// 
// 最终结果：false（表示在矩阵中未找到目标值13）
