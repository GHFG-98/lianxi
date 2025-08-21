#include<bits/stdc++.h>

using namespace std;

typedef pair<int, int> PII;
#define x first
#define y second

void solve() {
    int m, n, x;
    cin >> m >> n >> x; // 读取座位数、站点数和乘客数
    vector<PII> a(x); // 存储每个乘客的上下车站点
    for (int i = 0; i < x; ++i) {
        cin >> a[i].x >> a[i].y; // 读取乘客的上下车站点
    }
    
    int ans = 0; // 用于记录最大座位利用数
    for (int i = 0; i < (1 << x); ++i) { // 枚举所有可能的乘客组合
        vector<int> cnt(n, 0); // 记录每个站点的乘客数量
        bool ok = true; // 用于标记当前组合是否合法
        int res = 0; // 当前组合的座位利用数
        
        // 遍历所有乘客
        for (int j = 0; ok && j < x; ++j) {
            if (i >> j & 1) { // 如果第 j 位乘客选择乘坐
                // 记录该乘客在上下车站点之间的乘客数量
                for (int k = a[j].x; ok && k < a[j].y; ++k) {
                    ++cnt[k]; // 增加对应站点的乘客数量
                }
                res += a[j].y - a[j].x; // 计算当前乘客的座位利用数
            }
        }

        // 检查是否有站点的乘客数量超过座位数
        for (int j = 0; j < n; ++j) {
            if (cnt[j] > m) { // 超过座位数，不合法
                ok = false;
                break;
            }
        }

        // 更新最大利用数
        if (ok) ans = max(ans, res);
    }
    
    cout << ans << endl; // 输出最大座位利用数
}

signed main() {
    solve(); // 调用解题函数
}

