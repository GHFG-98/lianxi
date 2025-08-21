#include <iostream>
using namespace std;

class Solution {
public:
    // 计算从左上角到右下角的唯一路径数
    // 使用组合数学方法：路径总步数为(m-1)+(n-1)=m+n-2步，其中需要选择(m-1)步向下或(n-1)步向右
    // 因此路径数等于组合数C(m+n-2, m-1)
    int uniquePaths(int m, int n) {
        // 优化计算：选择较小的k值可以减少循环次数
        // 因为C(a,b)=C(a,a-b)，所以取min(m-1,n-1)作为k
        int k = m < n ? m - 1 : n - 1;
        long long res = 1; // 使用long long防止大数溢出
        
        // 计算组合数C(m+n-2, k)的迭代方法
        // 公式：C(N,k) = N*(N-1)*...*(N-k+1)/(1*2*...*k)
        for (int i = 1; i <= k; i++) {
            res = res * (m + n - 1 - i) / i; // 先乘后除避免分数
        }
        return (int)res;
    }
};

// 示例执行过程（以m=3，n=7为例）：
// 1. 输入m=3,n=7
// 2. 计算k=min(3-1,7-1)=2
// 3. 初始化res=1
// 4. 循环i=1到2：
//    4.1 i=1: res=1*(3+7-1-1)/1=8/1=8
//    4.2 i=2: res=8*(3+7-1-2)/2=8*7/2=28
// 5. 返回结果28

int main(){
    int m, n;
    // 读取输入的网格行数m和列数n
    while(cin >> m >> n){
        Solution sol;
        // 输出唯一路径数
        cout << sol.uniquePaths(m, n) << endl;
    }
    return 0;
}
