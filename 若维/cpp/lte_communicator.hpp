#ifndef LTE_COMMUNICATOR_HPP
#define LTE_COMMUNICATOR_HPP

#include <string>
#include <thread>
#include <atomic>
#include <mutex>
#include <condition_variable>
#include <chrono>
#include <fstream> // For disk cache

#include "message_queue.hpp" // For ThreadSafeQueue and QueuedData

#include <vector> // Required for std::vector

// 定义LTE通信异常类
class LteException : public std::runtime_error {
public:
    LteException(const std::string& message) : std::runtime_error(message) {}
};

// 定义网络状态结构体
struct NetworkStatus {
    int signal_strength = 0; // 信号强度 (e.g., CSQ value)
    int latency_ms = -1;     // 网络延迟 (e.g., ping RTT)
    bool connected = false;  // TCP/IP 连接状态
    std::chrono::system_clock::time_point last_success_time;
    int consecutive_failures = 0;
};

// Enum to represent AT command execution status
enum class AtCommandStatus {
    SUCCESS,
    ERROR_RESPONSE, // Received a recognized error string from module
    TIMEOUT,
    PORT_ERROR,     // Error in serial communication itself
    MODULE_ERROR    // Generic module error or unexpected response
};

class LteCommunicator {
public:
    // 构造函数：串口设备名，波特率，服务器地址和端口
    LteCommunicator(const std::string& serial_port, int baud_rate,
                    const std::string& server_ip, int server_port);
    // 析构函数
    ~LteCommunicator();

    // 禁止拷贝和赋值
    LteCommunicator(const LteCommunicator&) = delete;
    LteCommunicator& operator=(const LteCommunicator&) = delete;

    // 初始化LTE模块并连接到服务器
    void connect();

    // 断开连接并关闭串口
    void disconnect();

    // 将数据放入发送队列 (由外部调用)
    void queue_data_for_sending(const std::string& data, int priority = 0);

    // 启动后台发送和状态监控线程
    void start_service();

    // 停止后台服务线程
    void stop_service();

    // 获取当前网络状态
    NetworkStatus get_network_status() const;

    // 文件上传接口 (异步)
    // 返回一个future，用于查询上传状态和结果
    // std::future<bool> upload_file_async(const std::string& file_path, const std::string& remote_filename);
    // 简化版：直接排队上传，不返回future，状态通过日志或回调处理
    void queue_file_for_upload(const std::string& file_path, const std::string& remote_filename, int priority = 1);

private:
    // --- 配置成员 ---
    std::string serial_port_;
    int baud_rate_;
    std::string server_ip_;
    int server_port_;
    int serial_fd_ = -1; // 串口文件描述符

    // --- 状态成员 ---
    std::atomic<bool> running_{false};
    std::atomic<bool> connected_{false};
    mutable std::mutex status_mutex_;
    NetworkStatus current_status_;

    // --- 线程和队列 ---
    std::thread send_thread_;
    std::thread monitor_thread_;
    ThreadSafeQueue<QueuedData> send_queue_; // For regular data
    ThreadSafeQueue<QueuedData> file_upload_queue_; // For file upload tasks
    // std::priority_queue for priority sending could be an alternative

    // --- 缓存和重传参数 ---
    const int MAX_RETRY_COUNT = 5;           // 最大重试次数
    const int BASE_RETRY_INTERVAL_MS = 1000; // 基础重试间隔(毫秒)
    const int MAX_RETRY_INTERVAL_MS = 60000; // 最大重试间隔
    const int CACHE_TIMEOUT_SECONDS = 3600;  // 内存缓存超时时间
    const size_t MAX_QUEUE_SIZE = 1000;      // 内存队列最大长度，超过则考虑磁盘缓存
    const std::string DISK_CACHE_FILE = "lte_cache.dat";

    // --- 内部方法 ---
    // 串口操作
    void open_serial_port();
    void close_serial_port();
    // bool send_at_command(const std::string& command, std::string& response, int timeout_ms = 1000);
    // std::string read_serial_response(int timeout_ms);
    AtCommandStatus send_at_command(
        const std::string& command, 
        std::string& full_response, 
        const std::vector<std::string>& success_responses = {"OK"}, 
        const std::vector<std::string>& error_responses = {"ERROR"},
        int timeout_ms = 1000,
        bool append_cr = true // Whether to append \r to the command
    );
    AtCommandStatus read_serial_response(
        std::string& full_response, 
        const std::vector<std::string>& success_responses,
        const std::vector<std::string>& error_responses,
        int timeout_ms
    );

    // LTE模块控制
    bool initialize_module();
    bool establish_tcp_connection();
    bool close_tcp_connection();
    bool check_module_ok();
    bool get_signal_strength(int& strength);
    bool ping_server(int& latency);

    // 发送线程逻辑
    void send_loop();
    bool attempt_send(QueuedData& item);
    int calculate_backoff_ms(int retry_count);

    // 状态监控线程逻辑
    void monitor_loop();
    void update_network_status();

    // 缓存管理
    void load_from_disk_cache(); // 从磁盘加载未发送数据
    void save_to_disk_cache(const QueuedData& item); // 保存到磁盘
    void clear_expired_disk_cache(); // 清理过期磁盘缓存

    // 文件上传相关内部方法
    void file_upload_loop(); // 文件上传线程的主循环
    bool attempt_upload_file(QueuedData& file_item); // 尝试上传单个文件块或整个文件
    // 实际的文件分块和TCP发送逻辑会在此实现或调用其他辅助函数
    // 例如: bool send_file_chunk(const std::string& file_path, long offset, int size);

    std::thread file_upload_thread_; // 文件上传专用线程
};

#endif // LTE_COMMUNICATOR_HPP