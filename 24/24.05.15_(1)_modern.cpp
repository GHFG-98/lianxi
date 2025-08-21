#include <iostream>
#include <list>
#include <unordered_map>

using namespace std;

// 使用C++11标准的LRU缓存实现
class LRUCache {
private:
    int capacity;    // 缓存的最大容量
    list<int> cache; // 使用STL的list存储缓存项，最近使用的在前面
    unordered_map<int, list<int>::iterator> cache_map; // 哈希表存储值到list迭代器的映射

public:
    // 构造函数，初始化缓存容量
    LRUCache(int n) : capacity(n) {}

    // 添加值到缓存
    void add(int value) {
        auto it = cache_map.find(value);
        
        // 如果值已存在，将其移动到开头
        if (it != cache_map.end()) {
            cache.erase(it->second);
            cache.push_front(value);
            cache_map[value] = cache.begin();
            return;
        }

        // 如果缓存已满，删除最久未使用的值
        if (cache.size() >= capacity) {
            cache_map.erase(cache.back());
            cache.pop_back();
        }

        // 添加新值到开头
        cache.push_front(value);
        cache_map[value] = cache.begin();
    }

    // 查询值并将其移动到开头
    void query(int value) {
        auto it = cache_map.find(value);
        if (it != cache_map.end()) {
            // 将找到的值移动到开头
            cache.erase(it->second);
            cache.push_front(value);
            cache_map[value] = cache.begin();
        }
    }

    // 从缓存中删除值
    void remove(int value) {
        auto it = cache_map.find(value);
        if (it != cache_map.end()) {
            cache.erase(it->second);
            cache_map.erase(it);
        }
    }

    // 打印当前缓存内容
    void print() {
        bool first = true;
        for (const auto& value : cache) {
            if (!first) cout << ' ';
            cout << value;
            first = false;
        }
    }
};

// 主函数实现
int main() {
    int n, k;
    cin >> n >> k;

    LRUCache lru(n); // 创建LRU缓存实例

    // 处理k次操作
    while (k--) {
        char op;
        int val;
        cin >> op >> val;

        switch (op) {
            case 'A': // 添加操作
                lru.add(val);
                break;
            case 'Q': // 查询操作
                lru.query(val);
                break;
            case 'D': // 删除操作
                lru.remove(val);
                break;
        }
    }

    // 输出最终缓存内容
    lru.print();
    return 0;
}