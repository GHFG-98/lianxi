#include <iostream>  // 包含输入输出流库
#include <queue>     // 包含优先队列库，用于实现堆
#include <iomanip>   // 包含输入输出控制库，用于设置输出精度
using namespace std;

// 题目要求：设计一个支持添加数字和查找中位数的数据结构
// 算法思想：使用双堆法。一个大顶堆（left）存储较小的一半数字，一个小顶堆（right）存储较大的一半数字。
//          保持两个堆的大小平衡（相差不超过1），并且大顶堆的所有元素小于等于小顶堆的所有元素。
// 时间复杂度：addNum O(log n), findMedian O(1)
// 空间复杂度：O(n)，n为数据流中的数字个数

class MedianFinder {
    // left: 大顶堆，存储数据流中较小的一半数字
    // 堆顶是较小一半数字中的最大值
    priority_queue<int> left;
    
    // right: 小顶堆，存储数据流中较大的一半数字
    // 堆顶是较大一半数字中的最小值
    priority_queue<int, vector<int>, greater<int>> right;

public:
    // 向数据结构中添加一个整数 num
    void addNum(int num) {
        // 1. 先将新数字加入大顶堆 left
        left.push(num);
        
        // 2. 为了维持 left 中所有元素 <= right 中所有元素的性质，
        //    将 left 的堆顶（最大值）移动到小顶堆 right
        right.push(left.top());
        left.pop();

        // 3. 调整两个堆的大小，保持平衡
        //    始终保持 left.size() >= right.size()，且相差不超过1
        //    如果 right 的大小超过 left，则将 right 的堆顶（最小值）移动到 left
        if (right.size() > left.size()) {
            left.push(right.top());
            right.pop();
        }
        // 经过这三步，保证了：
        // - left 中的所有元素 <= right 中的所有元素
        // - left.size() == right.size() 或 left.size() == right.size() + 1
    }

    // 返回当前数据流的中位数
    double findMedian() {
        // 如果元素总数为奇数，中位数在大顶堆 left 的堆顶
        if (left.size() > right.size()) return left.top();
        // 如果元素总数为偶数，中位数是两个堆顶元素的平均值
        return (left.top() + right.top()) / 2.0;
    }
};

int main() {
    int q; // 操作次数
    cin >> q; // 读取操作次数
    MedianFinder mf; // 创建 MedianFinder 对象

    while (q--) { // 循环执行 q 次操作
        string op; // 操作类型 ("add" 或 "median")
        cin >> op; // 读取操作类型
        if (op == "add") { // 如果是添加操作
            int x; // 要添加的数字
            cin >> x; // 读取要添加的数字
            mf.addNum(x); // 调用 addNum 方法添加数字
        } else if (op == "median") { // 如果是查找中位数操作
            // 输出中位数，保留一位小数
            cout << fixed << setprecision(1) << mf.findMedian() << endl;
        }
    }
    return 0;
}

// 示例执行过程（按顺序添加 1, 2, 3）：

// 1. addNum(1):
//    - left.push(1)        -> left=[1]
//    - right.push(left.top()=1), left.pop() -> left=[], right=[1]
//    - right.size() > left.size() -> left.push(right.top()=1), right.pop() -> left=[1], right=[]
//    - 状态：left=[1], right=[]
//    - findMedian() -> 1.0

// 2. addNum(2):
//    - left.push(2)        -> left=[2, 1]
//    - right.push(left.top()=2), left.pop() -> left=[1], right=[2]
//    - right.size() == left.size() -> 无需调整
//    - 状态：left=[1], right=[2]
//    - findMedian() -> (1 + 2) / 2.0 = 1.5

// 3. addNum(3):
//    - left.push(3)        -> left=[3, 1]
//    - right.push(left.top()=3), left.pop() -> left=[1], right=[2, 3]
//    - right.size() > left.size() -> left.push(right.top()=2), right.pop() -> left=[2, 1], right=[3]
//    - 状态：left=[2, 1], right=[3]
//    - findMedian() -> left.top() = 2.0

// 最终状态（添加1, 2, 3后）：left=[2, 1], right=[3], 中位数为 2.0
