// 示例执行过程（以初始化CAN接口为例）：
// 1. 创建CanInterface对象：CanInterface can("can0", 500000)
// 2. 调用open()方法初始化接口
//   2.1 执行系统命令关闭接口：ifconfig can0 down
//   2.2 设置波特率：ip link set can0 type can bitrate 500000
//   2.3 启动接口：ifconfig can0 up
// 3. 创建并绑定SocketCAN套接字
// 4. 开始接收消息：can.start_receiving(queue)

#include "can_interface.hpp" // 包含头文件，定义了 CanInterface 类、CanMessage 结构和 CanException 类
#include <iostream> // 用于标准输入输出流 (如 std::cout, std::cerr)
// 示例执行过程（以日志输出为例）：
// 1. 调用log(LogLevel::INFO, "Message") 
// 2. 根据日志级别选择输出流(std::cout或std::cerr)
// 3. 格式化输出："[时间] [级别] [接口名] 消息"
#include <cstring> // 包含 C 风格字符串处理函数 (如 strerror, memset, strcpy)
// 示例执行过程（以strerror为例）：
// 1. 当系统调用失败时获取errno
// 2. 调用strerror(errno)转换为可读字符串
// 3. 用于构造错误信息并抛出异常
#include <stdexcept> // 包含标准异常类 (如 std::runtime_error)
// 示例执行过程（以抛出异常为例）：
// 1. 检测到错误条件（如无效参数）
// 2. 构造std::runtime_error("错误描述")
// 3. 使用throw抛出异常
#include <chrono> // 用于时间相关操作 (如 std::chrono::milliseconds, std::chrono::system_clock)
// 示例执行过程（以计时为例）：
// 1. 获取开始时间点：auto start = std::chrono::system_clock::now()
// 2. 执行耗时操作
// 3. 获取结束时间点：auto end = std::chrono::system_clock::now()
// 4. 计算持续时间：auto elapsed = end - start

// --- Linux 平台特定包含和定义 ---
// 示例执行过程（以Linux平台初始化为例）：
// 1. 包含Linux系统头文件：
//   1.1 <linux/can.h> - 定义CAN协议相关结构
//   1.2 <sys/socket.h> - 提供socket系统调用
//   1.3 <sys/ioctl.h> - 提供ioctl系统调用
//   1.4 <unistd.h> - 提供close系统调用
// 2. 定义SocketCAN相关常量：
//   2.1 PF_CAN - CAN协议族
//   2.2 SOCK_RAW - 原始套接字类型
//   2.3 CAN_RAW - 原始CAN协议
#include <sys/socket.h> // 包含套接字函数 (socket, bind, setsockopt 等)
#include <sys/ioctl.h> // 包含 ioctl 函数，用于设备控制
#include <net/if.h> // 包含网络接口结构 (struct ifreq)
#include <unistd.h> // 包含 POSIX 标准函数 (close, read, write)
#include <fcntl.h> // 包含文件控制函数 (fcntl)
// --- 平台特定结束 ---

// Helper function to get current timestamp as string
std::string getCurrentTimestamp() {
    auto now = std::chrono::system_clock::now();
    auto in_time_t = std::chrono::system_clock::to_time_t(now);
    std::stringstream ss; // 创建一个字符串流对象，用于格式化时间字符串
    // 示例执行过程（以格式化当前时间为例）：
    // 1. 获取当前时间点 now = std::chrono::system_clock::now()
    // 2. 转换为 time_t 类型 in_time_t = std::chrono::system_clock::to_time_t(now)
    // 3. 使用 localtime 转换为本地时间结构 std::localtime(&in_time_t)
    // 4. 使用 put_time 格式化时间为字符串 "%Y-%m-%d %X"
    // 5. 通过字符串流 ss 输出格式化后的时间字符串
    ss << std::put_time(std::localtime(&in_time_t), "%Y-%m-%d %X");
    return ss.str();
}

// Logging method implementation
void CanInterface::log(LogLevel level, const std::string& message) {
    std::string prefix;
    std::ostream* out_stream = &std::cout;

    switch (level) {
        case LogLevel::INFO:
            prefix = "[INFO]";
            break;
        case LogLevel::WARNING:
            prefix = "[WARNING]";
            out_stream = &std::cerr;
            break;
        case LogLevel::ERROR:
            prefix = "[ERROR]";
            out_stream = &std::cerr;
            break;
    }
    *out_stream << getCurrentTimestamp() << " " << prefix << " [CanInterface:" << interface_name_ << "] " << message << std::endl;
}

// 构造函数
// 示例执行过程（以对象创建为例）：
// 1. 创建对象：CanInterface can("can0", 500000)
// 2. 执行成员初始化列表：
//   2.1 interface_name_ = "can0"
//   2.2 bitrate_ = 500000
// 3. 进入构造函数体
// 4. 记录日志："Creating CanInterface object."
// 5. 验证参数有效性
CanInterface::CanInterface(const std::string& interface_name, int bitrate)
    : interface_name_(interface_name), bitrate_(bitrate) { // 初始化成员变量
    log(LogLevel::INFO, "Creating CanInterface object.");
    // 示例执行过程（以参数验证为例）：
    // 1. 检查interface_name_是否为空
    //   1.1 如果为空：记录错误日志并抛出异常
    // 2. 检查bitrate_是否为正数
    //   2.1 如果<=0：记录错误日志并抛出异常
    // 3. 记录创建成功日志
    
    // 检查接口名称是否为空
    if (interface_name_.empty()) {
        log(LogLevel::ERROR, "CAN interface name cannot be empty.");
        throw CanException("CAN interface name cannot be empty."); // 抛出异常
    }
    // 检查波特率是否为正数
    if (bitrate_ <= 0) {
        log(LogLevel::ERROR, "CAN bitrate must be positive.");
        throw CanException("CAN bitrate must be positive."); // 抛出异常
    }
    log(LogLevel::INFO, "CanInterface object created for " + interface_name_ + " with bitrate " + std::to_string(bitrate_));
}

// 析构函数
// 示例执行过程（以对象销毁为例）：
// 1. 对象生命周期结束时自动调用
// 2. 记录日志："Destroying CanInterface object for can0."
// 3. 调用close_interface()
//   3.1 关闭socket_fd_
//   3.2 停止接收线程（如果正在运行）
// 4. 释放所有资源
CanInterface::~CanInterface() {
    log(LogLevel::INFO, "Destroying CanInterface object for " + interface_name_ + ".");
    close_interface(); // 调用 close_interface() 关闭 CAN 接口和套接字
}

// 执行系统命令 (仅 Linux)
// 注意：直接调用系统命令存在安全风险，且依赖外部环境，建议尽可能使用原生 API
void CanInterface::run_system_command(const std::string& command) {
    log(LogLevel::INFO, "Executing system command: " + command);
    int ret = system(command.c_str()); // 调用 C 标准库的 system 函数执行命令
    if (ret != 0) { // 检查命令返回值
        // 如果命令执行失败，输出警告信息
        log(LogLevel::WARNING, "System command failed: " + command + " (Return code: " + std::to_string(ret) + ")");
        // 对于关键命令的失败，可以考虑抛出异常而不是仅打印警告
    }
}

// 初始化并打开 CAN 接口 (仅 Linux)
void CanInterface::open() {
    log(LogLevel::INFO, "Attempting to open CAN interface.");
    // 检查套接字描述符是否有效，防止重复打开
    if (socket_fd_ != -1) {
        log(LogLevel::WARNING, "CAN interface " + interface_name_ + " already open.");
        return; // 如果已打开，则直接返回
    }


    try {
        // --- 使用系统命令配置 CAN 接口 --- 
        log(LogLevel::INFO, "Configuring CAN interface using system commands.");
        // 1. 关闭接口：在设置波特率之前通常需要先关闭接口
        run_system_command("ifconfig " + interface_name_ + " down");
        std::this_thread::sleep_for(std::chrono::milliseconds(50)); // 短暂延时，等待接口状态改变

        // 2. 设置波特率：使用 ip link 命令设置 CAN 接口类型和波特率
        run_system_command("/sbin/ip link set " + interface_name_ +
                           " type can bitrate " + std::to_string(bitrate_));
        std::this_thread::sleep_for(std::chrono::milliseconds(50)); // 短暂延时

        // 3. 启动接口：重新启用 CAN 接口
        run_system_command("ifconfig " + interface_name_ + " up");
        std::this_thread::sleep_for(std::chrono::milliseconds(100)); // 稍长延时，确保接口启动完成
        // --- 系统命令配置结束 --- 

        // 4. 初始化并绑定 SocketCAN 套接字
        initialize_socket();

        log(LogLevel::INFO, "CAN interface " + interface_name_ + " opened successfully.");

    } catch (const std::exception& e) { // 捕获初始化过程中可能发生的异常
        log(LogLevel::ERROR, "Failed to open CAN interface " + interface_name_ + ": " + e.what());
        close_interface(); // 如果发生错误，尝试关闭已打开的部分资源
        // 重新抛出包装后的异常，包含更详细的错误信息
        throw CanException("Failed to open CAN interface " + interface_name_ + ": " + e.what());
    }
#else // 如果不是 Linux 系统
    log(LogLevel::ERROR, "CAN interface operations only supported on Linux.");
    // 抛出异常，明确指出此功能仅支持 Linux
    throw CanException("CAN interface operations only supported on Linux.");

}

// 初始化并绑定 SocketCAN 套接字 (仅 Linux)
void CanInterface::initialize_socket() {

    log(LogLevel::INFO, "Initializing SocketCAN socket.");
    // 1. 创建 CAN 套接字
    // PF_CAN: 协议族 (Protocol Family) 为 CAN
    // SOCK_RAW: 套接字类型为原始套接字，可以直接访问网络层协议
    // CAN_RAW: 使用 CAN 原始协议
    socket_fd_ = socket(PF_CAN, SOCK_RAW, CAN_RAW);
    if (socket_fd_ < 0) { // 检查套接字创建是否成功
        std::string err_msg = "Failed to create CAN socket: " + std::string(strerror(errno));
        log(LogLevel::ERROR, err_msg);
        // 抛出异常，包含系统错误信息
        throw CanException(err_msg);
    }

    // 2. 获取网络接口索引 (Interface Index)
    struct ifreq ifr; // 用于与 ioctl 交互的结构体
    std::strncpy(ifr.ifr_name, interface_name_.c_str(), IFNAMSIZ - 1); // 将接口名称复制到 ifr.ifr_name
    ifr.ifr_name[IFNAMSIZ - 1] = '\0'; // 确保字符串以 null 结尾
    // 调用 ioctl 获取接口索引
    if (ioctl(socket_fd_, SIOCGIFINDEX, &ifr) < 0) {
        close(socket_fd_); // 获取失败，关闭已创建的套接字
        socket_fd_ = -1; // 重置套接字描述符
        std::string err_msg = "Failed to get interface index for " + interface_name_ + ": " + std::string(strerror(errno));
        log(LogLevel::ERROR, err_msg);
        // 抛出异常，包含接口名称和系统错误信息
        throw CanException(err_msg);
    }

    // 3. 准备 CAN 套接字地址结构
    struct sockaddr_can addr;
    addr.can_family = AF_CAN; // 设置地址族为 AF_CAN
    addr.can_ifindex = ifr.ifr_ifindex; // 设置接口索引

    // 4. 将套接字绑定到指定的 CAN 接口
    if (bind(socket_fd_, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        close(socket_fd_); // 绑定失败，关闭套接字
        socket_fd_ = -1; // 重置套接字描述符
        std::string err_msg = "Failed to bind socket to interface " + interface_name_ + ": " + std::string(strerror(errno));
        log(LogLevel::ERROR, err_msg);
        // 抛出异常，包含接口名称和系统错误信息
        throw CanException(err_msg);
    }
    log(LogLevel::INFO, "SocketCAN socket initialized and bound successfully.");

    // 可选：将套接字设置为非阻塞模式
    // 如果在 receive_loop 中使用 select/poll 或需要非阻塞发送，则需要取消注释以下代码
    // int flags = fcntl(socket_fd_, F_GETFL, 0); // 获取当前文件状态标志
    // fcntl(socket_fd_, F_SETFL, flags | O_NONBLOCK); // 添加 O_NONBLOCK 标志


}

// 关闭 CAN 接口
void CanInterface::close_interface() {
    log(LogLevel::INFO, "Attempting to close CAN interface.");
    stop_receiving(); // 首先确保接收线程已停止

    // 如果套接字描述符有效 (表示接口已打开)
    if (socket_fd_ != -1) {
        log(LogLevel::INFO, "Closing CAN socket for " + interface_name_ + ".");
        close(socket_fd_); // 关闭套接字文件描述符
        socket_fd_ = -1; // 重置套接字描述符为无效状态
        log(LogLevel::INFO, "CAN socket for " + interface_name_ + " closed.");
    }

    // 可选：在关闭套接字后，可以选择性地将网络接口关闭
#ifdef __linux__
// 示例执行过程（以平台条件编译为例）：
// 1. 预处理器检查__linux__宏定义
// 2. 如果是Linux平台则编译以下代码
// 3. 否则跳过这部分代码
    // log(LogLevel::INFO, "Bringing down CAN interface: " + interface_name_);
    // run_system_command("ifconfig " + interface_name_ + " down");

    log(LogLevel::INFO, "CAN interface " + interface_name_ + " closed.");
}

// 设置 CAN 接收过滤器 (仅 Linux)
// 过滤器用于只接收特定 ID 或范围的 CAN 帧
void CanInterface::set_filter(unsigned int id, unsigned int mask) {

    log(LogLevel::INFO, "Setting CAN filter. ID: " + std::to_string(id) + ", Mask: " + std::to_string(mask));
    // 检查接口是否已打开
    if (socket_fd_ == -1) {
        std::string err_msg = "Cannot set filter: CAN interface " + interface_name_ + " is not open.";
        log(LogLevel::ERROR, err_msg);
        throw CanException(err_msg);
    }
    // 定义 CAN 过滤器结构数组 (这里只设置一个过滤器)
    struct can_filter rfilter[1];
    rfilter[0].can_id = id; // 设置要匹配的 CAN ID
    rfilter[0].can_mask = mask; // 设置掩码，决定 can_id 中哪些位必须匹配
                                // (接收的帧 ID & mask) == (can_id & mask) 则匹配
    // 调用 setsockopt 设置套接字选项
    // SOL_CAN_RAW: 选项级别为 CAN RAW 套接字
    // CAN_RAW_FILTER: 选项名称为设置过滤器
    if (setsockopt(socket_fd_, SOL_CAN_RAW, CAN_RAW_FILTER, rfilter, sizeof(rfilter)) < 0) {
        // 设置失败，抛出异常
        std::string err_msg = "Failed to set CAN filter: " + std::string(strerror(errno));
        log(LogLevel::ERROR, err_msg);
        throw CanException(err_msg);
    }
    log(LogLevel::INFO, "CAN filter set successfully on " + interface_name_ + " (ID: " + std::to_string(id) + ", Mask: " + std::to_string(mask) + ")");
#else // 如果不是 Linux 系统
    log(LogLevel::ERROR, "CAN filters only supported on Linux.");
    throw CanException("CAN filters only supported on Linux.");

}

// 清除 CAN 过滤器 (接收所有帧) (仅 Linux)
void CanInterface::clear_filter() {

    log(LogLevel::INFO, "Clearing CAN filters.");
    // 检查接口是否已打开
    if (socket_fd_ == -1) {
        std::string err_msg = "Cannot clear filter: CAN interface " + interface_name_ + " is not open.";
        log(LogLevel::ERROR, err_msg);
        throw CanException(err_msg);
    }
    // 调用 setsockopt 清除过滤器
    // 传递 NULL 指针和 0 大小即可清除所有已设置的过滤器
    if (setsockopt(socket_fd_, SOL_CAN_RAW, CAN_RAW_FILTER, NULL, 0) < 0) {
        // 清除失败，抛出异常
        std::string err_msg = "Failed to clear CAN filter: " + std::string(strerror(errno));
        log(LogLevel::ERROR, err_msg);
        throw CanException(err_msg);
    }
    log(LogLevel::INFO, "CAN filter cleared successfully on " + interface_name_);
#else // 如果不是 Linux 系统
    log(LogLevel::ERROR, "CAN filters only supported on Linux.");
    throw CanException("CAN filters only supported on Linux.");

}

// 启动接收线程
// 创建一个新线程来执行 receive_loop 函数，持续接收 CAN 消息
void CanInterface::start_receiving(ThreadSafeQueue<CanMessage>& queue) {
    log(LogLevel::INFO, "Attempting to start CAN message receiving thread.");
    // 检查接收线程是否已在运行
    if (receiving_.load()) { // Use .load() for atomic bool
        log(LogLevel::WARNING, "Receiving thread already running for " + interface_name_ + ".");
        return;
    }
    // 检查接口是否已打开
    if (socket_fd_ == -1) {
        std::string err_msg = "Cannot start receiving: CAN interface " + interface_name_ + " is not open.";
        log(LogLevel::ERROR, err_msg);
        throw CanException(err_msg);
    }

    receiving_ = true; // 设置接收标志为 true
    // 创建并启动新线程，将 receive_loop 作为线程函数
    // std::ref(queue) 用于将队列以引用的方式传递给线程函数
    receive_thread_ = std::thread(&CanInterface::receive_loop, this, std::ref(queue));
    log(LogLevel::INFO, "CAN message receiving thread started for " + interface_name_ + ".");
}

// 停止接收线程
void CanInterface::stop_receiving() {
    log(LogLevel::INFO, "Attempting to stop CAN message receiving thread for " + interface_name_ + ".");
    // 检查接收线程是否正在运行
    if (receiving_.load()) { // Use .load() for atomic bool
        receiving_ = false; // 设置接收标志为 false，通知接收循环退出

        // --- 处理阻塞的 read() --- 
        // 如果 receive_loop 中的 read() 处于阻塞状态，需要一种方法来唤醒它
        // 在Linux上，关闭套接字是一种有效的方法来解除阻塞的read调用
#ifdef __linux__
// 示例执行过程（以平台条件编译为例）：
// 1. 预处理器检查__linux__宏定义
// 2. 如果是Linux平台则编译以下代码
// 3. 否则跳过这部分代码
        if (socket_fd_ != -1) {
            log(LogLevel::INFO, "Shutting down socket to unblock read for " + interface_name_ + ".");
            // SHUT_RD 会导致对套接字的进一步读取操作立即返回（通常是0或错误）
            // 这比直接 close(socket_fd_) 更优雅，因为它允许线程中的 read 调用干净地返回
            // 而不是在线程仍在尝试使用它时使文件描述符无效。
            // close() 最终会在 close_interface() 或析构函数中被调用。
            if (shutdown(socket_fd_, SHUT_RD) < 0) { // SHUT_RD or SHUT_RDWR
                 log(LogLevel::WARNING, "Failed to shutdown socket for " + interface_name_ + ": " + std::string(strerror(errno)));
            }
        }


        // 等待接收线程结束
        if (receive_thread_.joinable()) { // 检查线程是否可以被 join
            log(LogLevel::INFO, "Waiting for receiving thread to join for " + interface_name_ + ".");
            receive_thread_.join(); // 等待线程执行完毕
            log(LogLevel::INFO, "Receiving thread joined successfully for " + interface_name_ + ".");
        } else {
            log(LogLevel::WARNING, "Receiving thread was not joinable for " + interface_name_ + ".");
        }
    } else {
        log(LogLevel::INFO, "Receiving thread was not running for " + interface_name_ + ".");
    }
}

// CAN 消息接收循环 (由接收线程执行)
void CanInterface::receive_loop(ThreadSafeQueue<CanMessage>& queue) {
    log(LogLevel::INFO, "CAN receive loop started.");

    struct can_frame frame; // 用于存储接收到的 CAN 帧数据
    // 循环条件：receiving_ 标志为 true
    while (receiving_.load()) { // Use .load() for atomic bool
        // 再次检查套接字是否在循环过程中被关闭 (例如由其他线程调用 close_interface)
        if (socket_fd_ == -1) {
             log(LogLevel::ERROR, "Socket closed unexpectedly in receive loop for " + interface_name_ + ". Stopping loop.");
             receiving_ = false; // 确保循环会退出
             break;
        }

        // 设置超时以允许线程定期检查 receiving_ 标志
        fd_set read_fds;
        FD_ZERO(&read_fds);
        FD_SET(socket_fd_, &read_fds);

        struct timeval timeout;
        timeout.tv_sec = 1; // 1秒超时
        timeout.tv_usec = 0;

        // 使用 select 监控套接字的可读状态，并设置超时
        int activity = select(socket_fd_ + 1, &read_fds, NULL, NULL, &timeout);

        // 在 select 返回后，再次检查 receiving_ 标志，因为可能在阻塞期间被设置为 false
        if (!receiving_.load()) {
            log(LogLevel::INFO, "Receiving flag turned false during select. Exiting loop.");
            break;
        }

        if (activity < 0) { // select 出错
            if (errno == EINTR) { // Interrupted by a signal (e.g., during shutdown)
                log(LogLevel::INFO, "select() interrupted by signal. Continuing.");
                continue;
            }
            log(LogLevel::ERROR, "select() error in receive_loop: " + std::string(strerror(errno)) + ". Stopping loop.");
            receiving_ = false; // Stop the loop on select error
            break;
        }

        if (activity > 0 && FD_ISSET(socket_fd_, &read_fds)) { // 如果套接字可读
            ssize_t nbytes = read(socket_fd_, &frame, sizeof(struct can_frame)); // 从套接字读取 CAN 帧

            if (!receiving_.load() && nbytes <= 0) { // Check again if we were asked to stop and read failed/returned 0
                log(LogLevel::INFO, "Receiving stopped and read indicated no data or error. Exiting loop.");
                break;
            }

            if (nbytes < 0) { // 读取发生错误
                // 如果使用了非阻塞套接字，EAGAIN 或 EWOULDBLOCK 表示暂时没有数据可读
                // 对于阻塞套接字，如果 shutdown(SHUT_RD) 被调用，read 应该返回 0 或错误 (如 EBADF 如果套接字已关闭)
                if (errno == EAGAIN || errno == EWOULDBLOCK) {
                    // 这通常不应该发生在阻塞套接字上，除非它被设置为非阻塞
                    log(LogLevel::WARNING, "read() returned EAGAIN/EWOULDBLOCK on a presumably blocking socket.");
                    std::this_thread::sleep_for(std::chrono::milliseconds(10)); 
                    continue;
                } else if (errno == EBADF) {
                    log(LogLevel::ERROR, "Read error from CAN socket: Bad file descriptor (socket likely closed). Stopping loop.");
                    receiving_ = false;
                    break;
                }
                 log(LogLevel::ERROR, "Read error from CAN socket: " + std::string(strerror(errno)) + ". Stopping loop.");
                 receiving_ = false; // 在其他读取错误时停止循环
                 break;
            }

            if (nbytes == 0) { // read 返回 0 通常表示连接已关闭 (对于 RAW 套接字，这通常意味着 shutdown(SHUT_RD) 被调用)
                log(LogLevel::INFO, "Read 0 bytes from CAN socket for " + interface_name_ + ". Socket gracefully shut down or EOF. Stopping loop.");
                receiving_ = false; // 假设套接字已关闭，准备退出循环
                break;
            }

            // 检查读取的字节数是否等于一个完整的 CAN 帧大小
            if (nbytes < (ssize_t)sizeof(struct can_frame)) {
                log(LogLevel::WARNING, "Incomplete CAN frame received on " + interface_name_ + ". Read " + std::to_string(nbytes) + " bytes.");
                continue; // 丢弃不完整的帧，继续下一次循环
            }

            // --- 处理接收到的有效 CAN 帧 --- 
            CanMessage msg; // 创建 CanMessage 对象
            msg.id = frame.can_id; // 复制 CAN ID (包含标志位)
            msg.dlc = frame.can_dlc; // 复制数据长度码 (DLC)
            // 从 can_frame.data 复制数据到 CanMessage.data (vector)
            msg.data.assign(frame.data, frame.data + frame.can_dlc);
            msg.timestamp = std::chrono::system_clock::now(); // 记录接收时间戳
            
            // Log the received frame (optional, can be verbose)
            // std::stringstream ss_data;
            // for(size_t i = 0; i < msg.data.size(); ++i) ss_data << std::hex << std::setw(2) << std::setfill('0') << (int)msg.data[i] << " ";
            // log(LogLevel::INFO, "Received CAN Frame - ID: 0x" + std::to_string(msg.id) + " DLC: " + std::to_string(msg.dlc) + " Data: [ " + ss_data.str() + "]");

            if (!queue.try_push(std::move(msg))) { // 将消息移动到线程安全队列中
                log(LogLevel::WARNING, "Failed to push CAN message to queue (queue might be full) for " + interface_name_ + ".");
            }
        } // end if (activity > 0 && FD_ISSET(socket_fd_, &read_fds))
    } // end while (receiving_.load())
#else // 如果不是 Linux 系统
    log(LogLevel::WARNING, "CAN receive_loop is a stub on non-Linux platforms.");
    // 非 Linux 平台的占位实现，接收线程会一直休眠
    while(receiving_.load()) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    log(LogLevel::INFO, "Exiting receive loop for " + interface_name_ + ".");
}

// 发送 CAN 帧 (可选功能, 仅 Linux)
bool CanInterface::send_frame(unsigned int id, const std::vector<unsigned char>& data) {

    // 检查接口是否准备好发送 (套接字有效且接收/发送逻辑已启动或有单独的打开状态)
    // 这里使用 receiving_ 标志可能不完全准确，如果只想发送而不接收，需要调整逻辑
    // 或者添加一个独立的 is_open_ 成员变量
    if (socket_fd_ == -1) { // 仅检查套接字是否有效
        log(LogLevel::ERROR, "Cannot send frame: interface " + interface_name_ + " not open or ready.");
        return false;
    }
    // 检查数据长度是否超过 CAN 标准帧的最大长度 (8 字节)
    if (data.size() > CAN_MAX_DLEN) { // CAN_MAX_DLEN is usually 8, defined in linux/can.h
        log(LogLevel::ERROR, "CAN data payload cannot exceed " + std::to_string(CAN_MAX_DLEN) + " bytes.");
        return false;
    }

    // 准备要发送的 CAN 帧结构
    struct can_frame frame;
    frame.can_id = id; // 设置 CAN ID
    frame.can_dlc = static_cast<unsigned char>(data.size()); // 设置数据长度码 (DLC)
    std::memcpy(frame.data, data.data(), data.size()); // 将数据从 vector 复制到 can_frame.data

    std::stringstream ss_data;
    for(size_t i = 0; i < data.size(); ++i) ss_data << std::hex << std::setw(2) << std::setfill('0') << (int)data[i] << " ";
    log(LogLevel::INFO, "Attempting to send CAN frame - ID: 0x" + std::to_string(id) + " DLC: " + std::to_string(frame.can_dlc) + " Data: [ " + ss_data.str() + "]");

    // 将 CAN 帧写入套接字
    ssize_t nbytes = write(socket_fd_, &frame, sizeof(struct can_frame));
    if (nbytes < 0) { // 写入发生错误
        log(LogLevel::ERROR, "CAN write error on " + interface_name_ + ": " + std::string(strerror(errno)));
        return false;
    }
    // 检查写入的字节数是否等于一个完整的 CAN 帧大小
    if (nbytes < (ssize_t)sizeof(struct can_frame)) {
        log(LogLevel::ERROR, "Incomplete CAN frame sent on " + interface_name_ + ". Sent " + std::to_string(nbytes) + " of " + std::to_string(sizeof(struct can_frame)) + " bytes.");
        return false;
    }
    log(LogLevel::INFO, "CAN frame sent successfully on " + interface_name_ + ".");
    return true; // 发送成功
#else // 如果不是 Linux 系统
    log(LogLevel::ERROR, "Sending CAN frames only supported on Linux.");
    return false;

}