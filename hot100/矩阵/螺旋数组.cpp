#include <iostream>
#include <vector>

using namespace std;

class Solution {
public:
    // 主函数：实现矩阵的螺旋遍历
    // 参数：matrix - 二维整数矩阵的引用
    // 返回值：按螺旋顺序排列的元素数组
    vector<int> spiralOrder(vector<vector<int>>& matrix) {
        vector<int> result; // 存储遍历结果
        // 处理空矩阵情况
        if (matrix.empty() || matrix[0].empty()) return result;

        // 矩阵维度信息
        int m = matrix.size(), n = matrix[0].size();
        // 初始化四个边界指针
        int top = 0;     // 上边界（起始行）
        int bottom = m - 1; // 下边界（结束行）
        int left = 0;    // 左边界（起始列）
        int right = n - 1; // 右边界（结束列）

                // 循环遍历直到边界重叠
        while (top <= bottom && left <= right) {
            // 阶段1：从左到右遍历顶行
            for (int i = left; i <= right; i++) {
                result.push_back(matrix[top][i]);
            }
            top++; // 完成顶行遍历后，上边界下移

                        // 阶段2：从上到下遍历右列
            for (int i = top; i <= bottom; i++) {
                result.push_back(matrix[i][right]);
            }
            right--; // 完成右列遍历后，右边界左移

                        // 阶段3：从右到左遍历底行（需检查是否存在未遍历行）
            if (top <= bottom) {
                for (int i = right; i >= left; i--) {
                    result.push_back(matrix[bottom][i]);
                }
                bottom--; // 完成底行遍历后，下边界上移
            }

                        // 阶段4：从下到上遍历左列（需检查是否存在未遍历列）
            if (left <= right) {
                for (int i = bottom; i >= top; i--) {
                    result.push_back(matrix[i][left]);
                }
                left++; // 完成左列遍历后，左边界右移
            }
        }
        return result;
    }
};

int main() {
    int m, n;
    cin >> m >> n;
    vector<vector<int>> matrix(m, vector<int>(n));
    
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            cin >> matrix[i][j];
        }
    }

    Solution solution;
    vector<int> result = solution.spiralOrder(matrix);

    for (size_t i = 0; i < result.size(); i++) {
        if (i > 0) cout << " ";
        cout << result[i];
    }
    cout << endl;

    return 0;
}
