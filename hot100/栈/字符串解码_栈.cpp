#include <iostream>  // 包含输入输出流库
#include <stack>     // 包含栈库
#include <string>    // 包含字符串库
using namespace std;  // 使用标准命名空间

/**
 * 字符串解码
 * 
 * 题目要求：给定一个经过编码的字符串，返回它解码后的字符串
 * 编码规则：k[encoded_string]，表示其中方括号内部的 encoded_string 正好重复 k 次
 * 例如：s = "3[a]2[bc]"，返回 "aaabcbc"
 * 
 * 算法思想：使用两个栈，一个存储重复次数，一个存储字符串
 * 时间复杂度：O(n)，其中n是字符串长度
 * 空间复杂度：O(n)，最坏情况下需要存储整个字符串
 */
class Solution {
public:
    // 解码函数，输入为编码后的字符串，返回解码后的结果字符串
    string decodeString(string s) {
        stack<int> countStack;     // 用于存放重复次数
        stack<string> resStack;    // 用于存放当前已经解析的字符串
        string res = "";           // 当前的结果字符串
        int index = 0;             // 遍历字符串的下标
        
        // 遍历整个字符串
        while (index < s.size()) {
            // 如果遇到数字，解析出完整的数字（可能是多位数）
            // 例如：对于字符串"23[abc]"，需要解析出数字23
            if (isdigit(s[index])) {   // 如果遇到数字（isdigit函数判断字符是否为0-9的数字）
                int count = 0;  // 初始化计数器
                // 处理多位数，例如"23[a]"中的"23"
                // 具体过程：
                // 1. 读取字符'2'：count = 0*10 + 2 = 2
                // 2. 读取字符'3'：count = 2*10 + 3 = 23
                while (index < s.size() && isdigit(s[index])) {
                    count = count * 10 + (s[index] - '0');  // 将字符转为数字并累加
                    // 例如：'3' - '0' = 3（ASCII码相减）
                    index++;  // 移动到下一个字符
                }
                countStack.push(count);  // 将解析出的数字压入计数栈
            } 
            // 如果遇到左括号，将当前结果入栈，并重置当前结果
            else if (s[index] == '[') {  // 遇到左括号，开始处理新的子串
                resStack.push(res);  // 将当前结果入栈
                res = "";  // 重置当前结果，准备处理括号内的内容
                index++;  // 移动到下一个字符
            } 
            // 如果遇到右括号，处理重复逻辑
            else if (s[index] == ']') {  // 遇到右括号，回退并构造完整子串
                string temp = resStack.top();  // 取出之前的结果
                resStack.pop();  // 弹出栈顶元素
                int repeatTimes = countStack.top();  // 获取重复次数
                countStack.pop();  // 弹出栈顶元素
                
                // 将当前子串重复repeatTimes次，并与之前的字符串拼接
                // 例如：对于"3[a]"，此时res="a"，repeatTimes=3
                // 循环3次将"a"添加到temp中，最终temp="aaa"
                for (int i = 0; i < repeatTimes; i++) {
                    temp += res;  // 重复添加当前结果
                }
                res = temp;  // 更新当前结果
                index++;  // 移动到下一个字符
            } 
            // 如果是普通字符，直接添加到当前结果
            else { // 遇到普通字符，直接累加
                res.push_back(s[index]);  // 将字符添加到当前结果
                index++;  // 移动到下一个字符
            }
        }
        return res;  // 返回最终解码结果
    }
};

// ACM模式输入输出
int main(){
    ios::sync_with_stdio(false);  // 关闭同步，提高输入输出效率
    cin.tie(nullptr);  // 解除cin与cout的绑定，提高输入输出效率
    string s;  // 存储输入的编码字符串
    
    // 循环读取输入字符串
    while (cin >> s) {
        Solution solution;  // 创建Solution对象
        cout << solution.decodeString(s) << "\n";  // 输出解码后的结果
    }
    return 0;  // 程序正常结束
}

// 示例执行过程（以s="3[a]2[bc]"为例）：
// 
// 1. 初始状态：
//    s = "3[a]2[bc]"
//    countStack = []
//    resStack = []
//    res = ""
//    index = 0
// 
// 2. 遍历字符 '3'：
//    是数字，解析得到count = 3
//    countStack = [3]
//    index = 1
// 
// 3. 遍历字符 '['：
//    是左括号，将当前res入栈，重置res
//    resStack = [""]
//    res = ""
//    index = 2
// 
// 4. 遍历字符 'a'：
//    是普通字符，添加到res
//    res = "a"
//    index = 3
// 
// 5. 遍历字符 ']'：
//    是右括号，处理重复逻辑
//    temp = resStack.top() = ""
//    resStack = []
//    repeatTimes = countStack.top() = 3
//    countStack = []
//    重复3次"a"，得到temp = "" + "a" + "a" + "a" = "aaa"
//    res = "aaa"
//    index = 4
// 
// 6. 遍历字符 '2'：
//    是数字，解析得到count = 2
//    countStack = [2]
//    index = 5
// 
// 7. 遍历字符 '['：
//    是左括号，将当前res入栈，重置res
//    resStack = ["aaa"]
//    res = ""
//    index = 6
// 
// 8. 遍历字符 'b'：
//    是普通字符，添加到res
//    res = "b"
//    index = 7
// 
// 9. 遍历字符 'c'：
//    是普通字符，添加到res
//    res = "bc"
//    index = 8
// 
// 10. 遍历字符 ']'：
//     是右括号，处理重复逻辑
//     temp = resStack.top() = "aaa"
//     resStack = []
//     repeatTimes = countStack.top() = 2
//     countStack = []
//     重复2次"bc"，得到temp = "aaa" + "bc" + "bc" = "aaabcbc"
//     res = "aaabcbc"
//     index = 9
// 
// 11. 遍历结束，返回res = "aaabcbc"
// 
// 最终结果："aaabcbc"
//
// 示例2（以s="2[abc]3[cd]ef"为例）：
// 
// 1. 初始状态：
//    s = "2[abc]3[cd]ef"
//    countStack = []
//    resStack = []
//    res = ""
//    index = 0
// 
// 2. 遍历字符 '2'：
//    是数字，解析得到count = 2
//    countStack = [2]
//    index = 1
// 
// 3. 遍历字符 '['：
//    是左括号，将当前res入栈，重置res
//    resStack = [""]
//    res = ""
//    index = 2
// 
// 4. 遍历字符 'a', 'b', 'c'：
//    是普通字符，添加到res
//    res = "abc"
//    index = 5
// 
// 5. 遍历字符 ']'：
//    是右括号，处理重复逻辑
//    temp = resStack.top() = ""
//    resStack = []
//    repeatTimes = countStack.top() = 2
//    countStack = []
//    重复2次"abc"，得到temp = "" + "abc" + "abc" = "abcabc"
//    res = "abcabc"
//    index = 6
// 
// 6. 遍历字符 '3'：
//    是数字，解析得到count = 3
//    countStack = [3]
//    index = 7
// 
// 7. 遍历字符 '['：
//    是左括号，将当前res入栈，重置res
//    resStack = ["abcabc"]
//    res = ""
//    index = 8
// 
// 8. 遍历字符 'c', 'd'：
//    是普通字符，添加到res
//    res = "cd"
//    index = 10
// 
// 9. 遍历字符 ']'：
//    是右括号，处理重复逻辑
//    temp = resStack.top() = "abcabc"
//    resStack = []
//    repeatTimes = countStack.top() = 3
//    countStack = []
//    重复3次"cd"，得到temp = "abcabc" + "cd" + "cd" + "cd" = "abcabccdcdcd"
//    res = "abcabccdcdcd"
//    index = 11
// 
// 10. 遍历字符 'e', 'f'：
//     是普通字符，添加到res
//     res = "abcabccdcdcdef"
//     index = 13
// 
// 11. 遍历结束，返回res = "abcabccdcdcdef"
// 
// 最终结果："abcabccdcdcdef"
//
// 示例3（以s="10[a]"为例，展示多位数处理）：
// 
// 1. 初始状态：
//    s = "10[a]"
//    countStack = []
//    resStack = []
//    res = ""
//    index = 0
// 
// 2. 遍历字符 '1'：
//    是数字，开始解析数字
//    count = 0*10 + 1 = 1
//    index = 1
// 
// 3. 遍历字符 '0'：
//    是数字，继续解析数字
//    count = 1*10 + 0 = 10
//    index = 2
//    countStack = [10]
// 
// 4. 遍历字符 '['：
//    是左括号，将当前res入栈，重置res
//    resStack = [""]
//    res = ""
//    index = 3
// 
// 5. 遍历字符 'a'：
//    是普通字符，添加到res
//    res = "a"
//    index = 4
// 
// 6. 遍历字符 ']'：
//    是右括号，处理重复逻辑
//    temp = resStack.top() = ""
//    resStack = []
//    repeatTimes = countStack.top() = 10
//    countStack = []
//    重复10次"a"，得到temp = "" + "a"*10 = "aaaaaaaaaa"
//    res = "aaaaaaaaaa"
//    index = 5
// 
// 7. 遍历结束，返回res = "aaaaaaaaaa"
// 
// 最终结果："aaaaaaaaaa"
