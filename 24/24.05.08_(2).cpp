// LFU（Least Frequently Used）缓存实现
#include <bits/stdc++.h>

using namespace std;

// 缓存节点结构体
struct Node {
    int cnt;    // 使用频率计数
    int tim;    // 最后一次访问的时间戳
    int key;    // 键值
    int value;  // 存储的值
    Node() {}
    Node(int a, int b, int c, int d):cnt(a), tim(b), key(c), value(d){}
    // 重载小于运算符，用于set的排序
    // 优先比较使用频率，频率相同时比较访问时间
    bool operator < (const Node& nod) const {
        return cnt == nod.cnt ? tim < nod.tim : cnt < nod.cnt;
    }
};

int n;      // 缓存容量
int tim;    // 全局时间戳
unordered_map<int, Node> mapp;  // 哈希表存储key到节点的映射
set<Node> S;                    // 有序集合维护节点的频率和时间顺序

// 获取缓存中的值
int get(int key) {
    // 缓存为空或key不存在时返回-1
    if (n == 0 || mapp.find(key) == mapp.end()) {
        return -1;
    }
    
    // 更新节点信息
    Node cache = mapp[key];
    S.erase(cache);           // 从有序集合中删除旧节点
    cache.cnt += 1;          // 增加使用频率
    cache.tim = ++tim;       // 更新访问时间
    S.insert(cache);         // 插入更新后的节点
    mapp[key] = cache;       // 更新哈希表
    
    return cache.value;
}

// 放入缓存
void put(int key, int value) {
    if (n == 0) return;  // 缓存容量为0时直接返回
    
    auto it = mapp.find(key);
    if (it == mapp.end()) {  // key不存在，需要插入新节点
        // 缓存已满时，删除使用频率最低的节点
        if (mapp.size() == n) {
            mapp.erase(S.begin()->key);
            S.erase(S.begin());
        }
        // 创建新节点并插入
        Node cache = Node(1, ++tim, key, value);
        mapp[key] = cache;
        S.insert(cache);
    } else {  // key已存在，更新节点
        Node cache = it->second;
        S.erase(cache);           // 从有序集合中删除旧节点
        cache.cnt += 1;          // 增加使用频率
        cache.tim = ++tim;       // 更新访问时间
        cache.value = value;     // 更新值
        S.insert(cache);         // 插入更新后的节点
        it->second = cache;      // 更新哈希表
    }
}

int main() {
    string s;cin >> s;      // 读取操作类型
    cin >> n;              // 读取缓存容量
    int x;
    while (cin >> s) {
        if (s[0] == 'w') {  // 写入操作
            int m;
            cin >> m;       // 读取写入次数
            while (m --) {
                int a, b;
                cin >> a >> b;  // 读取key和value
                put(a, b);      // 写入缓存
            }
        } else if(s[0] == 'r') {  // 读取操作
            cin >> x;
            get(x);             // 从缓存中读取
        } else while (cin >> x) {  // 查询操作
            // 输出key对应的value，不存在则输出-1
            if (mapp.count(x)) cout << mapp[x].value << endl;
            else cout << -1 << endl;
        }
    }
}
