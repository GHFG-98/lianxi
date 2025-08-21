#include <iostream>   // 输入输出流库
#include <unordered_map>  // 哈希表容器库
#include <string>        // 字符串库
using namespace std;     // 使用标准命名空间

// LRUCache 类实现
// 使用双向链表维护访问顺序，哈希表实现快速查找
// 双向链表头部是最近访问的节点，尾部是最久未访问的节点
class LRUCache {
private:
    // 定义双向链表节点结构体
    // 每个节点存储键值对，并维护前后指针
    struct Node {
        int key, value;    // 存储的键值对
        Node* prev;        // 指向前一个节点的指针
        Node* next;        // 指向后一个节点的指针
        // 构造函数初始化节点
        Node(int k, int v): key(k), value(v), prev(nullptr), next(nullptr) {}
    };
    
    int capacity;   // 缓存的最大容量
    unordered_map<int, Node*> cache;  // 哈希表：key -> Node*，实现O(1)查找
    Node* head;     // 虚拟头节点，简化边界条件处理
    Node* tail;     // 虚拟尾节点，简化边界条件处理
    
    // 从链表中移除指定节点
    // 通过调整前后节点的指针来解除当前节点的链接
    void remove(Node* node) {
        node->prev->next = node->next;  // 前节点的next指向当前节点的next
        node->next->prev = node->prev;  // 后节点的prev指向当前节点的prev
    }
    
    // 将节点添加到链表头部
    // 1. 将新节点的next指向原头节点的next
    // 2. 将新节点的prev指向虚拟头节点
    // 3. 更新原头节点的prev指向新节点
    // 4. 更新虚拟头节点的next指向新节点
    void addToHead(Node* node) {
        node->next = head->next;      // 新节点指向原第一个节点
        node->prev = head;            // 新节点prev指向虚拟头节点
        head->next->prev = node;      // 原第一个节点的prev指向新节点
        head->next = node;            // 虚拟头节点next指向新节点
    }
    
public:
    // 构造函数，初始化容量和虚拟节点
    // 1. 创建虚拟头节点和尾节点
    // 2. 将头尾节点互相连接形成空链表
    LRUCache(int capacity) : capacity(capacity) {
        head = new Node(0, 0);  // 虚拟头节点(不存储实际数据)
        tail = new Node(0, 0);  // 虚拟尾节点(不存储实际数据)
        head->next = tail;       // 初始时头节点指向尾节点
        tail->prev = head;       // 初始时尾节点指向头节点
    }
    
    int get(int key) {
        if (cache.find(key) != cache.end()){
            Node* node = cache[key];
            // 移动节点到头部，标记为最近使用
            remove(node);
            addToHead(node);
            return node->value;
        }
        return -1;
    }
    
    void put(int key, int value) {
        if (cache.find(key) != cache.end()){
            // 如果节点存在，更新值并移动到头部
            Node* node = cache[key];
            node->value = value;
            remove(node);
            addToHead(node);
        } else {
            // 如果节点不存在，创建新节点并添加到头部
            Node* newNode = new Node(key, value);
            cache[key] = newNode;
            addToHead(newNode);
            // 当缓存容量超限，删除尾部节点（最久未使用）
            if (cache.size() > capacity) {
                Node* tailNode = tail->prev;
                remove(tailNode);
                cache.erase(tailNode->key);
                delete tailNode;  // 释放内存
            }
        }
    }
    
    // 析构函数，释放所有节点的内存
    ~LRUCache(){
        Node* current = head;
        while(current != nullptr){
            Node* temp = current;
            current = current->next;
            delete temp;
        }
    }
};

int main() {
    int capacity;
    cin >> capacity;
    LRUCache lruCache(capacity);
    string op;
    // 循环处理输入的每个操作
    while(cin >> op) {
        if(op == "get") {
            int key;
            cin >> key;
            cout << lruCache.get(key) << endl;
        } else if(op == "put") {
            int key, value;
            cin >> key >> value;
            lruCache.put(key, value);
        }
    }
    return 0;
}

