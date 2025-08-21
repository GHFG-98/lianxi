// 引入必要的C++标准库
#include <iostream>  // 用于输入输出操作
#include <vector>    // 用于使用动态数组存储结果
#include <set>       // 用于使用集合快速判断是否存在某个元素
#include <string>    // 用于字符串操作
using namespace std; // 使用标准命名空间

// 判断当前位置是否可以放置皇后
// 参数说明：
// - row: 当前要放置皇后的行
// - col: 当前要放置皇后的列
// - cols: 已经放置了皇后的列集合
// - diag1: 已经放置了皇后的正对角线集合（行-列的值相同的对角线）
// - diag2: 已经放置了皇后的反对角线集合（行+列的值相同的对角线）
bool isValid(int row, int col, set<int>& cols, set<int>& diag1, set<int>& diag2) {
    // 检查三个条件：
    // 1. 列上没有其他皇后 (!cols.count(col))
    // 2. 正对角线上没有其他皇后 (!diag1.count(row - col))
    // 3. 反对角线上没有其他皇后 (!diag2.count(row + col))
    return !cols.count(col) && !diag1.count(row - col) && !diag2.count(row + col);
}

// 回溯函数，用于生成所有可能的N皇后解法
// 参数说明：
// - row: 当前处理的行
// - n: 棋盘大小和皇后数量
// - cols: 已经放置了皇后的列集合
// - diag1: 已经放置了皇后的正对角线集合
// - diag2: 已经放置了皇后的反对角线集合
// - result: 存储所有合法的解法
// - board: 当前棋盘状态
void backtrack(int row, int n, set<int>& cols, set<int>& diag1, set<int>& diag2, vector<vector<string>>& result, vector<string>& board) {
    // 递归终止条件：如果已经处理完所有行，说明找到了一个合法解
    if (row == n) {
        result.push_back(board);  // 将当前解加入结果集
        return;  // 结束当前递归
    }
    
    // 尝试在当前行的每一列放置皇后
    for (int col = 0; col < n; col++) {
        // 检查当前位置是否可以放置皇后
        if (isValid(row, col, cols, diag1, diag2)) {
            board[row][col] = 'Q';  // 在当前位置放置皇后
            
            // 更新约束条件
            cols.insert(col);       // 标记该列已有皇后
            diag1.insert(row - col); // 标记该正对角线已有皇后
            diag2.insert(row + col); // 标记该反对角线已有皇后
            
            // 递归处理下一行
            backtrack(row + 1, n, cols, diag1, diag2, result, board);
            
            // 回溯：撤销当前位置的皇后
            board[row][col] = '.';  // 恢复为空位置
            
            // 移除约束条件
            cols.erase(col);       // 移除列标记
            diag1.erase(row - col); // 移除正对角线标记
            diag2.erase(row + col); // 移除反对角线标记
        }
    }
}

// 主函数：解决N皇后问题
// 返回所有可能的N皇后问题的解法
vector<vector<string>> solveNQueens(int n) {
    vector<vector<string>> result;  // 存储所有解法的结果集
    vector<string> board(n, string(n, '.'));  // 初始化一个n×n的棋盘，全部为'.'
    set<int> cols, diag1, diag2;  // 初始化约束条件的集合
    backtrack(0, n, cols, diag1, diag2, result, board);  // 从第0行开始回溯
    return result;  // 返回所有解法
}

// 主函数：程序入口
int main() {
    int n;  // 定义棋盘大小
    cin >> n;  // 读取输入
    
    // 调用solveNQueens函数获取所有解法
    vector<vector<string>> solutions = solveNQueens(n);
    
    // 输出所有解法
    for (const auto& solution : solutions) {  // 遍历每个解法
        for (const auto& row : solution) {  // 遍历解法中的每一行
            cout << row << endl;  // 输出该行，并换行
        }
        cout << endl;  // 每个解法之间空一行
    }
    return 0;  // 程序正常结束
}

// 示例执行过程（以n=4为例）：
// 
// 1. 初始调用：backtrack(0, 4, {}, {}, {}, [], ["....", "....", "....", "...."])
//    - 从第0行开始尝试放置皇后
//    
// 2. 在第0行尝试放置皇后：
//    2.1 尝试在(0,0)放置皇后：
//        - 位置有效，放置皇后，board = ["Q...", "....", "....", "...."]
//        - 更新约束：cols = {0}, diag1 = {0}, diag2 = {0}
//        - 递归到第1行：backtrack(1, 4, {0}, {0}, {0}, [], ["Q...", "....", "....", "...."])
//        
//        2.1.1 在第1行尝试放置皇后：
//              - (1,0)无效：列冲突
//              - (1,1)无效：对角线冲突
//              - (1,2)有效，放置皇后，board = ["Q...", "..Q.", "....", "...."]
//              - 更新约束：cols = {0,2}, diag1 = {0,-1}, diag2 = {0,3}
//              - 递归到第2行：backtrack(2, 4, {0,2}, {0,-1}, {0,3}, [], ["Q...", "..Q.", "....", "...."])
//              
//              2.1.1.1 在第2行尝试放置皇后：
//                      - (2,0)无效：列冲突
//                      - (2,1)有效，放置皇后，board = ["Q...", "..Q.", ".Q..", "...."]
//                      - 更新约束：cols = {0,1,2}, diag1 = {0,-1,1}, diag2 = {0,3,3}
//                      - 递归到第3行：backtrack(3, 4, {0,1,2}, {0,-1,1}, {0,3,3}, [], ["Q...", "..Q.", ".Q..", "...."])
//                      
//                      2.1.1.1.1 在第3行尝试放置皇后：
//                              - (3,0)无效：列冲突
//                              - (3,1)无效：列冲突
//                              - (3,2)无效：列冲突
//                              - (3,3)有效，放置皇后，board = ["Q...", "..Q.", ".Q..", "...Q"]
//                              - 更新约束：cols = {0,1,2,3}, diag1 = {0,-1,1,0}, diag2 = {0,3,3,6}
//                              - 递归到第4行：backtrack(4, 4, {0,1,2,3}, {0,-1,1,0}, {0,3,3,6}, [], ["Q...", "..Q.", ".Q..", "...Q"])
//                              - 此时row==n，找到一个解，添加到result
//                              - 回溯，移除(3,3)的皇后
//                      - 回溯，移除(2,1)的皇后
//                      
//                      2.1.1.2 继续在第2行尝试其他位置...
//                      - 最终找不到更多解，回溯到上一层
//              - 回溯，移除(1,2)的皇后
//              
//              2.1.2 继续在第1行尝试其他位置...
//              - 最终找不到更多解，回溯到上一层
//        - 回溯，移除(0,0)的皇后
//    
//    2.2 尝试在(0,1)放置皇后：
//        - 位置有效，放置皇后，board = [".Q..", "....", "....", "...."]
//        - 更新约束：cols = {1}, diag1 = {-1}, diag2 = {1}
//        - 递归到第1行...
//        - 类似地，通过回溯找到另一个解
//    
//    2.3 尝试在(0,2)放置皇后：
//        - 位置有效，放置皇后，board = ["..Q.", "....", "....", "...."]
//        - 更新约束：cols = {2}, diag1 = {-2}, diag2 = {2}
//        - 递归到第1行...
//        - 类似地，通过回溯找到另一个解
//    
//    2.4 尝试在(0,3)放置皇后：
//        - 位置有效，放置皇后，board = ["...Q", "....", "....", "...."]
//        - 更新约束：cols = {3}, diag1 = {-3}, diag2 = {3}
//        - 递归到第1行...
//        - 类似地，通过回溯找到另一个解
//    
// 3. 最终结果：找到两个解
//    [
//      ["..Q.", "Q...", "...Q", ".Q.."],
//      [".Q..", "...Q", "Q...", "..Q."]
//    ]
