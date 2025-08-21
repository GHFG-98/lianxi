#include <iostream>  // 包含输入输出流库，用于cin和cout
#include <vector>    // 包含向量库，用于存储价格序列
#include <algorithm> // 包含算法库，用于min和max函数
#include <climits>   // 包含整型限制库，用于INT_MAX
using namespace std; // 使用标准命名空间，简化代码

// 题目要求：给定一个数组 prices ，它的第 i 个元素 prices[i] 表示一支给定股票第 i 天的价格。
//          你只能选择 某一天 买入这只股票，并选择在 未来的某一个不同的日子 卖出该股票。
//          设计一个算法来计算你所能获取的最大利润。
// 算法思想：贪心算法。遍历价格数组，在每一天：
//          1. 记录到目前为止遇到的最低价格（买入时机）。
//          2. 计算如果在今天卖出，相对于之前的最低买入价能获得的最大利润。
// 时间复杂度：O(n)，只需要遍历一次价格数组。
// 空间复杂度：O(1)，只需要常数个额外变量。

// 定义 Solution 类，封装最大利润计算函数
class Solution {
public:
    // 计算最大利润函数
    // 参数: prices - 一个包含每日股票价格的整数向量
    // 返回: 可以获得的最大利润
    int maxProfit(vector<int>& prices) {
        // 初始化 minPrice 为整型的最大值，确保任何实际价格都会比它小
        int minPrice = INT_MAX; 
        // 初始化 maxProfit 为 0，因为如果不交易，利润就是0
        int maxProfit = 0;      
        // 遍历价格向量中的每一个价格
        for (int i = 0; i < prices.size(); i++) {
            // 更新 minPrice：比较当前的 minPrice 和当天的价格 prices[i]，取较小者
            // 这代表着我们在寻找历史最低买入点
            minPrice = min(minPrice, prices[i]);
            // 更新 maxProfit：比较当前的 maxProfit 和 (当天价格 prices[i] - minPrice) 的差值，取较大者
            // 这代表着我们在计算如果今天卖出，相对于历史最低买入价，能获得的最大利润是多少
            maxProfit = max(maxProfit, prices[i] - minPrice);
        }
        // 遍历结束后，maxProfit 中存储的就是整个时间段内的最大利润
        return maxProfit;
    }
};

// 主函数，程序的入口点
int main(){
    vector<int> prices; // 创建一个空的整数向量，用于存储输入的股票价格
    int price;          // 临时变量，用于存储每次读取的价格
    // 使用 while 循环和 cin 读取所有通过标准输入提供的价格，直到输入结束 (例如 EOF)
    while (cin >> price) {
        // 将读取到的价格添加到 prices 向量的末尾
        prices.push_back(price);
    }
    Solution sol; // 创建 Solution 类的一个实例（对象）
    // 调用 sol 对象的 maxProfit 方法，传入价格向量 prices
    // 并将返回的最大利润输出到标准输出
    cout << sol.maxProfit(prices) << endl;
    // 程序正常结束，返回 0
    return 0;
}

// 示例执行过程（以 prices = [7, 1, 5, 3, 6, 4] 为例）：

// 1. 初始化：minPrice = INT_MAX, maxProfit = 0

// 2. 遍历 i = 0, price = 7:
//    - minPrice = min(INT_MAX, 7) = 7
//    - maxProfit = max(0, 7 - 7) = 0
//    - 状态：minPrice = 7, maxProfit = 0

// 3. 遍历 i = 1, price = 1:
//    - minPrice = min(7, 1) = 1
//    - maxProfit = max(0, 1 - 1) = 0
//    - 状态：minPrice = 1, maxProfit = 0

// 4. 遍历 i = 2, price = 5:
//    - minPrice = min(1, 5) = 1
//    - maxProfit = max(0, 5 - 1) = 4
//    - 状态：minPrice = 1, maxProfit = 4

// 5. 遍历 i = 3, price = 3:
//    - minPrice = min(1, 3) = 1
//    - maxProfit = max(4, 3 - 1) = 4
//    - 状态：minPrice = 1, maxProfit = 4

// 6. 遍历 i = 4, price = 6:
//    - minPrice = min(1, 6) = 1
//    - maxProfit = max(4, 6 - 1) = 5
//    - 状态：minPrice = 1, maxProfit = 5

// 7. 遍历 i = 5, price = 4:
//    - minPrice = min(1, 4) = 1
//    - maxProfit = max(5, 4 - 1) = 5
//    - 状态：minPrice = 1, maxProfit = 5

// 8. 循环结束，返回 maxProfit = 5

// 最终输出：5
