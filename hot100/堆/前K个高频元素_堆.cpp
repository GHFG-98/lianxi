#include <iostream>    // 包含输入输出流库
#include <vector>      // 包含向量容器库
#include <unordered_map>  // 包含哈希表库，用于频率统计
#include <queue>       // 包含优先队列库，用于实现堆
using namespace std;

// 题目要求：找出数组中出现频率前k高的元素
// 算法思想：使用哈希表统计频率，然后用最小堆维护前k个高频元素
// 时间复杂度：O(n log k)，其中n是数组长度
// 空间复杂度：O(n + k)，哈希表O(n)，堆O(k)

int main() {
    int n, k;  // n为数组长度，k为需要返回的高频元素个数
    cin >> n >> k;  // 从标准输入读取n和k
    vector<int> nums(n);  // 创建长度为n的整数数组
    unordered_map<int, int> freq;  // 创建哈希表，键为元素值，值为出现频率

    // 1. 读入数据，统计频率
    for (int i = 0; i < n; i++) {  // 遍历数组的每个元素
        cin >> nums[i];  // 读取数组元素
        freq[nums[i]]++;  // 元素出现频率加1，如果是第一次出现则初始化为1
    }

    // 2. 使用最小堆维护前 k 个频率高的元素
    // 定义最小堆，pair的第一个元素是频率，第二个元素是数值
    // greater<>表示按照pair的第一个元素从小到大排序（最小堆）
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> minHeap;
    
    // 遍历哈希表中的每个元素及其频率
    for (auto& [num, count] : freq) {
        minHeap.emplace(count, num);  // 将当前元素及其频率加入堆中
        if (minHeap.size() > k) minHeap.pop();  // 如果堆大小超过k，弹出堆顶（频率最小的元素）
    }

    // 3. 输出结果
    // 此时堆中保存的是频率最高的k个元素，但顺序是按照频率从小到大
    while (!minHeap.empty()) {  // 当堆不为空时
        cout << minHeap.top().second << " ";  // 输出堆顶元素的值（第二个元素）
        minHeap.pop();  // 弹出堆顶元素
    }
    return 0;
}

// 示例执行过程（以n=6, k=2, nums=[1,1,1,2,2,3]为例）：

// 1. 初始化：
//    - 读取n=6, k=2
//    - 创建数组nums=[1,1,1,2,2,3]
//    - 创建空哈希表freq

// 2. 统计频率：
//    - 遍历nums，得到freq={1:3, 2:2, 3:1}，表示1出现3次，2出现2次，3出现1次

// 3. 使用最小堆找出前k个高频元素：
//    - 创建空的最小堆minHeap
//    - 处理freq中的元素：
//      a. 处理(1,3)：将(3,1)加入堆，minHeap=[(3,1)]
//      b. 处理(2,2)：将(2,2)加入堆，minHeap=[(2,2), (3,1)]（堆顶是频率较小的(2,2)）
//      c. 处理(3,1)：将(1,3)加入堆，minHeap=[(1,3), (3,1), (2,2)]，堆大小超过k=2，弹出堆顶(1,3)，minHeap=[(2,2), (3,1)]

// 4. 输出结果：
//    - 弹出minHeap堆顶(2,2)，输出2
//    - 弹出minHeap堆顶(3,1)，输出1
//    - 最终输出："2 1"

// 注意：由于我们是按照频率从小到大输出，所以先输出频率较低的2，再输出频率较高的1
// 如果要按照频率从高到低输出，可以将结果存入数组后反转，或使用最大堆
