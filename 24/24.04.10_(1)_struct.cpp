// 包含必要的头文件
#include <iostream>     // 用于输入输出
#include <sstream>      // 用于字符串流处理
#include <string>       // 用于字符串操作
#include <vector>       // 用于动态数组
#include <map>          // 用于映射/字典数据结构

using namespace std;

// 定义计费日志结构体
struct BillingLog {
    string id;          // 日志ID
    string customer_id; // 客户标识
    string factor;     // 计费因子
    int duration;      // 时长

    // 从字符串解析日志信息
    void parse(const string& str) {
        stringstream ss(str);
        string item;
        vector<string> items;
        
        while (getline(ss, item, ',')) {
            items.push_back(item);
        }
        
        if (items.size() >= 4) {
            id = items[0];
            customer_id = items[1];
            factor = items[2];
            duration = stoi(items[3]);
        }
    }
};

// 定义计费因子结构体
struct BillingFactor {
    string name;    // 因子名称
    int price;      // 单价

    // 从字符串解析计费因子信息
    void parse(const string& str) {
        stringstream ss(str);
        string item;
        vector<string> items;
        
        while (getline(ss, item, ',')) {
            items.push_back(item);
        }
        
        if (items.size() >= 2) {
            name = items[0];
            price = stoi(items[1]);
        }
    }
};

int main() {
    int n;
    cin >> n;  // 读取计费日志的数量

    // 读取并解析计费日志
    vector<BillingLog> logs(n);
    string str;
    for (int i = 0; i < n; i++) {
        cin >> str;
        logs[i].parse(str);
    }

    int m;
    cin >> m;  // 读取计费因子的数量

    // 读取并解析计费因子
    vector<BillingFactor> factors(m);
    string v;
    for (int j = 0; j < m; j++) {
        cin >> v;
        factors[j].parse(v);
    }

    // 创建计费因子价格映射
    map<string, int> factor_prices;
    for (const auto& factor : factors) {
        factor_prices[factor.name] = factor.price;
    }

    // 计算每个客户的费用
    map<string, map<string, int>> customer_usage;  // 客户ID -> {因子 -> 累计时长}
    
    // 处理计费日志
    for (const auto& log : logs) {
        if (log.duration >= 0 && log.duration <= 100) {  // 验证时长是否在有效范围内
            customer_usage[log.customer_id][log.factor] += log.duration;
        }
    }

    // 输出结果
    int customer_count = customer_usage.size();
    int current = 0;
    
    for (const auto& customer : customer_usage) {
        int total_fee = 0;
        current++;

        // 计算该客户的总费用
        for (const auto& usage : customer.second) {
            if (factor_prices.count(usage.first)) {
                total_fee += usage.second * factor_prices[usage.first];
            }
        }

        // 输出客户ID和总费用
        cout << customer.first << ',' << total_fee;
        if (current != customer_count) cout << endl;
    }

    return 0;
}