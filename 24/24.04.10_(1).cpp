// 包含必要的头文件
#include <iostream>     // 用于输入输出
#include <sstream>      // 用于字符串流处理
#include <string>       // 用于字符串操作
#include <vector>       // 用于动态数组
#include <map>          // 用于映射/字典数据结构

using namespace std;

int main() {
    int n; 
    cin >> n;  // 读取计费日志的数量
    map<string, map<string, int>> mp;  // 创建嵌套map，外层key为客户标识，内层key为计费因子，value为累计时长
    string str;
    vector<vector<string>> table(n, vector<string>());  // 创建二维字符串数组，存储所有日志记录

    // 读取计费日志，每条日志包含多个字段，用逗号分隔
    for (int i = 0; i < n; i++) {
        cin >> str;  // 读取一行日志
        stringstream s(str);  // 创建字符串流，用于分割字符串
        string line;
        while (getline(s, line, ',')) {  // 按逗号分割字符串
            table[i].push_back(line);  // 将分割后的字段存入table数组
        }
    }

    int m; 
    cin >> m;  // 读取计费因子的数量
    map<string, int> value;  // 创建map存储计费因子及其单价
    string v;
    vector<vector<string>> table1(m, vector<string>());  // 创建二维字符串数组，存储计费因子信息

    // 读取计费因子信息，每个因子包含名称和单价，用逗号分隔
    for (int j = 0; j < m; j++) {
        cin >> v;  // 读取一行计费因子信息
        stringstream ss(v);  // 创建字符串流
        string line;
        while (getline(ss, line, ',')) {  // 按逗号分割字符串
            table1[j].push_back(line);  // 将分割后的字段存入table1数组
        }
    }

    // 处理计费日志，计算每个客户的各个计费因子的累计时长
    for (int i = 0; i < n; i++) {
        int cur = stoi(table[i][3]);  // 将时长字符串转换为整数
        if (cur >= 0 && cur <= 100) {  // 验证时长是否在有效范围内（0-100）
            mp[table[i][1]][table[i][2]] += cur;  // 累加有效时长到对应客户的对应计费因子
        } else {
            mp[table[i][1]][table[i][2]] += 0;  // 无效时长记为0
        }
    }

    // 处理计费因子的单价信息
    for (int j = 0; j < m; j++) {
        value[table1[j][0]] = stoi(table1[j][1]);  // 将单价字符串转换为整数并存储
    }

    int num = mp.size();  // 获取客户总数
    int t = 0;  // 用于控制输出格式的计数器
    // 计算并输出每个客户的总费用
    for (auto &m : mp) {  // 遍历每个客户
        int res = 0;  // 存储当前客户的总费用
        t++;
        for (auto &p : m.second) {  // 遍历该客户的所有计费因子
            if (value.count(p.first)) {  // 检查该计费因子是否有对应的单价
                res += p.second * value[p.first];  // 计算费用：时长 * 单价
            }
        }
        cout << m.first << ',' << res;  // 输出客户标识和总费用
        if (t != num) cout << endl;  // 如果不是最后一个客户，输出换行符
    }
    return 0;
}

