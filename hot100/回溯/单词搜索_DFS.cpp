// 引入必要的C++标准库
#include <iostream>  // 用于输入输出操作
#include <vector>    // 用于使用动态数组存储二维网格
#include <string>    // 用于字符串操作
using namespace std; // 使用标准命名空间

// 深度优先搜索（DFS）函数，判断从 (i, j) 出发能否匹配单词中从 index 开始的字符
// 参数说明：
// - board: 二维字符网格
// - word: 要搜索的单词
// - i, j: 当前搜索的网格坐标
// - index: 当前匹配到单词的第几个字符
bool dfs(vector<vector<char>>& board, const string& word, int i, int j, int index) {
    // 递归终止条件：如果 index 等于单词长度，说明全部匹配成功
    // 例如：word="ABC"，当index=3时，说明已经完全匹配了"ABC"
    if (index == word.size()) return true;
    
    // 检查边界条件以及当前单元格字符是否匹配
    // 1. i < 0 或 i >= board.size()：行坐标越界
    // 2. j < 0 或 j >= board[0].size()：列坐标越界
    // 3. board[i][j] != word[index]：当前网格字符与单词对应位置字符不匹配
    if (i < 0 || i >= board.size() || j < 0 || j >= board[0].size() || board[i][j] != word[index])
        return false;
    
    // 暂存当前字符，并标记为已访问（使用特殊字符'#'标记）
    // 这是为了防止在搜索过程中重复使用同一个单元格
    char temp = board[i][j];
    board[i][j] = '#';
    
    // 递归搜索四个方向：下、上、右、左
    // 只要有一个方向能够匹配成功，整个搜索就成功
    // 使用短路或运算符||，一旦某个方向返回true，后续方向就不再搜索
    bool found = dfs(board, word, i + 1, j, index + 1)  // 向下搜索
              || dfs(board, word, i - 1, j, index + 1)  // 向上搜索
              || dfs(board, word, i, j + 1, index + 1)  // 向右搜索
              || dfs(board, word, i, j - 1, index + 1); // 向左搜索
    
    // 恢复当前单元格字符，回溯时需要还原状态
    // 这是回溯算法的关键步骤，确保不影响其他路径的搜索
    board[i][j] = temp;
    return found;
}

// 主函数：程序入口
int main() {
    int m, n;
    // 读取网格的行数和列数
    // 例如：输入 3 4 表示一个3行4列的网格
    cin >> m >> n;
    
    // 创建二维字符网格，初始化为m行n列
    vector<vector<char>> board(m, vector<char>(n));
    
    // 读取二维字符网格数据
    // 例如：对于3×4的网格，输入：
    // A B C E
    // S F C S
    // A D E E
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            cin >> board[i][j];
        }
    }
    
    // 读取要搜索的单词
    // 例如：输入 ABCCED
    string word;
    cin >> word;
    
    // 遍历每个单元格作为起点
    // 只要找到一条路径能匹配单词，就返回true
    bool exists = false;
    for (int i = 0; i < m && !exists; i++) {
        for (int j = 0; j < n && !exists; j++) {
            // 从每个单元格开始尝试匹配，index从0开始
            if (dfs(board, word, i, j, 0)) {
                exists = true;
            }
        }
    }
    
    // 输出结果：true 表示存在，false 表示不存在
    cout << (exists ? "true" : "false") << endl;
    return 0;
}

// 示例执行过程（以下面的输入为例）：
// 输入：
// 3 4
// A B C E
// S F C S
// A D E E
// ABCCED
//
// 1. 初始状态：board为3×4的网格，word="ABCCED"，需要判断是否存在
// 2. 从board[0][0]='A'开始搜索：
//    2.1 'A'与word[0]='A'匹配，标记board[0][0]='#'，继续搜索
//        2.1.1 向下搜索board[1][0]='S'，与word[1]='B'不匹配
//        2.1.2 向上搜索越界
//        2.1.3 向右搜索board[0][1]='B'，与word[1]='B'匹配，标记board[0][1]='#'，继续搜索
//            2.1.3.1 向下搜索board[1][1]='F'，与word[2]='C'不匹配
//            2.1.3.2 向上搜索越界
//            2.1.3.3 向右搜索board[0][2]='C'，与word[2]='C'匹配，标记board[0][2]='#'，继续搜索
//                2.1.3.3.1 向下搜索board[1][2]='C'，与word[3]='C'匹配，标记board[1][2]='#'，继续搜索
//                    2.1.3.3.1.1 向下搜索board[2][2]='E'，与word[4]='E'匹配，标记board[2][2]='#'，继续搜索
//                        2.1.3.3.1.1.1 向下搜索越界
//                        2.1.3.3.1.1.2 向上搜索board[1][2]='#'，已访问，不匹配
//                        2.1.3.3.1.1.3 向右搜索board[2][3]='E'，与word[5]='D'不匹配
//                        2.1.3.3.1.1.4 向左搜索board[2][1]='D'，与word[5]='D'匹配，标记board[2][1]='#'，继续搜索
//                            2.1.3.3.1.1.4.1 index=6，等于word.size()，匹配成功，返回true
// 3. 最终结果：true（存在路径 A→B→C→C→E→D 匹配单词 "ABCCED"）
