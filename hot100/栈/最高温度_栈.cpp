#include <iostream>  // 包含输入输出流库
#include <vector>    // 包含向量容器库
#include <stack>     // 包含栈容器库
using namespace std;  // 使用标准命名空间

/**
 * 每日温度问题
 * 
 * 题目要求：给定一个整数数组 temperatures，表示每天的温度，返回一个数组 answer，
 * 其中 answer[i] 是指在第 i 天之后，才会有更高温度的天数。如果气温在这之后都不会升高，请在该位置用 0 来代替。
 * 
 * 算法思想：使用单调栈（递减栈）来解决问题
 * 时间复杂度：O(n)，其中n是温度数组的长度
 * 空间复杂度：O(n)，最坏情况下栈会存储所有温度的下标
 */
class Solution {
public:
    // 计算每天需要等待的天数才能遇到更高温度
    vector<int> dailyTemperatures(vector<int>& temperatures) {
        int n = temperatures.size();  // 获取温度数组的长度
        vector<int> answer(n, 0);     // 初始化结果数组，全部填充为0
        stack<int> st;                // 创建栈，用于存储温度的下标（而非温度值本身）

        // 从左到右遍历温度数组
        for (int i = 0; i < n; i++) {
            // 当栈不为空，且当前温度大于栈顶下标对应的温度时
            // 说明找到了一个更高温度的天，可以更新结果
            while (!st.empty() && temperatures[i] > temperatures[st.top()]) {
                int idx = st.top();           // 获取栈顶元素（较低温度的下标）
                st.pop();                     // 弹出栈顶元素
                answer[idx] = i - idx;        // 计算天数差，即等待的天数
            }
            st.push(i);  // 将当前温度的下标压入栈中
        }
        return answer;  // 返回结果数组
    }
};

// ACM模式输入输出
int main() {
    vector<int> temperatures;  // 存储输入的温度数组
    int temp;                  // 临时变量，用于读取每个温度
    
    // 循环读取输入的温度值
    while (cin >> temp) {
        temperatures.push_back(temp);  // 将读取的温度添加到数组末尾
    }
    
    Solution sol;                                // 创建Solution对象
    vector<int> result = sol.dailyTemperatures(temperatures);  // 调用函数计算结果
    
    // 输出结果数组
    for (int i = 0; i < result.size(); i++) {
        cout << result[i];                     // 输出当前位置的结果
        if(i < result.size() - 1) cout << " ";  // 如果不是最后一个元素，输出空格分隔
    }
    return 0;  // 程序正常结束
}

// 示例执行过程（以temperatures=[73,74,75,71,69,72,76,73]为例）：
// 
// 1. 初始状态：
//    temperatures = [73,74,75,71,69,72,76,73]
//    answer = [0,0,0,0,0,0,0,0]
//    st = []
//    i = 0
// 
// 2. i=0, temperatures[0]=73：
//    栈为空，直接将下标0入栈
//    st = [0]
// 
// 3. i=1, temperatures[1]=74：
//    74 > temperatures[st.top()]=73，找到了更高温度
//    idx = 0, st = []
//    answer[0] = 1 - 0 = 1（第0天后1天遇到更高温度）
//    将下标1入栈，st = [1] 
// 
// 4. i=2, temperatures[2]=75：
//    75 > temperatures[st.top()]=74，找到了更高温度
//    idx = 1, st = []
//    answer[1] = 2 - 1 = 1（第1天后1天遇到更高温度）
//    将下标2入栈，st = [2]
// 
// 5. i=3, temperatures[3]=71：
//    71 < temperatures[st.top()]=75，没有找到更高温度
//    直接将下标3入栈，st = [2,3]
// 
// 6. i=4, temperatures[4]=69：
//    69 < temperatures[st.top()]=71，没有找到更高温度
//    直接将下标4入栈，st = [2,3,4]
// 
// 7. i=5, temperatures[5]=72：
//    72 > temperatures[st.top()]=69，找到了更高温度
//    idx = 4, st = [2,3]
//    answer[4] = 5 - 4 = 1（第4天后1天遇到更高温度）
//    
//    72 > temperatures[st.top()]=71，继续找到更高温度
//    idx = 3, st = [2]
//    answer[3] = 5 - 3 = 2（第3天后2天遇到更高温度）
//    
//    72 < temperatures[st.top()]=75，没有找到更高温度
//    将下标5入栈，st = [2,5]
// 
// 8. i=6, temperatures[6]=76：
//    76 > temperatures[st.top()]=72，找到了更高温度
//    idx = 5, st = [2]
//    answer[5] = 6 - 5 = 1（第5天后1天遇到更高温度）
//    
//    76 > temperatures[st.top()]=75，继续找到更高温度
//    idx = 2, st = []
//    answer[2] = 6 - 2 = 4（第2天后4天遇到更高温度）
//    
//    将下标6入栈，st = [6]
// 
// 9. i=7, temperatures[7]=73：
//    73 < temperatures[st.top()]=76，没有找到更高温度
//    直接将下标7入栈，st = [6,7]
// 
// 10. 遍历结束，最终结果：
//     answer = [1,1,4,2,1,1,0,0]
//     解释：
//     - 第0天(73)需要等待1天才能遇到更高温度74
//     - 第1天(74)需要等待1天才能遇到更高温度75
//     - 第2天(75)需要等待4天才能遇到更高温度76
//     - 第3天(71)需要等待2天才能遇到更高温度72
//     - 第4天(69)需要等待1天才能遇到更高温度72
//     - 第5天(72)需要等待1天才能遇到更高温度76
//     - 第6天(76)之后没有更高温度，所以是0
//     - 第7天(73)之后没有更高温度，所以是0
