#include <iostream>
#include <vector>
#include <climits>
using namespace std;

/*
 * 测试用例覆盖问题：
 * 给定n个测试用例和m个模块，每个测试用例可能覆盖某些模块。
 * 目标是找到最少数量的测试用例，使得所有模块都被覆盖。
 * 使用位运算来高效处理覆盖关系。
 */

int main(){
    int n, m;
    cin >> n >> m;  // n: 用例总数, m: 模块总数
    
    vector<int> tests(n, 0);
    // 将每个用例读入并转换为位掩码表示
    // 每个测试用例用一个整数表示，其二进制位表示是否覆盖对应模块
    // 例如：若一个测试用例覆盖模块0和模块2，其位掩码为 101（二进制）
    for (int i = 0; i < n; i++){
        int mask = 0;
        for (int j = 0; j < m; j++){
            int x;
            cin >> x;
            if(x == 1){
                mask |= (1 << j);  // 将第j位置为1，表示覆盖了第j个模块
            }
        }
        tests[i] = mask;
    }
    
    // 目标掩码：所有模块都被覆盖
    // 例如：若有3个模块，目标掩码为 111（二进制）= 7（十进制）
    int target = (1 << m) - 1;
    int ans = INT_MAX;
    
    // 枚举所有可能的用例集合（子集）
    // 使用二进制数表示选择状态：0表示不选，1表示选
    for(int s = 0; s < (1 << n); s++){
        int unionMask = 0;  // 当前选择的所有用例的覆盖情况
        int cnt = 0;        // 选择的用例数量
        // 对于子集中的每个用例，将其覆盖集合合并
        for(int i = 0; i < n; i++){
            if(s & (1 << i)){  // 检查第i位是否为1（是否选择第i个用例）
                unionMask |= tests[i];  // 用位或运算合并覆盖情况
                cnt++;
            }
        }
        // 若当前子集能够覆盖所有模块，则更新答案
        // unionMask == target 表示所有需要的模块都被覆盖
        if(unionMask == target){
            ans = min(ans, cnt);
        }
    }
    
    // 如果没有满足覆盖所有模块的子集，则返回-1
    cout << (ans == INT_MAX ? -1 : ans) << endl;
    
    return 0;
}

