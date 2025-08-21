#include <iostream>  // 包含输入输出流库
#include <stack>     // 包含栈库
#include <string>    // 包含字符串库

using namespace std;  // 使用标准命名空间

/**
 * 最小栈实现
 * 
 * 题目要求：设计一个支持 push、pop、top 操作，并能在常数时间内检索到最小元素的栈
 * 
 * 算法思想：使用两个栈，一个存储数据，另一个存储当前最小值
 * 时间复杂度：所有操作均为 O(1)
 * 空间复杂度：O(n)，其中 n 是栈中元素的个数
 */
class Solution {
public:
    class MinStack {
    private:
        stack<int> dataStack;  // 数据栈，存储所有元素
        stack<int> minStack;   // 最小值栈，存储当前最小值
    public:
        /** 初始化栈 */
        MinStack() {}  // 构造函数，初始化两个空栈

        /** 
         * 压入元素
         * 将元素压入数据栈，同时维护最小值栈
         * 如果最小值栈为空或当前元素小于等于最小值栈顶元素，则将当前元素也压入最小值栈
         */
        void push(int val) {
            dataStack.push(val);  // 将元素压入数据栈
            // 如果最小值栈为空或当前元素小于等于最小值栈顶元素，则将当前元素也压入最小值栈
            if (minStack.empty() || val <= minStack.top()) {
                minStack.push(val);  // 将当前元素压入最小值栈
            }
        }

        /** 
         * 弹出栈顶元素
         * 弹出数据栈顶元素，同时维护最小值栈
         * 如果弹出的元素等于最小值栈顶元素，则最小值栈也需要弹出栈顶元素
         */
        void pop() {
            if (!dataStack.empty()) {  // 确保数据栈不为空
                // 如果弹出的元素等于最小值栈顶元素，则最小值栈也需要弹出栈顶元素
                if (dataStack.top() == minStack.top()) {
                    minStack.pop();  // 弹出最小值栈顶元素
                }
                dataStack.pop();  // 弹出数据栈顶元素
            }
        }

        /** 
         * 获取栈顶元素
         * 返回数据栈的栈顶元素，不改变栈的状态
         */
        int top() {
            return dataStack.top();  // 返回数据栈的栈顶元素
        }

        /** 
         * 获取最小元素
         * 返回最小值栈的栈顶元素，即当前栈中的最小值
         */
        int getMin() {
            return minStack.top();  // 返回最小值栈的栈顶元素
        }
    };
};

// ACM模式输入输出
int main() {
    int n;  // 操作次数
    cin >> n;  // 读取操作次数
    cin.ignore();  // 忽略换行符

    Solution::MinStack stack;  // 创建最小栈对象
    string command;  // 存储命令
    while (n--) {  // 循环处理每个操作
        getline(cin, command);  // 读取一行作为命令
        if (command.substr(0, 4) == "push") {  // 如果是push命令
            int val = stoi(command.substr(5));  // 提取要压入的值
            stack.push(val);  // 调用push方法
        } else if (command == "pop") {  // 如果是pop命令
            stack.pop();  // 调用pop方法
        } else if (command == "top") {  // 如果是top命令
            cout << stack.top() << endl;  // 输出栈顶元素
        } else if (command == "getMin") {  // 如果是getMin命令
            cout << stack.getMin() << endl;  // 输出最小元素
        }
    }
    return 0;  // 程序正常结束
}

// 示例执行过程（以n=5为例）：
// 
// 假设输入：
// 5
// push -2
// push 0
// push -3
// getMin
// pop
// top
// getMin
// 
// 1. 初始状态：
//    dataStack = []
//    minStack = []
// 
// 2. 执行 push -2：
//    dataStack = [-2]  // 将-2压入数据栈
//    minStack = [-2]   // 最小值栈为空，将-2压入最小值栈
// 
// 3. 执行 push 0：
//    dataStack = [-2, 0]  // 将0压入数据栈
//    minStack = [-2]      // 0不小于最小值栈顶元素-2，不压入最小值栈
// 
// 4. 执行 push -3：
//    dataStack = [-2, 0, -3]  // 将-3压入数据栈
//    minStack = [-2, -3]      // -3小于最小值栈顶元素-2，将-3压入最小值栈
// 
// 5. 执行 getMin：
//    返回最小值栈顶元素：-3
//    输出：-3
// 
// 6. 执行 pop：
//    弹出数据栈顶元素-3
//    由于-3等于最小值栈顶元素，也弹出最小值栈顶元素
//    dataStack = [-2, 0]
//    minStack = [-2]
// 
// 7. 执行 top：
//    返回数据栈顶元素：0
//    输出：0
// 
// 8. 执行 getMin：
//    返回最小值栈顶元素：-2
//    输出：-2
// 
// 最终状态：
//    dataStack = [-2, 0]
//    minStack = [-2]
