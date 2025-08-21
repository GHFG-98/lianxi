#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

// 定义一个结构体来封装每个字符串的相关信息
struct StringInfo {
    int index;          // 字符串的原始索引
    int one_count;      // '1'的数量
    int max_con;        // 最大连续'1'的长度
    vector<int> zeros;  // '0'的位置列表

    // 自定义排序规则
    bool operator<(const StringInfo& other) const {
        if (one_count != other.one_count) 
            return one_count > other.one_count;  // 按照'1'的数量降序排序
        if (max_con != other.max_con) 
            return max_con > other.max_con;  // 按照连续'1'的最大长度降序排序
        if (zeros != other.zeros) {
        	for(int i=0;i<zeros.size();i++){
        		if(zeros[i] < other.zeros[i]){
        			return false;
				}else if(zeros[i] > other.zeros[i]){
					return true;
				}
			}	
		}
        return index < other.index;  // 最后按照原始索引升序排序
    }
};

int main() {
    int n, m;
    cin >> n >> m;  // 读取n和m的值

    vector<StringInfo> infos(n);  // 存储每个字符串的信息

    for (int i = 0; i < n; ++i) {
        string s;
        cin >> s;  // 读取每个字符串

        StringInfo info;
        info.index = i;  // 记录字符串的原始索引
        info.one_count = 0;
        info.max_con = 0;

        // 计算'1'的数量和'0'的位置
        for (int j = 0; j < m; ++j) {
            if (s[j] == '1') {
                info.one_count++;
            } else {
                info.zeros.push_back(j);
            }
        }

        // 计算连续'1'的最大长度
        int j = 0;
        while (j < m) {
            if (s[j] == '0') {
                j++;
                continue;  // 跳过'0'
            }
            int k = j + 1;
            while (k < m && s[k] == '1') {
                k++;
            }
            info.max_con = max(info.max_con, k - j);  // 更新最大长度
            j = k;
        }

        infos[i] = info;  // 将计算结果保存到数组中
    }

    // 对所有字符串信息进行排序
    sort(infos.begin(), infos.end());

    // 输出排序后的结果
    for (const auto& info : infos) {
        cout << info.index + 1 << " ";
    }
    cout << endl;

    return 0;
}
