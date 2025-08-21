#include <iostream>  // 包含输入输出流库
#include <vector>   // 包含vector容器库

using namespace std;  // 使用标准命名空间

// Solution类用于实现移动零算法
class Solution {
public:
    // moveZeroes函数：将数组中的所有0移动到末尾，同时保持非零元素的相对顺序
    // 参数：nums - 输入的整数数组，通过引用传递以便直接修改原数组
    void moveZeroes(vector<int>& nums) {
        int i = 0;  // i指针用于记录当前应该存放非零元素的位置
        
        // 使用双指针技巧：i指针记录非零元素存放位置，j指针用于遍历数组
        for (int j = 0; j < nums.size(); j++) {  // j指针遍历整个数组
            if (nums[j] != 0) {  // 当找到非零元素时
                swap(nums[i], nums[j]);  // 将非零元素交换到前面i指针的位置
                i++;  // i指针向后移动，指向下一个可能存放非零元素的位置
            }
            // 如果nums[j]为0，则不进行交换，j继续向后遍历
        }
};

int main() {
    int n;  // 定义变量n用于存储数组长度
    cin >> n;  // 从标准输入读取数组长度
    vector<int> nums(n);  // 创建大小为n的整数vector数组
    
    // 读取n个整数到数组中
    for (int i = 0; i < n; i++) {
        cin >> nums[i];  // 逐个读取数组元素
    }

    Solution solution;  // 创建Solution类的实例
    solution.moveZeroes(nums);  // 调用moveZeroes函数处理数组

    // 输出处理后的数组
    for (int i = 0; i < n; i++) {
        cout << nums[i] << (i < n - 1 ? " " : "");  // 输出数组元素，元素间用空格分隔，最后一个元素后不加空格
    }
    return 0;  // 程序正常结束
}
