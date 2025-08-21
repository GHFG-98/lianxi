#include <iostream>
#include <vector>
#include <algorithm>
#include <sstream>

using namespace std;

int main() {
    string line;
    getline(cin, line); // 读取第一行（节点值）
    
    stringstream ss(line);
    vector<int> a;
    int num;
    while (ss >> num) {
        a.push_back(num);
    }

    int target;
    cin >> target; // 读取目标值

    // 先排序，确保满足满二叉搜索树的构造方式
    sort(a.begin(), a.end());

    // 二分查找
    int l = 0, r = a.size() - 1;
    string path = "S"; // 记录查找路径

    while (l <= r) {
        int mid = (l + r) / 2;
        int midVal = a[mid];

        if (midVal == target) {
            path += "Y";
            cout << path << endl;
            return 0;
        } else if (target < midVal) {
            path += "L";
            r = mid - 1;
        } else {
            path += "R";
            l = mid + 1;
        }
    }

    if (!path.empty()) {
        path.pop_back(); // 移除最后一个字符
    }
    path += "N";
    cout << path << endl;
    return 0;
}

