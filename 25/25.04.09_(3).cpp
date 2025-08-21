#include <iostream>
#include <vector>
using namespace std;
 
// 取模运算的模数，用于防止数值溢出
const int MOD = 1000000007;
 
/*
 * 树状数组（Binary Indexed Tree，简称BIT）实现
 * 特点：
 * 1. 可以在O(logn)时间内完成单点修改和区间查询
 * 2. 空间效率高，只需要O(n)的额外空间
 * 3. 实现简单，基于数的二进制表示
 */
struct BIT {
    vector<int> tree;  // 存储树状数组的数组
    int n;             // 数组大小
    
    // 构造函数：初始化大小为n的树状数组
    BIT(int n): n(n), tree(n+1, 0) {}
    
    /*
     * 更新操作：在位置idx上加上值val
     * idx & -idx 是lowbit运算，用于获取idx的最低位1
     * 例如：idx = 6 (二进制110)，则idx & -idx = 2 (二进制10)
     * 时间复杂度：O(logn)
     */
    void update(int idx, int val) {
        for(; idx <= n; idx += idx & -idx)
            tree[idx] += val;
    }
    
    /*
     * 查询操作：计算从1到idx的前缀和
     * 通过不断去除最低位1来向上查询
     * 时间复杂度：O(logn)
     */
    int query(int idx) {
        int sum = 0;
        for(; idx > 0; idx -= idx & -idx)
            sum += tree[idx];
        return sum;
    }
};
 
int main(){
    // 优化输入输出速度
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    // 读取矩阵大小和矩阵元素
    int N;
    cin >> N;
    vector<vector<int>> matrix(N, vector<int>(N));
    for (int i = 0; i < N; i++){
        for (int j = 0; j < N; j++){
            cin >> matrix[i][j];
        }
    }
    
    /*
     * 螺旋遍历矩阵
     * 算法思路：
     * 1. 使用四个边界变量(top,bottom,left,right)控制遍历范围
     * 2. 按照顺时针方向：右→下→左→上 的顺序遍历
     * 3. 每完成一个方向的遍历后，收缩对应的边界
     * 4. 当边界交叉时结束遍历
     * 时间复杂度：O(N^2)，每个元素只访问一次
     */
    vector<int> spiral;
    int top = 0, bottom = N - 1;    // 上下边界
    int left = 0, right = N - 1;    // 左右边界
    while(top <= bottom && left <= right) {
        // 1. 从左到右遍历顶部行
        for(int j = left; j <= right; j++){
            spiral.push_back(matrix[top][j]);
        }
        top++;  // 收缩上边界
        if(top > bottom) break;
        
        // 2. 从上到下遍历右侧列
        for(int i = top; i <= bottom; i++){
            spiral.push_back(matrix[i][right]);
        }
        right--;  // 收缩右边界
        if(left > right) break;
        
        // 3. 从右到左遍历底部行
        for(int j = right; j >= left; j--){
            spiral.push_back(matrix[bottom][j]);
        }
        bottom--;  // 收缩下边界
        if(top > bottom) break;
        
        // 4. 从下到上遍历左侧列
        for(int i = bottom; i >= top; i--){
            spiral.push_back(matrix[i][left]);
        }
        left++;  // 收缩左边界
    }
    
    /*
     * 使用树状数组统计逆序对数量
     * 算法思路：
     * 1. 对于每个元素x，计算在它之前的元素中有多少个大于x的数
     * 2. 使用树状数组维护已经遍历过的数的计数
     * 3. 对于当前元素x：
     *    - query(x)返回≤x的数的个数
     *    - i表示当前位置，即已经遍历的总数
     *    - 因此(i - query(x))就是前面大于x的数的个数
     * 时间复杂度：O(nlogn)，其中n=N^2
     */
    int size = spiral.size();
    BIT bit(N * N);  // 创建大小为N*N的树状数组
    long long inversions = 0;  // 记录逆序对数量
    
    // 遍历螺旋序列，统计每个元素的逆序对数量
    for (int i = 0; i < size; i++){
        int x = spiral[i];
        // 当前位置i减去小于等于x的数的个数，得到大于x的数的个数
        inversions = (inversions + (i - bit.query(x))) % MOD;
        bit.update(x, 1);  // 将当前数加入树状数组
    
    cout << inversions % MOD << "\n";
    return 0;
}
