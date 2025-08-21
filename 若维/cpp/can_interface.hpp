#ifndef CAN_INTERFACE_HPP
#define CAN_INTERFACE_HPP

#include <string>
#include <vector>
#include <thread>
#include <atomic>
#include <stdexcept>

// 包含 Linux CAN 特定的头文件
// 注意：这些头文件在 Windows 上不可用，需要条件编译或替代方案
#ifdef __linux__
#include <net/if.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <linux/can.h>
#include <linux/can/raw.h>
#include <unistd.h> // for close()
#else
// Windows 或其他平台可能需要不同的实现或库
// 这里可以定义兼容性结构或抛出错误
#warning "CAN interface is only fully supported on Linux with SocketCAN"
struct can_frame {
    unsigned int can_id;  /* 32 bit CAN_ID + EFF/RTR/ERR flags */
    unsigned char can_dlc; /* 数据长度: 0 .. 8 */
    unsigned char data[8] __attribute__((aligned(8)));
};
#endif

#include "message_queue.hpp" // 包含线程安全队列和消息定义
#include <iostream> // For basic logging
#include <sstream> // For formatting log messages
#include <chrono> // For timestamps
#include <iomanip> // For std::put_time

// 定义CAN接口异常类
class CanException : public std::runtime_error {
public:
    CanException(const std::string& message) : std::runtime_error(message) {}
};

class CanInterface {
public:
    // 构造函数，传入CAN接口名称 (e.g., "can0") 和波特率
    CanInterface(const std::string& interface_name, int bitrate);
    // 析构函数，确保资源被释放
    ~CanInterface();

    // 禁止拷贝和赋值
    CanInterface(const CanInterface&) = delete;
    CanInterface& operator=(const CanInterface&) = delete;

    // 初始化并打开CAN接口
    void open();

    // 关闭CAN接口
    void close_interface();

    // 设置接收过滤器
    void set_filter(unsigned int id, unsigned int mask);
    void clear_filter();

    // 启动接收线程，将接收到的消息放入指定的队列
    void start_receiving(ThreadSafeQueue<CanMessage>& queue);

    // 停止接收线程
    void stop_receiving();

    // 发送CAN帧 (可选功能，如果需要发送)
    bool send_frame(unsigned int id, const std::vector<unsigned char>& data);

private:
    // Log levels
    enum class LogLevel {
        INFO,
        WARNING,
        ERROR
    };

    // Logging method
    void log(LogLevel level, const std::string& message);

    std::string interface_name_;
    int bitrate_;
    int socket_fd_ = -1;
    std::thread receive_thread_;
    std::atomic<bool> receiving_{false};

    // 内部辅助函数，用于执行系统命令 (需要谨慎使用或替换)
    void run_system_command(const std::string& command);

    // 接收线程的执行函数
    void receive_loop(ThreadSafeQueue<CanMessage>& queue);

    // Socket初始化和绑定 (仅Linux)
    void initialize_socket();
};

#endif // CAN_INTERFACE_HPP