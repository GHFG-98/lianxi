/**
 * @file message_queue.hpp
 * @brief 定义了线程安全的消息队列模板类及其相关数据结构。
 *
 * 该文件包含 `CanMessage` 和 `QueuedData` 结构体，用于表示不同类型的消息数据，
 * 以及 `ThreadSafeQueue` 模板类，提供了一个线程安全的消息队列实现。
 * `ThreadSafeQueue` 支持元素的线程安全添加 (`push`) 和移除 (`wait_and_pop`, `try_pop`),
 * 并提供了检查队列状态 (`empty`, `size`) 的方法。
 * 它使用互斥锁和条件变量来实现线程间的同步。
 *
 * @author [作者姓名]
 * @date [日期]
 * @version 1.0
 */

#ifndef MESSAGE_QUEUE_HPP
#define MESSAGE_QUEUE_HPP

// 必要的头文件包含
#include <queue>              // 标准队列容器
#include <mutex>              // 互斥锁
#include <condition_variable> // 条件变量，用于线程同步
#include <string>             // 字符串处理
#include <vector>             // 动态数组
#include <chrono>             // 时间相关功能

/**
 * CAN消息结构体：用于存储CAN通信的消息数据
 * 示例：
 * CanMessage msg;
 * msg.id = 0x123;                    // 设置CAN ID
 * msg.data = {0x01, 0x02, 0x03};     // 设置数据内容
 * msg.timestamp = std::chrono::system_clock::now(); // 设置时间戳
 */
struct CanMessage {
    unsigned int id = 0;                              // CAN消息ID
    std::vector<unsigned char> data;                  // 消息数据内容
    std::chrono::system_clock::time_point timestamp;  // 消息时间戳
};

/**
 * 待发送数据结构：包含数据内容、时间戳、重试次数和优先级信息
 * 示例：
 * QueuedData data("Hello", 1);  // 创建优先级为1的消息
 * if (data.retry_count < 3) {    // 检查重试次数
 *     // 进行重试
 *     data.retry_count++;
 * }
 */
struct QueuedData {
    std::string data_payload;                         // 实际数据内容
    std::chrono::system_clock::time_point timestamp;  // 创建时间戳
    int retry_count = 0;                             // 重试计数器
    int priority = 0;                                // 消息优先级（值越大优先级越高）

    // 构造函数：初始化一个新的待发送数据
    QueuedData(std::string payload, int prio = 0)
        : data_payload(std::move(payload)),          // 移动数据内容
          timestamp(std::chrono::system_clock::now()),// 设置当前时间戳
          retry_count(0),                            // 初始化重试次数
          priority(prio) {}                          // 设置优先级
};

/**
 * 线程安全的消息队列模板类
 * 
 * 示例使用：
 * ThreadSafeQueue<CanMessage> queue;           // 创建CAN消息队列
 * ThreadSafeQueue<QueuedData> priority_queue;  // 创建优先级消息队列
 * 
 * // 生产者线程
 * CanMessage msg{0x123, {0x01, 0x02}, std::chrono::system_clock::now()};
 * queue.push(msg);  // 安全地添加消息
 * 
 * // 消费者线程
 * CanMessage received = queue.wait_and_pop();  // 安全地获取消息
 */
template <typename T>
class ThreadSafeQueue {
public:
    // 默认构造函数
    ThreadSafeQueue() = default;
    // 默认析构函数
    ~ThreadSafeQueue() = default;

    // 禁止拷贝和赋值，确保队列的线程安全性
    // 示例：ThreadSafeQueue<int> q2 = q1; // 编译错误！
    ThreadSafeQueue(const ThreadSafeQueue&) = delete;
    ThreadSafeQueue& operator=(const ThreadSafeQueue&) = delete;

    /**
     * 向队列尾部添加元素
     * 示例：
     * ThreadSafeQueue<int> q;
     * q.push(42);  // 添加数字42到队列
     * 
     * @param value 要添加的元素
     */
    void push(T value) {
        std::lock_guard<std::mutex> lock(mutex_);     // 自动加锁和解锁
        queue_.push(std::move(value));               // 移动元素到队列
        cond_var_.notify_one();                      // 通知一个等待的线程

    /**
     * 从队列头部移除元素，如果队列为空则阻塞等待
     * 示例：
     * ThreadSafeQueue<std::string> q;
     * std::string value = q.wait_and_pop();  // 如果队列空，则在此等待
     * 
     * @return 队列头部的元素
     */
    T wait_and_pop() {
        std::unique_lock<std::mutex> lock(mutex_);    // 可以解锁的锁，用于条件变量
        cond_var_.wait(lock, [this] {                // 等待直到队列非空
            return !queue_.empty();
        });
        T value = std::move(queue_.front());         // 获取队首元素
        queue_.pop();                                // 移除队首元素
        return value;                                // 返回元素值
    }

    /**
     * 尝试从队列头部移除元素，如果队列为空则立即返回false
     * 示例：
     * ThreadSafeQueue<int> q;
     * int value;
     * if (q.try_pop(value)) {  // 尝试获取元素
     *     std::cout << "Got value: " << value << std::endl;
     * } else {
     *     std::cout << "Queue is empty" << std::endl;
     * }
     * 
     * @param value 用于存储弹出元素的引用
     * @return 是否成功获取元素
     */
    bool try_pop(T& value) {
        std::lock_guard<std::mutex> lock(mutex_);     // 自动加锁和解锁
        if (queue_.empty()) {                        // 检查队列是否为空
            return false;                            // 队列空，返回失败
        }
        value = std::move(queue_.front());          // 移动队首元素
        queue_.pop();                                // 移除队首元素
        return true;                                 // 返回成功
    }

    /**
     * 检查队列是否为空
     * 示例：
     * if (q.empty()) {
     *     std::cout << "Queue is empty" << std::endl;
     * }
     * 
     * @return 队列是否为空
     */
    bool empty() const {
        std::lock_guard<std::mutex> lock(mutex_);     // 即使是const函数也需要加锁
        return queue_.empty();                        // 返回队列是否为空
    }

    /**
     * 获取队列当前大小
     * 示例：
     * std::cout << "Queue size: " << q.size() << std::endl;
     * 
     * @return 队列中的元素个数
     */
    size_t size() const {
        std::lock_guard<std::mutex> lock(mutex_);     // 保护size()操作
        return queue_.size();                         // 返回队列大小
    }

private:
    std::queue<T> queue_;                    // 实际存储数据的队列
    mutable std::mutex mutex_;               // mutable允许在const成员函数中修改
    std::condition_variable cond_var_;       // 用于线程同步的条件变量
};

#endif // MESSAGE_QUEUE_HPP