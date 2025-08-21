#include <iostream>    // 用于输入输出流操作
#include <vector>     // 用于使用vector动态数组
#include <algorithm>  // 用于使用sort函数进行排序

using namespace std;

class Solution {
public:
    // 合并重叠区间的主函数
    // 参数：intervals - 输入的区间数组，每个区间包含起点和终点
    // 返回值：合并后的区间数组
    vector<vector<int>> merge(vector<vector<int>>& intervals) {
        // 用于存储合并后的区间结果
        vector<vector<int>> merged;
        
        // 处理边界情况：如果输入为空，直接返回空结果
        if (intervals.empty()) return merged;

        // 第一步：按照区间的起点进行排序
        // 排序后，相邻的区间更容易判断是否重叠
        sort(intervals.begin(), intervals.end());

        // 第二步：遍历排序后的区间，进行合并操作
        for (auto& interval : intervals) {
            // 情况1：当merged为空，或当前区间与merged中最后一个区间不重叠时
            // 不重叠的条件：当前区间的起点 > merged最后区间的终点
            if (merged.empty() || merged.back()[1] < interval[0]) {
                // 直接将当前区间加入结果集
                merged.push_back(interval);
            } else {
                // 情况2：当前区间与merged最后一个区间重叠
                // 更新merged最后一个区间的终点为两个区间终点的较大值
                // 例如：merged最后区间[1,3]，当前区间[2,6]，合并后变成[1,6]
                merged.back()[1] = max(merged.back()[1], interval[1]);
            }
        }
        return merged;  // 返回合并后的区间数组
    }
};

int main() {
    // 声明变量n用于存储区间的数量
    int n;
    cin >> n;  // 从标准输入读取区间数量
    
    // 创建二维vector数组，大小为n×2
    // 每个子数组包含两个元素：区间的起点和终点
    vector<vector<int>> intervals(n, vector<int>(2));

    // 读取n个区间的起点和终点
    for (int i = 0; i < n; i++) {
        cin >> intervals[i][0] >> intervals[i][1];  // 读取每个区间的两个端点
    }

    // 创建Solution对象并调用merge方法进行区间合并
    Solution solution;
    vector<vector<int>> result = solution.merge(intervals);

    // 输出合并后的区间结果
    // 使用范围for循环遍历结果数组
    for (auto& interval : result) {
        // 输出每个合并后区间的起点和终点
        cout << interval[0] << " " << interval[1] << endl;
    }
    
    return 0;  // 程序正常结束
}
