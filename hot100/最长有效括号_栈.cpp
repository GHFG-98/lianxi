#include <iostream>
#include <stack>

using namespace std;

/**
 * 使用栈的方法求解最长有效括号子串的长度
 * 时间复杂度：O(n)，空间复杂度：O(n)
 * 
 * @param s 输入的括号字符串
 * @return 最长有效括号子串的长度
 */
int longestValidParenthesesStack(string s) {
    // 初始化栈，先压入-1作为基准位置
    stack<int> st;
    st.push(-1);
    int max_length = 0;

    // 遍历字符串中的每个字符
    for (int i = 0; i < s.length(); i++) {
        if (s[i] == '(') {
            // 遇到左括号，将当前位置压入栈
            st.push(i);
        } else {
            // 遇到右括号，弹出栈顶元素
            st.pop();
            if (!st.empty()) {
                // 如果栈不为空，计算当前有效括号长度
                max_length = max(max_length, i - st.top());
            } else {
                // 如果栈为空，将当前位置压入栈作为新的基准
                st.push(i);
            }
        }
    }
    return max_length;
}

/*
示例执行过程（以输入"(())"为例）：

初始状态：
st = [-1]
max_length = 0

步骤1：i=0, s[0]='('
- 压入0
st = [-1, 0]

步骤2：i=1, s[1]='('
- 压入1
st = [-1, 0, 1]

步骤3：i=2, s[2]=')'
- 弹出1
st = [-1, 0]
- 计算长度：2-0=2
max_length = 2

步骤4：i=3, s[3]=')'
- 弹出0
st = [-1]
- 计算长度：3-(-1)=4
max_length = 4

最终结果：4
*/

int main() {
    string s;
    cout << "请输入括号字符串：";
    cin >> s;
    cout << "最长有效括号子串长度为：" << longestValidParenthesesStack(s) << endl;
    return 0;
}
