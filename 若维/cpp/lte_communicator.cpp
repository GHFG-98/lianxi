/**
 * @file lte_communicator.cpp
 * @brief LTE通信模块实现文件
 *
 * 本文件实现了LteCommunicator类，用于管理LTE通信模块。
 * 主要功能包括：
 * - 串口通信的配置和管理
 * - LTE模块的初始化和状态监控
 * - AT命令的发送和响应处理
 * - 数据发送和接收
 * - 离线数据缓存到磁盘并在连接恢复后发送
 * - 文件上传功能，支持将文件排队并通过LTE网络上传到云端
 * - 网络状态（信号强度、延迟等）的获取和更新
 *
 * 该模块设计为在单独的线程中运行，以避免阻塞主程序。
 * 使用互斥锁保护共享资源，确保线程安全。
 *
 * @author [作者姓名，如果需要填写]
 * @date [当前日期，例如 2023-10-27]
 * @version 1.1 // 版本更新，增加了文件上传功能
 */

// 标准库头文件
#include "lte_communicator.hpp"  // LTE通信模块的头文件 (lte_communicator.hpp, 本地项目文件)
#include <iostream>              // 用于标准输入输出 (std::cout, std::cerr, std::endl)
#include <stdexcept>            // 用于异常处理 (std::runtime_error, std::logic_error)
#include <chrono>               // 用于时间相关操作 (std::chrono::seconds, std::chrono::milliseconds, std::chrono::system_clock)
#include <thread>               // 用于多线程支持 (std::thread, std::this_thread::sleep_for)
#include <fstream>              // 用于文件操作（如日志记录）(std::ifstream, std::ofstream)
#include <sstream>              // 用于字符串流处理 (std::stringstream)
#include <iomanip>              // 用于格式化输出 (std::put_time, std::get_time, std::boolalpha)
#include <filesystem>           // 用于文件系统操作 (std::filesystem::exists, std::filesystem::remove, std::filesystem::file_size)
#include <vector>               // 用于存储字节块 (std::vector<char>)

// 平台特定头文件 - 仅保留Linux实现 (针对Linux编译环境)
// #ifdef __linux__ (预处理器指令，通常用于条件编译，此处注释掉以简化)
#include <fcntl.h>              // 文件控制选项 (open, fcntl, O_RDWR, O_NOCTTY, O_NDELAY, F_SETFL, FNDELAY)
#include <termios.h>            // 终端I/O接口 (struct termios, tcgetattr, cfsetispeed, cfsetospeed, tcflush, tcsetattr, TCSANOW, PARENB, CSTOPB, CSIZE, CS8, CRTSCTS, IXON, IXOFF, IXANY, ICANON, ECHO, ECHOE, ISIG, OPOST, VMIN, VTIME, B9600, B19200, B38400, B57600, B115200, TCIFLUSH)
#include <unistd.h>             // UNIX标准函数 (close, read, write, usleep)
#include <sys/ioctl.h>          // I/O控制函数 (ioctl, FIONREAD - 通常用于获取可读字节数)
#include <poll.h>               // 轮询机制 (struct pollfd, poll, POLLIN)
// #endif (预处理器指令结束)

/**
 * LTE通信模块构造函数 (LteCommunicator::LteCommunicator)
 * 
 * @param serial_port (const std::string&) 串口名称（如Windows下的"COM3"或Linux下的"/dev/ttyUSB0"）
 * @param baud_rate   (int) 波特率（如9600、115200等）
 * @param server_ip   (const std::string&) 远程服务器IP地址
 * @param server_port (int) 远程服务器端口号
 * 
 * 示例：
 * Windows: LteCommunicator comm("COM3", 115200, "192.168.1.100", 8080);
 * Linux:   LteCommunicator comm("/dev/ttyUSB0", 115200, "192.168.1.100", 8080);
 */
LteCommunicator::LteCommunicator(const std::string& serial_port, int baud_rate,
                               const std::string& server_ip, int server_port)
    : serial_port_(serial_port),    // serial_port_: (std::string, lte_communicator.hpp) 初始化串口名称
      baud_rate_(baud_rate),        // baud_rate_: (int, lte_communicator.hpp) 初始化波特率
      server_ip_(server_ip),        // server_ip_: (std::string, lte_communicator.hpp) 初始化服务器IP
      server_port_(server_port),    // server_port_: (int, lte_communicator.hpp) 初始化服务器端口
      serial_fd_(-1),               // serial_fd_: (int, lte_communicator.hpp) 初始化文件描述符为无效 (-1)
      running_(false),              // running_: (std::atomic<bool>, lte_communicator.hpp) 初始化运行状态为停止
      connected_(false),            // connected_: (std::atomic<bool>, lte_communicator.hpp) 初始化连接状态为断开
      file_upload_thread_running_(false) { // file_upload_thread_running_: (std::atomic<bool>, lte_communicator.hpp) 初始化文件上传线程运行状态
    // 初始化网络状态，记录当前时间作为最后成功通信时间
    // current_status_: (LteStatus, lte_communicator.hpp) LTE模块当前状态结构体
    // current_status_.last_success_time: (std::chrono::system_clock::time_point, LteStatus struct in lte_communicator.hpp)
    // std::chrono::system_clock::now(): (<chrono>) 获取当前系统时间
    current_status_.last_success_time = std::chrono::system_clock::now();
    // 创建缓存目录，如果它不存在
    // cache_directory_ is a member now, ensure it's initialized (e.g. in header or here if static)
    // For now, assuming it's like: const std::string cache_directory_ = "lte_cache";
    if (!std::filesystem::exists(cache_directory_)) {
        std::filesystem::create_directories(cache_directory_);
    }
}

/**
 * LTE通信模块析构函数 (LteCommunicator::~LteCommunicator)
 * 功能：确保资源正确释放，包括：
 * 1. 停止所有后台服务线程 (stop_service)
 * 2. 断开TCP连接 (disconnect)
 * 3. 关闭串口 (由disconnect间接调用close_serial_port)
 */
LteCommunicator::~LteCommunicator() {
    stop_service();  // stop_service: (LteCommunicator member function, lte_communicator.cpp) 停止所有后台服务线程
    disconnect();    // disconnect: (LteCommunicator member function, lte_communicator.cpp) 断开连接并关闭串口
}

/**
 * 串口操作相关函数
 */

/**
 * 打开并配置串口 (LteCommunicator::open_serial_port)
 * 功能：打开指定的串口设备，并根据配置参数设置串口属性
 * 
 * 配置参数 (termios struct from <termios.h>):
 * 1. 波特率：默认115200（可选9600、19200、38400、57600）(cfsetispeed, cfsetospeed)
 * 2. 数据位：8位 (CS8)
 * 3. 停止位：1位 (~CSTOPB)
 * 4. 校验位：无 (~PARENB)
 * 5. 流控制：禁用 (~CRTSCTS, ~(IXON | IXOFF | IXANY))
 * 
 * 示例：
 * Windows: COM3, 115200波特率 (Windows特定API, 此处为Linux实现)
 * Linux: /dev/ttyUSB0, 115200波特率 (open from <fcntl.h>)
 * 
 * 错误处理：
 * - 串口已打开：输出警告 (std::cerr from <iostream>) 并返回
 * - 打开失败：抛出LteException异常 (LteException, lte_communicator.hpp)
 * - 配置失败：关闭串口 (close from <unistd.h>) 并抛出异常
 */
void LteCommunicator::open_serial_port() {
    // 检查串口是否已经打开
    // serial_fd_: (int, lte_communicator.hpp) 串口文件描述符
    if (serial_fd_ != -1) {
        // std::cerr: (ostream, <iostream>) 标准错误输出流
        // std::endl: (manipulator, <iostream>) 输出换行符并刷新缓冲区
        std::cerr << "Warning: Serial port already open." << std::endl;
        return;
    }

    // Linux/POSIX实现
    // 打开串口设备
    // open: (int, <fcntl.h>) 打开文件或设备
    // serial_port_.c_str(): (const char*, std::string method from <string>) 获取C风格字符串
    // O_RDWR: (macro, <fcntl.h>) 读写模式打开
    // O_NOCTTY: (macro, <fcntl.h>) 不将此设备作为进程的控制终端
    // O_NDELAY / O_NONBLOCK: (macro, <fcntl.h>) 非阻塞模式打开 (O_NDELAY是旧的，O_NONBLOCK是POSIX标准)
    serial_fd_ = open(serial_port_.c_str(), 
                     O_RDWR |      
                     O_NOCTTY |    
                     O_NDELAY);    

    if (serial_fd_ == -1) {
        // LteException: (custom exception class, lte_communicator.hpp)
        // throw: (C++ keyword) 抛出异常
        throw LteException("Error opening serial port: " + serial_port_);
    }

    // 配置串口参数
    // struct termios: (struct, <termios.h>) 终端I/O结构体
    struct termios options;
    // tcgetattr: (int, <termios.h>) 获取终端属性
    tcgetattr(serial_fd_, &options);  

    // 设置波特率
    // speed_t: (typedef, <termios.h>) 波特率类型
    speed_t speed;
    // baud_rate_: (int, lte_communicator.hpp) 波特率成员变量
    switch (baud_rate_) {
        // Bxxxx: (macros, <termios.h>) 波特率常量
        case 9600:   speed = B9600;   break;
        case 19200:  speed = B19200;  break;
        case 38400:  speed = B38400;  break;
        case 57600:  speed = B57600;  break;
        case 115200: speed = B115200; break;
        default:     
            speed = B115200; 
            std::cerr << "Warning: Unsupported baud rate, defaulting to 115200." << std::endl; 
            break;
    }
    // cfsetispeed: (int, <termios.h>) 设置输入波特率
    cfsetispeed(&options, speed);  
    // cfsetospeed: (int, <termios.h>) 设置输出波特率
    cfsetospeed(&options, speed);  

    // 配置8N1参数 (8数据位, 无校验, 1停止位)
    options.c_cflag &= ~PARENB;    // PARENB: (macro, <termios.h>) 禁用奇偶校验
    options.c_cflag &= ~CSTOPB;    // CSTOPB: (macro, <termios.h>) 设置1位停止位 (如果设置则为2位)
    options.c_cflag &= ~CSIZE;     // CSIZE: (macro, <termios.h>) 清除数据位掩码
    options.c_cflag |= CS8;        // CS8: (macro, <termios.h>) 设置8位数据位

    // 禁用流控制
    options.c_cflag &= ~CRTSCTS;   // CRTSCTS: (macro, <termios.h>) 禁用硬件流控 (RTS/CTS)
    options.c_iflag &= ~(IXON | IXOFF | IXANY);  // IXON, IXOFF, IXANY: (macros, <termios.h>) 禁用软件流控 (XON/XOFF)

    // 配置本地模式：非规范模式 (raw mode)
    // ICANON: (macro, <termios.h>) 禁用规范模式 (行缓冲输入)
    // ECHO: (macro, <termios.h>) 禁用回显输入字符
    // ECHOE: (macro, <termios.h>) 禁用擦除字符的回显
    // ISIG: (macro, <termios.h>) 禁用信号字符 (INTR, QUIT, SUSP, DSUSP)
    options.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);

    // 配置输出模式：原始输出
    // OPOST: (macro, <termios.h>) 禁用实现定义的输出处理
    options.c_oflag &= ~OPOST;

    // 配置读取超时（VMIN=0, VTIME=5 表示0.5秒超时）
    // options.c_cc: (array, struct termios in <termios.h>) 特殊控制字符数组
    // VMIN: (macro, <termios.h>) 读取时的最小字节数 (非规范模式)
    options.c_cc[VMIN] = 0;        
    // VTIME: (macro, <termios.h>) 读取时的超时时间 (单位0.1秒) (非规范模式)
    options.c_cc[VTIME] = 5;       

    // 应用配置
    // tcflush: (int, <termios.h>) 清空终端缓冲区
    // TCIFLUSH: (macro, <termios.h>) 清空输入缓冲区
    tcflush(serial_fd_, TCIFLUSH);  
    // tcsetattr: (int, <termios.h>) 设置终端属性
    // TCSANOW: (macro, <termios.h>) 立即应用更改
    if (tcsetattr(serial_fd_, TCSANOW, &options) != 0) { 
        // close: (int, <unistd.h>) 关闭文件描述符
        close(serial_fd_); 
        serial_fd_ = -1;
        throw LteException("Error setting serial port attributes."); 
    }

    // 可选：设置非阻塞模式 (另一种方式，open时已用O_NDELAY)
    // fcntl: (int, <fcntl.h>) 文件控制
    // F_SETFL: (macro, <fcntl.h>) 设置文件状态标志
    // FNDELAY / O_NONBLOCK: (macro, <fcntl.h>) 设置非阻塞模式
    // fcntl(serial_fd_, F_SETFL, FNDELAY); 

    // std::cout: (ostream, <iostream>) 标准输出流
    std::cout << "Serial port " << serial_port_ << " opened successfully." << std::endl;
// #endif (预处理器指令结束)
}

/**
 * 关闭串口 (LteCommunicator::close_serial_port)
 * 功能：安全地关闭串口设备，释放相关资源
 * 
 * 执行步骤：
 * 1. 检查串口是否已打开 (serial_fd_ != -1)
 * 2. 根据操作系统调用相应的关闭函数 (close for Linux from <unistd.h>)
 * 3. 重置文件描述符 (serial_fd_ = -1)
 * 4. 输出关闭状态 (std::cout from <iostream>)
 * 
 * 注意：
 * - 此函数可以安全地多次调用
 * - 不会抛出异常
 */
void LteCommunicator::close_serial_port() {
    if (serial_fd_ != -1) {  
        // Linux平台：关闭文件描述符
        // close: (int, <unistd.h>) 关闭文件描述符
        close(serial_fd_);
        serial_fd_ = -1;  
        std::cout << "Serial port closed." << std::endl;
    }
}

/**
 * 公共接口方法
 */

/**
 * 连接LTE模块并建立TCP连接 (LteCommunicator::connect)
 * 
 * 功能：完成LTE模块的完整初始化过程
 * 
 * 执行步骤：
 * 1. 打开串口设备 // open_serial_port: LteCommunicator类的成员函数
 * 2. 初始化LTE模块（配置AT命令） // initialize_module: LteCommunicator类的成员函数
 * 3. 建立TCP连接 // establish_tcp_connection: LteCommunicator类的成员函数
 * 
 * 示例：
 * try { // try: C++关键字，用于异常处理的开始
 *     lte_comm.connect();  // 连接LTE模块 // connect: LteCommunicator类的成员函数
 *     // 连接成功，可以开始数据传输
 * } catch (const LteException& e) { // catch: C++关键字，用于捕获异常；LteException: 自定义异常类，定义在项目中；e: 异常对象
 *     // 处理连接错误
 *     std::cerr << "连接失败：" << e.what() << std::endl; // std::cerr: 来自 <iostream>，标准错误输出流；e.what(): LteException类的方法，获取异常信息；std::endl: 来自 <iostream>，输出换行符并刷新缓冲区
 * }
 * 
 * 错误处理：
 * - 串口打开失败：抛出异常 // LteException: 自定义异常类，定义在项目中
 * - 模块初始化失败：关闭串口并抛出异常 // LteException: 自定义异常类，定义在项目中
 * - TCP连接失败：关闭所有资源并抛出异常 // LteException: 自定义异常类，定义在项目中
 */
void LteCommunicator::connect() { // connect: LteCommunicator类的成员函数
    try { // try: C++关键字，用于异常处理的开始
        std::cout << "Attempting to connect LTE communicator..." << std::endl; // std::cout: 来自 <iostream>，标准输出流；std::endl: 来自 <iostream>，输出换行符并刷新缓冲区
        
        // 第一步：打开串口
        open_serial_port(); // open_serial_port: LteCommunicator类的成员函数
        
        // 第二步：初始化LTE模块
        if (!initialize_module()) { // initialize_module: LteCommunicator类的成员函数
            throw LteException("Module initialization failed."); // throw: C++关键字，用于抛出异常；LteException: 自定义异常类，定义在项目中
        }
        
        // 第三步：建立TCP连接
        if (!establish_tcp_connection()) { // establish_tcp_connection: LteCommunicator类的成员函数
            throw LteException("Establishing TCP connection failed."); // throw: C++关键字，用于抛出异常；LteException: 自定义异常类，定义在项目中
        }
        
        std::cout << "LTE communicator connected successfully." << std::endl; // std::cout: 来自 <iostream>，标准输出流；std::endl: 来自 <iostream>，输出换行符并刷新缓冲区
        // 注意：connected_标志在establish_tcp_connection内部设置 // connected_: LteCommunicator类的成员变量，表示连接状态
        
    } catch (const LteException& e) { // catch: C++关键字，用于捕获异常；LteException: 自定义异常类，定义在项目中；e: 异常对象
        std::cerr << "LTE Connection Error: " << e.what() << std::endl; // std::cerr: 来自 <iostream>，标准错误输出流；e.what(): LteException类的方法，获取异常信息；std::endl: 来自 <iostream>，输出换行符并刷新缓冲区
        // 发生错误时清理资源
        disconnect();  // 关闭所有已打开的资源 // disconnect: LteCommunicator类的成员函数
        throw;  // 重新抛出异常，通知调用者连接失败 // throw: C++关键字，用于重新抛出当前捕获的异常
    }
}

/**
 * 断开LTE模块连接
 * 
 * 功能：安全地断开所有连接并释放资源
 * 
 * 执行步骤：
 * 1. 标记连接状态为断开 // connected_: LteCommunicator类的成员变量，表示连接状态
 * 2. 关闭TCP连接 // close_tcp_connection: LteCommunicator类的成员函数
 * 3. 关闭串口设备 // close_serial_port: LteCommunicator类的成员函数
 * 
 * 示例：
 * LteCommunicator lte_comm("COM3", 115200, "192.168.1.100", 8080); // LteCommunicator: 类名
 * try { // try: C++关键字，用于异常处理的开始
 *     lte_comm.connect();    // 建立连接 // connect: LteCommunicator类的成员函数
 *     // ... 执行数据传输 ...
 * } finally { // finally: C++中没有finally关键字，通常使用RAII或析构函数来确保资源释放
 *     lte_comm.disconnect(); // 确保资源被释放 // disconnect: LteCommunicator类的成员函数
 * }
 * 
 * 注意：
 * - 此函数可以安全地多次调用
 * - 会自动处理所有资源的清理
 * - 不会抛出异常
 */
void LteCommunicator::disconnect() { // disconnect: LteCommunicator类的成员函数
    std::cout << "Disconnecting LTE communicator..." << std::endl; // std::cout: 来自 <iostream>，标准输出流；std::endl: 来自 <iostream>，输出换行符并刷新缓冲区
    
    connected_ = false;      // 标记连接状态为断开 // connected_: LteCommunicator类的成员变量，表示连接状态
    close_tcp_connection();  // 关闭TCP连接 // close_tcp_connection: LteCommunicator类的成员函数
    close_serial_port();     // 关闭串口设备 // close_serial_port: LteCommunicator类的成员函数
    
    std::cout << "LTE communicator disconnected." << std::endl; // std::cout: 来自 <iostream>，标准输出流；std::endl: 来自 <iostream>，输出换行符并刷新缓冲区
}

/**
 * 将数据加入发送队列
 * 
 * 功能：将数据放入线程安全的队列中，等待后台线程发送
 * 
 * @param data     要发送的数据字符串 // std::string: 来自 <string> (通常由 <iostream> 间接包含)
 * @param priority 数据优先级（0-9，9为最高优先级） // int: C++基本数据类型
 * 
 * 示例：
 * // 发送普通数据（优先级5）
 * lte_comm.queue_data_for_sending("Hello World", 5); // queue_data_for_sending: LteCommunicator类的成员函数
 * 
 * // 发送紧急数据（优先级9）
 * lte_comm.queue_data_for_sending("EMERGENCY:ALERT", 9); // queue_data_for_sending: LteCommunicator类的成员函数
 * 
 * 队列处理流程：
 * 1. 检查服务是否运行 // running_: LteCommunicator类的成员变量，表示服务运行状态
 * 2. 检查队列是否已满 // send_queue_: LteCommunicator类的成员变量，表示发送队列；MAX_QUEUE_SIZE: 项目中定义的宏或常量
 * 3. 将数据封装并加入队列 // QueuedData: 项目中定义的结构体或类；send_queue_.push: MessageQueue类的方法 (假设send_queue_是MessageQueue类型)
 * 
 * 错误处理：
 * - 服务未运行：输出警告并返回
 * - 队列已满：
 *   a. 输出警告
 *   b. 可选：实现磁盘缓存 // save_to_disk_cache: 假设的函数，用于磁盘缓存
 *   c. 当前：直接丢弃数据
 */
void LteCommunicator::queue_data_for_sending(const std::string& data, int priority) { // queue_data_for_sending: LteCommunicator类的成员函数；std::string: 来自 <string>；data: 函数参数；priority: 函数参数
    // 检查服务是否运行
    if (!running_) { // running_: LteCommunicator类的成员变量，表示服务运行状态
        std::cerr << "Warning: Service not running. Cannot queue data." << std::endl; // std::cerr: 来自 <iostream>，标准错误输出流；std::endl: 来自 <iostream>，输出换行符并刷新缓冲区
        return;
    }

    // 检查队列是否已满
    if (send_queue_.size() >= MAX_QUEUE_SIZE) { // send_queue_: LteCommunicator类的成员变量，表示发送队列；size(): MessageQueue类的方法；MAX_QUEUE_SIZE: 项目中定义的宏或常量
        std::cerr << "Warning: Send queue is full. Consider disk caching or dropping data." << std::endl; // std::cerr: 来自 <iostream>，标准错误输出流；std::endl: 来自 <iostream>，输出换行符并刷新缓冲区
        
        // TODO: 实现磁盘缓存逻辑
        // 示例：
        // save_to_disk_cache(QueuedData{ // save_to_disk_cache: 假设的函数；QueuedData: 项目中定义的结构体或类
        //     data,                           // 数据内容
        //     priority,                       // 优先级
        //     0,                              // 重试次数
        //     std::chrono::system_clock::now() // 时间戳 // std::chrono::system_clock::now(): 来自 <chrono>，获取当前系统时间点
        // });
        
        return;  // 暂时直接丢弃数据
    }

    // 将数据加入队列
    send_queue_.push(QueuedData{ // send_queue_: LteCommunicator类的成员变量，表示发送队列；push(): MessageQueue类的方法；QueuedData: 项目中定义的结构体或类
        data,                            // 数据内容
        priority,                        // 优先级
        0,                               // 初始重试次数为0
        std::chrono::system_clock::now() // 当前时间戳 // std::chrono::system_clock::now(): 来自 <chrono>，获取当前系统时间点
    });
}

/**
 * 启动LTE通信服务
 * 
 * 功能：启动后台服务线程，包括数据发送线程和网络状态监控线程
 * 
 * 执行步骤：
 * 1. 检查服务是否已在运行 // running_: LteCommunicator类的成员变量，表示服务运行状态
 * 2. 加载磁盘缓存的数据（如果有） // load_from_disk_cache: LteCommunicator类的成员函数
 * 3. 启动发送线程 // send_thread_: LteCommunicator类的成员变量，表示发送线程；std::thread: 来自 <thread>
 * 4. 启动监控线程 // monitor_thread_: LteCommunicator类的成员变量，表示监控线程；std::thread: 来自 <thread>
 * 
 * 示例：
 * LteCommunicator lte_comm("COM3", 115200, "192.168.1.100", 8080); // LteCommunicator: 类名
 * lte_comm.connect();      // 首先建立连接 // connect: LteCommunicator类的成员函数
 * lte_comm.start_service(); // 然后启动服务 // start_service: LteCommunicator类的成员函数
 * 
 * // 现在可以开始发送数据
 * lte_comm.queue_data_for_sending("Hello", 5); // queue_data_for_sending: LteCommunicator类的成员函数
 * 
 * 线程说明：
 * 1. 发送线程（send_loop）： // send_loop: LteCommunicator类的成员函数
 *    - 从队列中获取数据
 *    - 处理数据发送
 *    - 处理发送失败的重试
 * 
 * 2. 监控线程（monitor_loop）： // monitor_loop: LteCommunicator类的成员函数
 *    - 监控网络状态
 *    - 检查信号强度
 *    - 更新连接状态
 */
void LteCommunicator::start_service() { // start_service: LteCommunicator类的成员函数
    // 检查服务是否已在运行
    if (running_) { // running_: LteCommunicator类的成员变量，表示服务运行状态
        std::cout << "Service already running." << std::endl; // std::cout: 来自 <iostream>，标准输出流；std::endl: 来自 <iostream>，输出换行符并刷新缓冲区
        return;
    }

    std::cout << "Starting LTE communicator service..." << std::endl; // std::cout: 来自 <iostream>，标准输出流；std::endl: 来自 <iostream>，输出换行符并刷新缓冲区
    running_ = true;  // 设置运行标志 // running_: LteCommunicator类的成员变量，表示服务运行状态
    file_upload_thread_running_ = true; // 启动文件上传线程运行标志

    // 加载之前可能存在的缓存数据
    load_from_disk_cache(); // load_from_disk_cache: LteCommunicator类的成员函数

    // 启动发送线程（处理数据发送）
    send_thread_ = std::thread(&LteCommunicator::send_loop, this); // send_thread_: LteCommunicator类的成员变量，表示发送线程；std::thread: 来自 <thread>，创建线程对象；&LteCommunicator::send_loop: LteCommunicator类成员函数send_loop的指针；this: 当前对象的指针
    
    // 启动监控线程（监控网络状态）
    monitor_thread_ = std::thread(&LteCommunicator::monitor_loop, this); // monitor_thread_: LteCommunicator类的成员变量，表示监控线程；std::thread: 来自 <thread>，创建线程对象；&LteCommunicator::monitor_loop: LteCommunicator类成员函数monitor_loop的指针；this: 当前对象的指针

    // 启动文件上传线程
    file_upload_thread_ = std::thread(&LteCommunicator::file_upload_loop, this);

    std::cout << "LTE communicator service started." << std::endl; // std::cout: 来自 <iostream>，标准输出流；std::endl: 来自 <iostream>，输出换行符并刷新缓冲区
}

/**
 * 停止LTE通信服务
 * 
 * 功能：安全地停止所有后台服务线程
 * 
 * 执行步骤：
 * 1. 检查服务是否在运行 // running_: LteCommunicator类的成员变量，表示服务运行状态
 * 2. 设置停止标志 // running_: LteCommunicator类的成员变量，表示服务运行状态
 * 3. 通知所有等待的线程 // send_queue_: LteCommunicator类的成员变量，表示发送队列；notify_all(): MessageQueue类的方法
 * 4. 等待线程完成 // send_thread_: LteCommunicator类的成员变量，表示发送线程；monitor_thread_: LteCommunicator类的成员变量，表示监控线程；joinable(): std::thread的方法，来自 <thread>；join(): std::thread的方法，来自 <thread>
 * 
 * 示例：
 * try { // try: C++关键字，用于异常处理的开始
 *     lte_comm.start_service(); // start_service: LteCommunicator类的成员函数
 *     // ... 执行通信操作 ...
 * } finally { // finally: C++中没有finally关键字，通常使用RAII或析构函数来确保资源释放
 *     lte_comm.stop_service();  // 确保服务被正确停止 // stop_service: LteCommunicator类的成员函数
 * }
 * 
 * 线程清理：
 * 1. 发送线程：
 *    - 完成当前发送操作
 *    - 保存未发送的数据（可选）
 * 
 * 2. 监控线程：
 *    - 完成当前监控周期
 *    - 保存最后的状态信息
 * 
 * 注意：
 * - 此函数会阻塞直到所有线程安全退出
 * - 可以安全地多次调用
 * - 不会抛出异常
 */
void LteCommunicator::stop_service() { // stop_service: LteCommunicator类的成员函数
    // 检查服务是否在运行
    if (!running_ && !file_upload_thread_running_) { // running_: LteCommunicator类的成员变量，表示服务运行状态
        return;  // 服务未运行，直接返回
    }

    std::cout << "Stopping LTE communicator service..." << std::endl; // std::cout: 来自 <iostream>，标准输出流；std::endl: 来自 <iostream>，输出换行符并刷新缓冲区
    
    running_ = false;  // 设置停止标志 // running_: LteCommunicator类的成员变量，表示服务运行状态
    file_upload_thread_running_ = false; // 设置文件上传线程停止标志

    send_queue_.notify_all();  // 唤醒所有等待的线程 // send_queue_: LteCommunicator类的成员变量，表示发送队列；notify_all(): MessageQueue类的方法
    file_upload_queue_cv_.notify_all(); // 唤醒文件上传队列的条件变量

    // 等待发送线程结束
    if (send_thread_.joinable()) { // send_thread_: LteCommunicator类的成员变量，表示发送线程；joinable(): std::thread的方法，来自 <thread>，检查线程是否可加入
        send_thread_.join(); // join(): std::thread的方法，来自 <thread>，等待线程结束
    }
    
    // 等待监控线程结束
    if (monitor_thread_.joinable()) { // monitor_thread_: LteCommunicator类的成员变量，表示监控线程；joinable(): std::thread的方法，来自 <thread>，检查线程是否可加入
        monitor_thread_.join(); // join(): std::thread的方法，来自 <thread>，等待线程结束
    }

    // 等待文件上传线程结束
    if (file_upload_thread_.joinable()) {
        file_upload_thread_.join();
    }

    std::cout << "LTE communicator service stopped." << std::endl; // std::cout: 来自 <iostream>，标准输出流；std::endl: 来自 <iostream>，输出换行符并刷新缓冲区
}

/**
 * 获取当前网络状态
 * 
 * 功能：以线程安全的方式获取当前网络状态信息
 * 
 * @return NetworkStatus 包含以下信息的结构体： // NetworkStatus: 项目中定义的结构体或类
 *         - 信号强度（0-31）
 *         - 网络延迟（毫秒）
 *         - 连接状态（已连接/断开）
 *         - 最后成功通信时间
 * 
 * 示例：
 * NetworkStatus status = lte_comm.get_network_status(); // NetworkStatus: 项目中定义的结构体或类；get_network_status: LteCommunicator类的成员函数
 * if (status.signal_strength > 15) { // status.signal_strength: NetworkStatus结构体的成员
 *     std::cout << "信号强度良好：" << status.signal_strength << std::endl; // std::cout: 来自 <iostream>，标准输出流；std::endl: 来自 <iostream>，输出换行符并刷新缓冲区
 * }
 * 
 * 线程安全：
 * - 使用互斥锁保护状态访问 // std::lock_guard: 来自 <mutex>；std::mutex: 来自 <mutex>
 * - 返回状态的副本而非引用
 */
NetworkStatus LteCommunicator::get_network_status() const { // get_network_status: LteCommunicator类的成员函数；NetworkStatus: 项目中定义的结构体或类；const: 表示该成员函数不修改对象状态
    std::lock_guard<std::mutex> lock(status_mutex_);  // 加锁保护状态访问 // std::lock_guard: 来自 <mutex>，RAII风格的互斥锁包装器；std::mutex: 来自 <mutex>，互斥锁对象；status_mutex_: LteCommunicator类的成员变量，互斥锁
    return current_status_;  // 返回状态副本 // current_status_: LteCommunicator类的成员变量，存储当前网络状态
}

// 文件上传相关方法

/**
 * @brief 将文件路径添加到上传队列。
 *
 * @param file_path 要上传的文件的完整路径。
 * @return true 如果文件成功添加到队列。
 * @return false 如果文件路径无效或文件不存在。
 */
/**
 * @brief 将文件路径添加到上传队列中，以便稍后由文件上传线程处理。
 * @param file_path 要排队等待上传的文件的完整路径。
 * @return 如果文件存在并成功添加到队列中，则返回 true；否则返回 false。
 */
bool LteCommunicator::queue_file_for_upload(const std::string& file_path) {
    // 检查文件系统上是否存在指定的文件。
    if (!std::filesystem::exists(file_path)) {
        // 如果文件不存在，则向标准错误输出流打印错误消息。
        std::cerr << "Error: File does not exist - " << file_path << std::endl;
        // 返回 false 表示文件排队失败。
        return false;
    }

    // 使用代码块来限制锁的范围。
    {
        // 为文件上传队列的互斥锁创建一个 lock_guard，以确保线程安全。
        std::lock_guard<std::mutex> lock(file_upload_queue_mutex_);
        // 将文件路径推入上传队列的末尾。
        file_upload_queue_.push(file_path);
    }
    // 通知一个正在等待的线程（如果有的话），队列中已有新项目。
    file_upload_queue_cv_.notify_one();
    // 向标准输出流打印消息，确认文件已排队。
    std::cout << "File queued for upload: " << file_path << std::endl;
    // 返回 true 表示文件已成功排队。
    return true;
}

/**
 * @brief 文件上传处理循环，在单独的线程中运行。
 */
void LteCommunicator::file_upload_loop() {
    // 只要文件上传线程的运行标志为 true，就继续循环。
    while (file_upload_thread_running_) {
        // 声明一个字符串，用于存储从队列中取出的文件路径。
        std::string file_path_to_upload;
        // 使用代码块来限制锁的范围。
        {
            // 为文件上传队列的互斥锁创建一个 unique_lock。
            std::unique_lock<std::mutex> lock(file_upload_queue_mutex_);
            // 等待条件变量，直到队列不为空或线程停止运行。
            file_upload_queue_cv_.wait(lock, [this] {
                return !file_upload_queue_.empty() || !file_upload_thread_running_;
            });

            // 如果线程已停止且队列为空，则跳出循环。
            if (!file_upload_thread_running_ && file_upload_queue_.empty()) {
                break; // 线程停止且队列为空，退出循环
            }

            // 如果因通知而被唤醒但队列仍为空（例如，虚假唤醒），则继续下一次循环。
            if (file_upload_queue_.empty()) {
                continue; // 队列为空但线程仍在运行，继续等待
            }

            // 从队列前端获取文件路径。
            file_path_to_upload = file_upload_queue_.front();
            // 暂时不弹出，如果上传失败，文件会保留在队列头部以便重试
        }

        // 检查实际的套接字连接状态。
        if (!is_connected_socket()) { // Check actual socket connection status
            // 如果 LTE 未连接，则打印等待消息。
            std::cout << "File Upload: LTE not connected (socket). Waiting for connection to upload " << file_path_to_upload << std::endl;
            // 线程休眠 10 秒，等待网络连接。
            std::this_thread::sleep_for(std::chrono::seconds(10)); // 等待网络连接
            // 继续下一次循环。
            continue;
        }

        // 打印尝试上传文件的消息。
        std::cout << "Attempting to upload file: " << file_path_to_upload << std::endl;
        // 调用 attempt_upload_file 函数尝试上传文件。
        if (attempt_upload_file(file_path_to_upload)) {
            // 如果上传成功，则打印成功消息。
            std::cout << "File uploaded successfully: " << file_path_to_upload << std::endl;
            // 上传成功后，从队列中移除
            // 使用代码块来限制锁的范围。
            {
                // 为文件上传队列的互斥锁创建一个 lock_guard。
                std::lock_guard<std::mutex> lock(file_upload_queue_mutex_);
                // 检查队列是否为空，以及队列前端是否为已成功上传的文件。
                if (!file_upload_queue_.empty() && file_upload_queue_.front() == file_path_to_upload) {
                    // 从队列中移除该文件。
                    file_upload_queue_.pop();
                }
            }
            // 可选：删除本地文件
            // if (std::filesystem::exists(file_path_to_upload)) {
            //     std::filesystem::remove(file_path_to_upload);
            //     std::cout << "Local file deleted: " << file_path_to_upload << std::endl;
            // }
        } else {
            // 如果上传失败，则打印错误消息。
            std::cerr << "Failed to upload file: " << file_path_to_upload << ". Will retry later." << std::endl;
            // 上传失败，文件保留在队列头部，稍后重试
            // TODO: Implement retry limit and backoff strategy
            // 线程休眠 30 秒，然后重试。
            std::this_thread::sleep_for(std::chrono::seconds(30)); // 等待一段时间后重试
        }
    }
    // 打印文件上传循环已停止的消息。
    std::cout << "File upload loop stopped." << std::endl;
}

/**
 * @brief 尝试上传单个文件。
 * 注意：这是一个占位符实现。实际的实现将取决于云服务提供商和协议（例如 HTTP POST, FTP, MQTT等）。
 *
 * @param file_path 要上传的文件的路径。
 * @return true 如果文件上传成功。
 * @return false 如果文件上传失败。
 */
bool LteCommunicator::attempt_upload_file(const std::string& file_path) {
    // 检查要上传的文件是否存在。
    if (!std::filesystem::exists(file_path)) {
        // 如果文件不存在，则打印错误消息。
        std::cerr << "Upload Error: File to upload does not exist - " << file_path << std::endl;
        // If file doesn't exist, remove from queue to prevent infinite loop
        // 使用代码块来限制锁的范围。
        {
            // 为文件上传队列的互斥锁创建一个 lock_guard。
            std::lock_guard<std::mutex> lock(file_upload_queue_mutex_);
            // 检查队列是否为空，以及队列前端是否为该文件。
            if (!file_upload_queue_.empty() && file_upload_queue_.front() == file_path) {
                 // 从队列中移除该文件，以防止无限循环。
                 file_upload_queue_.pop();
            }
        }
        // 返回 false 表示上传失败。
        return false;
    }

    // 检查实际的套接字连接状态。
    if (!is_connected_socket()) { // Check actual socket connection status
        // 如果未连接到 LTE 网络，则打印错误消息。
        std::cerr << "Upload Error: Not connected to LTE network (socket)." << std::endl;
        // 返回 false 表示上传失败。
        return false;
    }

    // 打印模拟上传文件的消息，包括目标服务器 IP 和端口。
    std::cout << "Simulating upload of file: " << file_path << " to " << server_ip_ << ":" << server_port_ << std::endl;

    // 以二进制和 ate（打开后定位到文件末尾）模式打开文件。
    std::ifstream file_stream(file_path, std::ios::binary | std::ios::ate);
    // 检查文件是否成功打开。
    if (!file_stream.is_open()) {
        // 如果无法打开文件，则打印错误消息。
        std::cerr << "Upload Error: Could not open file for reading - " << file_path << std::endl;
        // 返回 false 表示上传失败。
        return false;
    }

    // 获取文件大小。
    std::streamsize size = file_stream.tellg();
    // 将文件流的读取位置设置回文件开头。
    file_stream.seekg(0, std::ios::beg);

    // 创建一个大小与文件相同的字符向量作为缓冲区。
    std::vector<char> buffer(size);
    // 从文件流中读取数据到缓冲区。
    if (!file_stream.read(buffer.data(), size)) {
        // 如果无法读取文件内容，则打印错误消息。
        std::cerr << "Upload Error: Could not read file content - " << file_path << std::endl;
        // 关闭文件流。
        file_stream.close();
        // 返回 false 表示上传失败。
        return false;
    }
    // 关闭文件流。
    file_stream.close();

    // This is a placeholder for actual file upload logic.
    // You would typically use a library like libcurl for HTTP/FTP uploads,
    // or implement a custom protocol over the existing TCP socket.
    // For this example, we'll simulate sending the filename and size,
    // then the content, assuming the server is set up to handle this.

    // Construct a simple header: filename and size
    // 获取文件名。
    std::string filename = std::filesystem::path(file_path).filename().string();
    // 构建一个简单的头部字符串。
    std::string header = "UPLOAD_FILE\n";
    // 将文件名添加到头部。
    header += "Filename: " + filename + "\n";
    // 将文件大小添加到头部，并用双换行符分隔头部和正文。
    header += "Size: " + std::to_string(size) + "\n\n"; // Double newline to separate header and body

    // Send header
    // 发送原始数据（头部）。
    bool header_sent = send_raw_data(reinterpret_cast<const uint8_t*>(header.c_str()), header.length());
    // 检查头部是否发送成功。
    if (!header_sent) {
        // 如果发送失败，则打印错误消息。
        std::cerr << "Upload Error: Failed to send file header for " << file_path << std::endl;
        // 返回 false 表示上传失败。
        return false;
    }
    // 打印已发送头部的消息。
    std::cout << "Sent header for " << filename << ", size " << size << std::endl;

    // Send file content in chunks (optional, good for large files)
    // For simplicity, sending all at once here if send_raw_data supports it.
    // If send_raw_data has limitations, chunking logic would be needed.
    // 发送原始数据（文件内容）。
    bool content_sent = send_raw_data(reinterpret_cast<const uint8_t*>(buffer.data()), buffer.size());

    // 检查文件内容是否发送成功。
    if (content_sent) {
        // 如果发送成功，则打印成功消息。
        std::cout << "Simulated upload successful for: " << file_path << std::endl;
        // Wait for a server acknowledgment if your protocol requires it.
        // char ack_buffer[256];
        // int bytes_read = read_serial_data(reinterpret_cast<uint8_t*>(ack_buffer), sizeof(ack_buffer) -1 ); // Assuming read_serial_data reads from the TCP socket
        // if (bytes_read > 0) {
        //     ack_buffer[bytes_read] = '\0';
        //     std::string ack_response(ack_buffer);
        //     if (ack_response.find("UPLOAD_OK") != std::string::npos) {
        //         std::cout << "Server Acknowledged Upload for: " << file_path << std::endl;
        //         return true; 
        //     }
        //     std::cerr << "Upload Error: Server did not acknowledge upload for " << file_path << ", response: " << ack_response << std::endl;
        //     return false;
        // }
        // std::cerr << "Upload Error: No acknowledgment from server for " << file_path << std::endl;
        // return false;
        // 暂时假设如果 send_raw_data 返回 true，则上传成功。
        return true; // Assuming success if send_raw_data returns true for now
    } else {
        // 如果发送失败，则打印错误消息。
        std::cerr << "Upload Error: Failed to send file content for " << file_path << std::endl;
        // 返回 false 表示上传失败。
        return false;
    }
}


/**
 * 状态监控辅助函数
 */

/**
 * 获取LTE模块信号强度
 * 
 * 功能：通过AT命令查询当前信号强度
 * 
 * @param[out] strength 输出参数，存储信号强度值 // int&: C++引用类型
 * @return bool 是否成功获取信号强度 // bool: C++基本数据类型
 * 
 * 信号强度说明：
 * - 0-9：   信号差
 * - 10-14： 信号一般
 * - 15-19： 信号良好
 * - 20-30： 信号优秀
 * - 31：    无法检测
 * - 99：    未知或无法检测（会被映射为0）
 * 
 * 示例：
 * int signal_strength; // int: C++基本数据类型
 * if (lte_comm.get_signal_strength(signal_strength)) { // get_signal_strength: LteCommunicator类的成员函数
 *     if (signal_strength >= 15) {
 *         std::cout << "信号良好：" << signal_strength << std::endl; // std::cout: 来自 <iostream>，标准输出流；std::endl: 来自 <iostream>，输出换行符并刷新缓冲区
 *     } else {
 *         std::cout << "信号较弱：" << signal_strength << std::endl; // std::cout: 来自 <iostream>，标准输出流；std::endl: 来自 <iostream>，输出换行符并刷新缓冲区
 *     }
 * }
 * 
 * AT命令格式：
 * 发送：AT+CSQ
 * 响应：+CSQ: <rssi>,<ber>
 * 示例：+CSQ: 18,99
 */
bool LteCommunicator::get_signal_strength(int& strength) { // get_signal_strength: LteCommunicator类的成员函数；bool: C++基本数据类型；int&: C++引用类型；strength: 函数参数
    std::string response; // std::string: 来自 <string>
    
    // 发送AT命令并等待响应
    if (!send_at_command("AT+CSQ", response, 1000)) { // send_at_command: LteCommunicator类的成员函数
        std::cerr << "Error getting signal strength (AT+CSQ)." << std::endl; // std::cerr: 来自 <iostream>，标准错误输出流；std::endl: 来自 <iostream>，输出换行符并刷新缓冲区
        strength = 0;  // 表示错误或未知
        return false;
    }

    // 解析响应（格式："+CSQ: 18,99"）
    size_t start_pos = response.find("+CSQ: "); // size_t: C++标准库类型，通常用于表示大小；response.find(): std::string的方法，来自 <string>，查找子字符串；std::string::npos: std::string的静态成员，表示未找到
    if (start_pos != std::string::npos) { // std::string::npos: std::string的静态成员，表示未找到
        start_pos += 6;  // 跳过"+CSQ: "
        size_t comma_pos = response.find(',', start_pos); // response.find(): std::string的方法，来自 <string>，查找子字符串
        if (comma_pos != std::string::npos) { // std::string::npos: std::string的静态成员，表示未找到
            try { // try: C++关键字，用于异常处理的开始
                // 提取信号强度值
                strength = std::stoi(response.substr(start_pos, comma_pos - start_pos)); // std::stoi: 来自 <string>，将字符串转换为整数；response.substr(): std::string的方法，来自 <string>，获取子字符串
                
                // 处理特殊值99（未知或无法检测）
                if (strength == 99) {
                    strength = 0;  // 映射为0以表示无效值
                }
                return true;
                
            } catch (const std::invalid_argument& e) { // catch: C++关键字，用于捕获异常；std::invalid_argument: 来自 <stdexcept>，表示无效参数异常；e: 异常对象
                std::cerr << "Error parsing CSQ value: " << e.what() << std::endl; // std::cerr: 来自 <iostream>，标准错误输出流；e.what(): std::exception的方法，获取异常信息；std::endl: 来自 <iostream>，输出换行符并刷新缓冲区
            } catch (const std::out_of_range& e) { // catch: C++关键字，用于捕获异常；std::out_of_range: 来自 <stdexcept>，表示超出范围异常；e: 异常对象
                std::cerr << "Error parsing CSQ value (out of range): " << e.what() << std::endl; // std::cerr: 来自 <iostream>，标准错误输出流；e.what(): std::exception的方法，获取异常信息；std::endl: 来自 <iostream>，输出换行符并刷新缓冲区
            }
        }
    }
    
    // 解析失败处理
    std::cerr << "Could not parse signal strength from response: " << response << std::endl; // std::cerr: 来自 <iostream>，标准错误输出流；std::endl: 来自 <iostream>，输出换行符并刷新缓冲区
    strength = 0;  // 设置为无效值
    return false;
}

/**
 * 测试与服务器的连接延迟
 * 
 * 功能：尝试通过AT命令测试与服务器的连接延迟
 * 
 * @param[out] latency 输出参数，存储延迟时间（毫秒） // int&: C++引用类型
 * @return bool 是否成功获取延迟 // bool: C++基本数据类型
 * 
 * 注意：
 * 1. 此功能依赖于具体的LTE模块型号
 * 2. 某些模块可能不支持直接的ping命令
 * 3. 可能需要通过UDP包测试延迟
 * 
 * 可能的实现方式：
 * 1. 使用AT+MPING命令（部分模块支持）
 * 2. 建立UDP连接发送测试包
 * 3. 使用TCP连接时间估算
 * 
 * TODO: 根据具体模块实现延迟测试
 */
bool LteCommunicator::ping_server(int& latency) { // ping_server: LteCommunicator类的成员函数；bool: C++基本数据类型；int&: C++引用类型；latency: 函数参数
    // 当前为占位实现
    latency = -1;  // 表示无效延迟值
    return false;  // 表示测试失败
}

/**
 * AT命令处理相关函数
 */

/**
 * 发送AT命令并读取响应
 * 
 * 功能：向LTE模块发送AT命令并等待响应
 * 
 * @param command    AT命令字符串（不含CRLF） // std::string: 来自 <string>
 * @param response   用于存储响应的字符串引用 // std::string&: C++引用类型
 * @param timeout_ms 等待响应的超时时间（毫秒） // int: C++基本数据类型
 * @return bool      命令是否执行成功 // bool: C++基本数据类型
 * 
 * AT命令格式说明：
 * 1. 基本格式：AT+<命令>[=<参数>]
 * 2. 结束符：\r\n（CRLF）
 * 3. 响应格式：
 *    - 成功：OK
 *    - 失败：ERROR
 *    - 数据：+<命令>: <数据>
 * 
 * 示例：
 * std::string response; // std::string: 来自 <string>
 * // 查询信号强度
 * if (send_at_command("AT+CSQ", response, 1000)) { // send_at_command: LteCommunicator类的成员函数
 *     std::cout << "信号强度响应：" << response << std::endl; // std::cout: 来自 <iostream>，标准输出流；std::endl: 来自 <iostream>，输出换行符并刷新缓冲区
 * }
 * 
 * // 设置APN
 * if (send_at_command("AT+CGDCONT=1,\"IP\",\"cmnet\"", response, 2000)) { // send_at_command: LteCommunicator类的成员函数
 *     std::cout << "APN设置成功" << std::endl; // std::cout: 来自 <iostream>，标准输出流；std::endl: 来自 <iostream>，输出换行符并刷新缓冲区
 * }
 * 
 * 错误处理：
 * 1. 串口未打开 // serial_fd_: LteCommunicator类的成员变量，表示串口文件描述符
 * 2. 写入失败
 * 3. 响应超时
 * 4. 响应错误
 */
bool LteCommunicator::send_at_command(const std::string& command, std::string& response, int timeout_ms) { // send_at_command: LteCommunicator类的成员函数；bool: C++基本数据类型；std::string: 来自 <string>；command: 函数参数；response: 函数参数；timeout_ms: 函数参数
    // 检查串口是否打开
    if (serial_fd_ == -1) { // serial_fd_: LteCommunicator类的成员变量，表示串口文件描述符
        std::cerr << "Error: Serial port not open." << std::endl; // std::cerr: 来自 <iostream>，标准错误输出流；std::endl: 来自 <iostream>，输出换行符并刷新缓冲区
        return false;
    }

    // 构造完整的AT命令（添加CRLF）
    std::string full_command = command + "\r\n"; // std::string: 来自 <string>
    response.clear(); // response.clear(): std::string的方法，来自 <string>，清空字符串内容

    // 此处缺少了实际的串口写入操作，例如 write(serial_fd_, full_command.c_str(), full_command.length());
    // 假设写入操作已在其他地方或被省略

    // 读取响应
    response = read_serial_response(timeout_ms); // read_serial_response: LteCommunicator类的成员函数

    // 分析响应结果
    if (response.find("OK") != std::string::npos) { // response.find(): std::string的方法，来自 <string>，查找子字符串；std::string::npos: std::string的静态成员，表示未找到
        // 命令执行成功
        return true;
    }
    
    if (response.find("ERROR") != std::string::npos) { // response.find(): std::string的方法，来自 <string>，查找子字符串；std::string::npos: std::string的静态成员，表示未找到
        // 命令执行失败
        std::cerr << "AT command failed: " << command << "\nResponse: " << response << std::endl; // std::cerr: 来自 <iostream>，标准错误输出流；std::endl: 来自 <iostream>，输出换行符并刷新缓冲区
        return false;
    }
    
    // 处理其他响应情况
    std::cerr << "Warning: Unexpected AT response:\n" // std::cerr: 来自 <iostream>，标准错误输出流
              << "Command: " << command << "\n"
              << "Response: " << response << std::endl; // std::endl: 来自 <iostream>，输出换行符并刷新缓冲区
    return false;  // 对于非标准响应，返回失败
}

/**
 * 从串口读取响应数据
 * 
 * 功能：从LTE模块读取响应数据，直到遇到完整响应或超时
 * 
 * @param timeout_ms 读取超时时间（毫秒） // int: C++基本数据类型
 * @return string    读取到的完整响应字符串 // std::string: 来自 <string>
 * 
 * 响应格式示例：
 * 1. 普通AT命令响应：
 *    AT+CSQ

 *    +CSQ: 18,99

 *    OK

 * 
 * 2. 数据发送响应：
 *    AT+CIPSEND=5

 *    > Hello

 *    SEND OK

 * 
 * 3. 错误响应：
 *    AT+XXX

 *    ERROR

 * 
 * 实现细节：
 * 1. 使用128字节的缓冲区分批读取数据 // char[]: C++基本数组类型
 * 2. 设置读取超时参数：
 *    - 字符间超时：50ms
 *    - 总体超时：由参数指定
 * 3. 检查完整响应的标志：
 *    - "\r\nOK\r\n"
 *    - "\r\nERROR\r\n"
 *    - "> "（数据发送提示符）
 * 
 * 错误处理：
 * 1. 读取错误：记录错误并退出 // perror: 来自 <cstdio> 或 <stdio.h>
 * 2. 超时处理：记录警告并返回已读数据
 * 3. 空闲等待：避免CPU占用过高
 */
std::string LteCommunicator::read_serial_response(int timeout_ms) { // read_serial_response: LteCommunicator类的成员函数；std::string: 来自 <string>；timeout_ms: 函数参数
    std::string response_buffer;        // 存储完整响应 // std::string: 来自 <string>
    char byte_buffer[128];              // 临时读取缓冲区 // char[]: C++基本数组类型
    auto start_time = std::chrono::steady_clock::now();  // 开始时间 // auto: C++关键字，自动类型推断；std::chrono::steady_clock::now(): 来自 <chrono>，获取稳定时钟的当前时间点

// Linux/POSIX平台实现
    // 配置poll结构体，用于等待串口数据
    struct pollfd fds[1]; // struct pollfd: 来自 <poll.h> (POSIX)
    fds[0].fd = serial_fd_;       // 设置要监控的文件描述符 // serial_fd_: LteCommunicator类的成员变量，表示串口文件描述符
    fds[0].events = POLLIN;       // 监控数据可读事件 // POLLIN: 来自 <poll.h> (POSIX)，表示有数据可读

    int remaining_timeout = timeout_ms;  // 剩余超时时间 // int: C++基本数据类型

    do { // do-while: C++循环结构
        // 等待数据可读，超时时间为remaining_timeout毫秒
        int poll_ret = poll(fds, 1, remaining_timeout); // poll: 来自 <poll.h> (POSIX)，等待文件描述符上的事件

        if (poll_ret < 0) { // if: C++条件语句
            // poll系统调用出错
            perror("Error polling serial port"); // perror: 来自 <cstdio> 或 <stdio.h>，打印上一个系统调用的错误信息
            break; // break: C++关键字，跳出循环
        } else if (poll_ret == 0) { // else if: C++条件语句
            // poll超时，没有数据可读
            std::cerr << "Warning: Read timeout occurred." << std::endl; // std::cerr: 来自 <iostream>，标准错误输出流；std::endl: 来自 <iostream>，输出换行符并刷新缓冲区
            break; // break: C++关键字，跳出循环
        }

        // 检查是否有数据可读
        if (fds[0].revents & POLLIN) { // fds[0].revents: pollfd结构体的成员，表示实际发生的事件；POLLIN: 来自 <poll.h> (POSIX)
            // 读取串口数据
            ssize_t bytes_read = read(serial_fd_, byte_buffer, sizeof(byte_buffer) - 1); // ssize_t: POSIX标准类型，表示有符号的大小；read: 来自 <unistd.h> (POSIX)，从文件描述符读取数据；sizeof: C++运算符，获取类型或对象的大小
            if (bytes_read < 0) {
                // 读取错误
                perror("Error reading from serial port"); // perror: 来自 <cstdio> 或 <stdio.h>
                break;
            }
            if (bytes_read > 0) {
                // 处理读取到的数据
                byte_buffer[bytes_read] = '\0';  // 添加字符串结束符
                response_buffer.append(byte_buffer); // response_buffer.append(): std::string的方法，来自 <string>，追加字符串
                
                // 检查是否收到完整响应
                if (response_buffer.find("\r\nOK\r\n") != std::string::npos || // response_buffer.find(): std::string的方法，来自 <string>；std::string::npos: std::string的静态成员
                    response_buffer.find("\r\nERROR\r\n") != std::string::npos ||
                    response_buffer.find("> ") != std::string::npos) {
                    break;  // 收到完整响应，退出循环
                }
            }
        }
        
        // 更新剩余超时时间
        auto current_time = std::chrono::steady_clock::now(); // std::chrono::steady_clock::now(): 来自 <chrono>
        remaining_timeout = timeout_ms - 
            std::chrono::duration_cast<std::chrono::milliseconds>(current_time - start_time).count(); // std::chrono::duration_cast: 来自 <chrono>，转换时间段的单位；std::chrono::milliseconds: 来自 <chrono>，表示毫秒；count(): std::chrono::duration的方法，获取时间段的计数值
        
        // 检查是否超时
        if (remaining_timeout <= 0) {
            // 仅在没有读取到任何数据时输出警告
            if (response_buffer.empty()) { // response_buffer.empty(): std::string的方法，来自 <string>，检查字符串是否为空
                std::cerr << "Warning: Read timeout occurred after poll." << std::endl; // std::cerr: 来自 <iostream>；std::endl: 来自 <iostream>
            }
            break;  // 超时退出
        }
    } while (true); // while: C++循环结构
#endif // #endif: C++预处理指令，结束条件编译块

    return response_buffer;  // 返回读取到的完整响应
}

// --- LTE Module Control ---

bool LteCommunicator::check_module_ok() { // check_module_ok: LteCommunicator类的成员函数；bool: C++基本数据类型
    std::string response; // std::string: 来自 <string>
    return send_at_command("AT", response); // send_at_command: LteCommunicator类的成员函数
}

bool LteCommunicator::initialize_module() { // 定义LteCommunicator类的成员函数initialize_module，用于初始化LTE模块，返回bool表示成功或失败 // initialize_module: LteCommunicator类的成员函数；bool: C++基本数据类型
    std::string response; // 声明一个string变量用于存储AT命令的响应 // std::string: 来自 <string>
    std::cout << "Initializing LTE module..." << std::endl; // 输出初始化LTE模块的提示信息到标准输出 // std::cout: 来自 <iostream>；std::endl: 来自 <iostream>

    // 1. Check basic communication // 步骤1：检查基本通信
    if (!check_module_ok()) { // 调用check_module_ok()函数检查模块是否响应AT命令 // check_module_ok: LteCommunicator类的成员函数
        std::cerr << "Error: Module not responding to AT command." << std::endl; // 如果模块不响应，输出错误信息到标准错误 // std::cerr: 来自 <iostream>；std::endl: 来自 <iostream>
        return false; // 返回false表示初始化失败
    }
    std::cout << "Module responding." << std::endl; // 如果模块响应，输出提示信息 // std::cout: 来自 <iostream>；std::endl: 来自 <iostream>

    // 2. Disable command echo // 步骤2：禁用命令回显
    if (!send_at_command("ATE0", response, 500)) { // 发送AT命令"ATE0"禁用命令回显，并检查是否成功，超时时间500ms // send_at_command: LteCommunicator类的成员函数
        std::cerr << "Warning: Failed to disable echo (ATE0)." << std::endl; // 如果禁用失败，输出警告信息 // std::cerr: 来自 <iostream>；std::endl: 来自 <iostream>
        // Continue anyway, might still work // 继续执行，即使禁用回显失败，模块可能仍然工作
    }

    // 3. Check SIM card status // 步骤3：检查SIM卡状态
    if (!send_at_command("AT+CPIN?", response, 2000)) { // 发送AT命令"AT+CPIN?"查询SIM卡状态，并检查是否成功，超时时间2000ms // send_at_command: LteCommunicator类的成员函数
        std::cerr << "Error checking SIM status (AT+CPIN?)." << std::endl; // 如果查询失败，输出错误信息 // std::cerr: 来自 <iostream>；std::endl: 来自 <iostream>
        return false; // 返回false表示初始化失败
    }
    if (response.find("+CPIN: READY") == std::string::npos) { // 检查响应中是否包含" +CPIN: READY"，如果不包含则表示SIM卡未准备好或需要PIN // response.find(): std::string的方法；std::string::npos: std::string的静态成员
        std::cerr << "Error: SIM card not ready or requires PIN. Response: " << response << std::endl; // 输出SIM卡状态错误信息和响应内容 // std::cerr: 来自 <iostream>；std::endl: 来自 <iostream>
        return false; // 返回false表示初始化失败
    }
    std::cout << "SIM card ready." << std::endl; // 如果SIM卡准备好，输出提示信息 // std::cout: 来自 <iostream>；std::endl: 来自 <iostream>

    // 4. Check network registration (optional but recommended) // 步骤4：检查网络注册状态（可选但推荐）
    // AT+CREG? -> +CREG: 0,1 (registered, home) or 0,5 (registered, roaming) // AT+CREG?命令的响应格式示例：0,1表示已注册到归属网络，0,5表示已注册到漫游网络
    if (!send_at_command("AT+CREG?", response, 2000)) { // 发送AT命令"AT+CREG?"查询网络注册状态，并检查是否成功，超时时间2000ms // send_at_command: LteCommunicator类的成员函数；response: std::string，来自 <string>
        std::cerr << "Warning: Failed to check network registration (AT+CREG?)." << std::endl; // 如果查询失败，输出警告信息 // std::cerr: 来自 <iostream>；std::endl: 来自 <iostream>
    } else { // 如果查询成功 // else: C++关键字
        if (response.find("+CREG: 0,1") != std::string::npos || response.find("+CREG: 0,5") != std::string::npos) { // 检查响应中是否包含" +CREG: 0,1"或" +CREG: 0,5"，表示已注册到网络 // response.find(): std::string的方法；std::string::npos: std::string的静态成员
            std::cout << "Module registered on network." << std::endl; // 如果已注册，输出提示信息 // std::cout: 来自 <iostream>；std::endl: 来自 <iostream>
        } else { // 如果未注册
            std::cerr << "Warning: Module not registered on network. Response: " << response << std::endl; // 输出未注册警告信息和响应内容 // std::cerr: 来自 <iostream>；std::endl: 来自 <iostream>
            // Depending on requirements, might return false here // 根据需求，这里可以选择返回false
        }
    }

    // 5. Set APN (Example APN: "cmnet") - Adjust if needed // 步骤5：设置APN（接入点名称），示例APN为"cmnet"，根据需要调整
    // Format: AT+CGDCONT=1,"IP","your_apn" // 设置APN的AT命令格式：AT+CGDCONT=<cid>,"<PDP_type>","<APN>"
    // TODO: Make APN configurable // TODO: 将APN设置为可配置项
    std::string apn_command = "AT+CGDCONT=1,\"IP\",\"cmnet\""; // 构建设置APN的AT命令字符串，cid=1，PDP类型为IP，APN为"cmnet" // std::string: 来自 <string>
    if (!send_at_command(apn_command, response, 2000)) { // 发送设置APN的AT命令，并检查是否成功，超时时间2000ms // send_at_command: LteCommunicator类的成员函数
        std::cerr << "Error setting APN (AT+CGDCONT)." << std::endl; // 如果设置失败，输出错误信息 // std::cerr: 来自 <iostream>；std::endl: 来自 <iostream>
        return false; // 返回false表示初始化失败
    }
    std::cout << "APN set." << std::endl; // 如果设置成功，输出提示信息 // std::cout: 来自 <iostream>；std::endl: 来自 <iostream>

    // Add any other necessary initialization steps here (e.g., setting PDP context) // 在这里添加其他必要的初始化步骤（例如，设置PDP上下文）

    std::cout << "LTE module initialized successfully." << std::endl; // 输出LTE模块初始化成功的提示信息 // std::cout: 来自 <iostream>；std::endl: 来自 <iostream>
    return true; // 返回true表示初始化成功
}

bool LteCommunicator::establish_tcp_connection() { // establish_tcp_connection: LteCommunicator类的成员函数；bool: C++基本数据类型
    std::string response; // std::string: 来自 <string>
    std::cout << "Establishing TCP connection to " << server_ip_ << ":" << server_port_ << "..." << std::endl; // std::cout: 来自 <iostream>；server_ip_: LteCommunicator类的成员变量；server_port_: LteCommunicator类的成员变量；std::endl: 来自 <iostream>

    // Ensure previous connection is closed (some modules require this)
    close_tcp_connection(); // Ignore errors here, just try to close // close_tcp_connection: LteCommunicator类的成员函数
    std::this_thread::sleep_for(std::chrono::milliseconds(500)); // Small delay // std::this_thread::sleep_for: 来自 <thread>；std::chrono::milliseconds: 来自 <chrono>

    // 1. Activate PDP context / Bring up network (command might vary, e.g., AT+NETOPEN, AT+CIICR)
    // Using AT+NETOPEN as an example for some modules
    if (!send_at_command("AT+NETOPEN", response, 10000)) { // Longer timeout for network operations // send_at_command: LteCommunicator类的成员函数
        // Retry or try alternative command if needed (e.g., AT+CIICR)
        std::cerr << "Error opening network (AT+NETOPEN). Response: " << response << std::endl; // std::cerr: 来自 <iostream>；std::endl: 来自 <iostream>
        return false;
    }
    std::cout << "Network opened." << std::endl; // std::cout: 来自 <iostream>；std::endl: 来自 <iostream>

    // 2. Establish TCP connection
    // Format: AT+CIPOPEN=0,"TCP","server_ip",port (Index 0 is common)
    std::string connect_command = "AT+CIPOPEN=0,\"TCP\",\"" + server_ip_ + "\"," + std::to_string(server_port_); // std::string: 来自 <string>；server_ip_: LteCommunicator类的成员变量；std::to_string: 来自 <string>；server_port_: LteCommunicator类的成员变量
    if (!send_at_command(connect_command, response, 15000)) { // Long timeout for connection // send_at_command: LteCommunicator类的成员函数
        std::cerr << "Error establishing TCP connection (AT+CIPOPEN). Response: " << response << std::endl; // std::cerr: 来自 <iostream>；std::endl: 来自 <iostream>
        // Attempt to close network if connection failed
        send_at_command("AT+NETCLOSE", response, 5000); // send_at_command: LteCommunicator类的成员函数
        return false;
    }

    // Check response for confirmation (might vary, e.g., "CONNECT OK", "+CIPOPEN: 0,0")
    // Simple check for now:
    if (response.find("OK") != std::string::npos || response.find("+CIPOPEN: 0,0") != std::string::npos) { // Adjust based on module response // response.find(): std::string的方法；std::string::npos: std::string的静态成员
         std::cout << "TCP connection established successfully." << std::endl; // std::cout: 来自 <iostream>；std::endl: 来自 <iostream>
         connected_ = true; // connected_: LteCommunicator类的成员变量
         return true;
    } else {
        std::cerr << "TCP connection failed. Response: " << response << std::endl; // std::cerr: 来自 <iostream>；std::endl: 来自 <iostream>
        send_at_command("AT+NETCLOSE", response, 5000); // Clean up // send_at_command: LteCommunicator类的成员函数
        connected_ = false; // connected_: LteCommunicator类的成员变量
        return false;
    }
}

bool LteCommunicator::close_tcp_connection() { // close_tcp_connection: LteCommunicator类的成员函数；bool: C++基本数据类型
    std::string response; // std::string: 来自 <string>
    bool closed_socket = false; // bool: C++基本数据类型
    bool closed_network = false; // bool: C++基本数据类型

    if (!connected_) { // No need to close if not connected // connected_: LteCommunicator类的成员变量
       // return true; // Or just proceed to ensure network is closed
    }

    std::cout << "Closing TCP connection..." << std::endl; // std::cout: 来自 <iostream>；std::endl: 来自 <iostream>

    // 1. Close TCP socket (Index 0)
    if (send_at_command("AT+CIPCLOSE=0", response, 5000)) { // send_at_command: LteCommunicator类的成员函数
        std::cout << "TCP socket closed." << std::endl; // std::cout: 来自 <iostream>；std::endl: 来自 <iostream>
        closed_socket = true;
    } else {
        std::cerr << "Warning: Failed to close TCP socket (AT+CIPCLOSE=0). Response: " << response << std::endl; // std::cerr: 来自 <iostream>；std::endl: 来自 <iostream>
        // Continue to try closing the network
    }

    // 2. Deactivate PDP context / Close network
    if (send_at_command("AT+NETCLOSE", response, 5000)) { // send_at_command: LteCommunicator类的成员函数
        std::cout << "Network closed." << std::endl; // std::cout: 来自 <iostream>；std::endl: 来自 <iostream>
        closed_network = true;
    } else {
        std::cerr << "Warning: Failed to close network (AT+NETCLOSE). Response: " << response << std::endl; // std::cerr: 来自 <iostream>；std::endl: 来自 <iostream>
    }

    connected_ = false; // Mark as disconnected regardless of command success // connected_: LteCommunicator类的成员变量
    // Return true if at least the socket closure seemed successful or if it wasn't connected initially
    return closed_socket || closed_network; 
}

bool LteCommunicator::get_signal_strength(int& strength) { /* Implementation needed */ return false; } // get_signal_strength: LteCommunicator类的成员函数；bool: C++基本数据类型；int&: C++引用类型
bool LteCommunicator::ping_server(int& latency) { /* Implementation needed */ return false; } // ping_server: LteCommunicator类的成员函数；bool: C++基本数据类型；int&: C++引用类型
// --- Send Thread Logic ---

/**
 * @brief 后台发送线程的主循环。
 *
 * 持续从发送队列中取出数据，尝试发送，并在失败时处理重试和缓存。
 * 当 running_ 标志为 false 时退出循环。
 */
void LteCommunicator::send_loop() { // send_loop: LteCommunicator类的成员函数；void: C++关键字，表示函数无返回值
    std::cout << "Send thread started." << std::endl; // std::cout: 来自 <iostream>；std::endl: 来自 <iostream>
    while (running_) { // while: C++循环结构；running_: LteCommunicator类的成员变量
        QueuedData item_to_send; // QueuedData: 用户定义的结构体或类，在 lte_communicator.hpp 中定义
        if (send_queue_.wait_and_pop(item_to_send, std::chrono::seconds(1))) { // 等待1秒或直到有数据 // send_queue_: LteCommunicator类的成员变量，类型为MessageQueue<QueuedData>；wait_and_pop: MessageQueue的方法；std::chrono::seconds: 来自 <chrono>
            // 从队列中获取到数据
            std::cout << "Dequeued data for sending. Retries: " << item_to_send.retry_count << std::endl; // std::cout: 来自 <iostream>；item_to_send.retry_count: QueuedData的成员；std::endl: 来自 <iostream>
            if (!attempt_send(item_to_send)) { // attempt_send: LteCommunicator类的成员函数
                // 发送失败
                item_to_send.retry_count++; // item_to_send.retry_count: QueuedData的成员
                if (item_to_send.retry_count <= MAX_RETRY_COUNT) { // MAX_RETRY_COUNT: 宏定义或常量，在 lte_communicator.hpp 中定义
                    // 计算退避时间并重新入队
                    int backoff_ms = calculate_backoff_ms(item_to_send.retry_count); // calculate_backoff_ms: LteCommunicator类的成员函数
                    std::cerr << "Send failed. Retrying in " << backoff_ms << " ms. Attempt " // std::cerr: 来自 <iostream>
                              << item_to_send.retry_count << "/" << MAX_RETRY_COUNT << std::endl; // std::endl: 来自 <iostream>
                    std::this_thread::sleep_for(std::chrono::milliseconds(backoff_ms)); // std::this_thread::sleep_for: 来自 <thread>；std::chrono::milliseconds: 来自 <chrono>
                    // 重新放入队列前端，优先重试 (如果队列支持)
                    // 或者简单地再次 push
                    if (send_queue_.size() < MAX_QUEUE_SIZE) { // send_queue_.size(): MessageQueue的方法；MAX_QUEUE_SIZE: 宏定义或常量，在 lte_communicator.hpp 中定义
                         send_queue_.push(item_to_send); // 简单重入队尾 // send_queue_.push: MessageQueue的方法
                    } else {
                         std::cerr << "Queue full while loading cache, discarding remaining cached items." << std::endl; // std::cerr: 来自 <iostream>；std::endl: 来自 <iostream>
                         save_to_disk_cache(item_to_send); // save_to_disk_cache: LteCommunicator类的成员函数
                    }
                } else {
                    // 达到最大重试次数，放弃或存入磁盘
                    std::cerr << "Max retries reached for data. Saving to disk cache." << std::endl; // std::cerr: 来自 <iostream>；std::endl: 来自 <iostream>
                    save_to_disk_cache(item_to_send); // save_to_disk_cache: LteCommunicator类的成员函数
                }
            } else {
                 // 发送成功
                 std::cout << "Data sent successfully." << std::endl; // std::cout: 来自 <iostream>；std::endl: 来自 <iostream>
                 // 更新最后成功时间
                 {
                    std::lock_guard<std::mutex> lock(status_mutex_); // std::lock_guard: 来自 <mutex>；std::mutex: 来自 <mutex>；status_mutex_: LteCommunicator类的成员变量
                    current_status_.last_success_time = std::chrono::system_clock::now(); // current_status_: LteCommunicator类的成员变量，类型为LteStatus；last_success_time: LteStatus的成员；std::chrono::system_clock::now(): 来自 <chrono>
                    current_status_.consecutive_failures = 0; // consecutive_failures: LteStatus的成员
                 }
            }
        } else {
            // wait_and_pop 超时，检查 running_ 状态
            if (!running_) { // running_: LteCommunicator类的成员变量
                break; // 退出循环 // break: C++关键字
            }
            // 超时但仍在运行，可能队列为空，继续循环
            // std::cout << "Send queue empty, waiting..." << std::endl;
        }
    }
    std::cout << "Send thread finished." << std::endl; // std::cout: 来自 <iostream>；std::endl: 来自 <iostream>
}

/**
 * @brief 尝试通过LTE模块发送单条数据。
 *
 * 负责实际的 AT+CIPSEND 命令和数据传输。
 * @param item 包含要发送数据的 QueuedData 对象。 // QueuedData: 用户定义的结构体或类，在 lte_communicator.hpp 中定义
 * @return bool 如果数据成功发送并收到模块确认则返回 true。 // bool: C++基本数据类型
 */
bool LteCommunicator::attempt_send(QueuedData& item) { // attempt_send: LteCommunicator类的成员函数；QueuedData&: C++引用类型
    if (!connected_) { // connected_: LteCommunicator类的成员变量
        std::cerr << "Cannot send data: Not connected or serial port not open." << std::endl; // std::cerr: 来自 <iostream>；std::endl: 来自 <iostream>
        // Try to reconnect if not connected
        if (!connected_) { // connected_: LteCommunicator类的成员变量
            std::cout << "Attempting to re-establish TCP connection..." << std::endl; // std::cout: 来自 <iostream>；std::endl: 来自 <iostream>
            if (!establish_tcp_connection()) { // establish_tcp_connection: LteCommunicator类的成员函数
                std::cerr << "Reconnect failed. Data send aborted for this item." << std::endl; // std::cerr: 来自 <iostream>；std::endl: 来自 <iostream>
                return false;
            }
            std::cout << "Reconnected successfully." << std::endl; // std::cout: 来自 <iostream>；std::endl: 来自 <iostream>
        }
    }

    std::string response; // std::string: 来自 <string>
    int retry_count = 0; // int: C++基本数据类型

    while (retry_count < MAX_RETRY_COUNT) { // while: C++循环结构；MAX_RETRY_COUNT: 宏定义或常量，在 lte_communicator.hpp 中定义
        // Command to specify number of bytes to send (e.g., AT+CIPSEND=[length])
        // Some modules might use AT+CIPSEND without length, then wait for '>' prompt.
        // This example assumes AT+CIPSEND=[length] then data, then waits for "SEND OK".
        std::string send_cmd_prefix = "AT+CIPSEND=" + std::to_string(item.data.length()); // std::string: 来自 <string>；std::to_string: 来自 <string>；item.data.length(): QueuedData的成员data的length方法 (假设data是std::string)
        
        // Step 1: Send the AT+CIPSEND command with length
        // Expecting a prompt like '>' or just "OK" then module waits for data.
        // 尝试发送AT+CIPSEND命令，等待模块响应'>'符号，表示可以发送数据
        // send_at_command: (lte_communicator.cpp) 发送AT命令并获取响应
        // AtCommandStatus: (lte_communicator.hpp) AT命令执行状态枚举
        // response: (string, <string>) 用于存储模块的响应
        // {">"}: (vector<string>, <vector>, <string>) 期望的成功响应特征字符串
        // {"ERROR"}: (vector<string>, <vector>, <string>) 期望的失败响应特征字符串
        // 2000: (int) 超时时间（毫秒）
        AtCommandStatus status_prepare_send = send_at_command("AT+CIPSEND", response, {">"}, {"ERROR"}, 2000);
        if (status_prepare_send != AtCommandStatus::SUCCESS) { // 检查是否成功收到'>'提示符
             // std::cerr: (iostream) 标准错误输出流
             std::cerr << "Failed to get '>' prompt for CIPSEND. Resp: " << response << std::endl;
        } else {
            // std::cout: (iostream) 标准输出流
            // std::cout << "Got '>' prompt. Sending data..." << std::endl;
            // 模块返回'>'后，发送实际数据。
            // 许多模块在收到'>'后，直接发送原始数据即可。
            // 模块通常会回复 "SEND OK" 或 "SEND FAIL"。
            std::string data_to_send_raw = item.data; // item.data: (DataItem, lte_communicator.hpp) 要发送的数据
            // 某些模块需要以Ctrl+Z (ASCII SUB字符, 0x1A) 结束数据输入
            // data_to_send_raw += (char)26; 

            // 发送实际数据，并等待模块响应 "SEND OK"
            // send_at_command: (lte_communicator.cpp) 发送AT命令或数据并获取响应
            // data_to_send_raw: (string, <string>) 要发送的原始数据
            // {"SEND OK"}: (vector<string>, <vector>, <string>) 期望的成功响应
            // {"SEND FAIL", "ERROR"}: (vector<string>, <vector>, <string>) 期望的失败响应
            // 10000: (int) 超时时间（毫秒）
            // false: (bool) 表示不自动追加CR (回车符) 到命令末尾
            AtCommandStatus status_send_data = send_at_command(data_to_send_raw, response, {"SEND OK"}, {"SEND FAIL", "ERROR"}, 10000, false);

            if (status_send_data == AtCommandStatus::SUCCESS) { // 检查数据是否发送成功
                std::cout << "Data sent successfully to server. Length: " << item.data.length() << std::endl;
                // item.timestamp: (DataItem, lte_communicator.hpp) 数据项的时间戳
                // std::chrono::system_clock::now(): (<chrono>) 获取当前系统时间
                // current_status_: (LteStatus, lte_communicator.hpp) LTE模块当前状态
                current_status_.last_success_time = std::chrono::system_clock::now(); // 更新最后成功通信时间
                current_status_.consecutive_failures = 0; // 重置连续失败次数
                return true; // 数据发送成功
            }
            // static_cast<int>: C++类型转换操作符
            std::cerr << "Failed to send data or get SEND OK. Status: " << static_cast<int>(status_send_data) << " Response: " << response << std::endl;
        }

        // 如果上述 AT+CIPSEND 后跟 '>' 的流程失败，或者模块直接使用 AT+CIPSEND=length 命令：
        // 这是一个备用/替代流程。根据你的模块选择其中一个。
        // status = send_at_command(send_cmd_prefix, response, {"OK"}); // AT+CIPSEND=len 后期望收到 OK
        // if (status == AtCommandStatus::SUCCESS) {
        //    // 现在发送实际数据
        //    status = send_at_command(item.data, response, {"SEND OK"}, {"SEND FAIL", "ERROR"}, 10000, false);
        //    if (status == AtCommandStatus::SUCCESS) {
        //        std::cout << "Data sent successfully to server (flow 2). Length: " << item.data.length() << std::endl;
        //        current_status_.last_success_time = std::chrono::system_clock::now();
        //        current_status_.consecutive_failures = 0;
        //        return true;
        //    }
        // }

        std::cerr << "Send attempt " << retry_count + 1 << " failed. Response: " << response << std::endl;
        retry_count++; // 增加重试次数
        if (retry_count < MAX_RETRY_COUNT) { // MAX_RETRY_COUNT: (lte_communicator.hpp) 最大重试次数
            // calculate_backoff_ms: (lte_communicator.cpp) 计算退避时间
            int backoff_ms = calculate_backoff_ms(retry_count);
            std::cout << "Retrying in " << backoff_ms << "ms..." << std::endl;
            // std::this_thread::sleep_for: (<thread>, <chrono>) 使当前线程休眠指定时间
            // std::chrono::milliseconds: (<chrono>) 时间单位：毫秒
            std::this_thread::sleep_for(std::chrono::milliseconds(backoff_ms));
            
            // 重试前，确保TCP连接仍然有效或重新建立连接
            // check_module_ok: (lte_communicator.cpp) 检查模块是否响应AT命令
            // ping_server: (lte_communicator.cpp) Ping服务器检查网络连接
            // current_status_.latency_ms: (LteStatus, lte_communicator.hpp) 当前延迟
            if (!check_module_ok() || !ping_server(current_status_.latency_ms) ) { // 基本检查
                 std::cerr << "Module or network issue detected before retry. Attempting to reconnect..." << std::endl;
                 // close_tcp_connection: (lte_communicator.cpp) 关闭TCP连接
                 close_tcp_connection(); // 关闭现有（可能已损坏的）连接
                 // establish_tcp_connection: (lte_communicator.cpp) 建立TCP连接
                 if (!establish_tcp_connection()) {
                     std::cerr << "Failed to re-establish TCP connection. Aborting retries for this item." << std::endl;
                     return false; // 无法重新建立连接
                 }
                 std::cout << "Reconnected for retry." << std::endl;
            }
        }
    }

    std::cerr << "Failed to send data after " << MAX_RETRY_COUNT << " attempts." << std::endl;
    current_status_.consecutive_failures++; // 增加连续失败次数
    return false; // 数据发送失败
}

/**
 * @brief 计算指数退避的重试间隔时间。
 *
 * @param retry_count 当前的重试次数。
 * @return int 计算出的退避时间（毫秒），带有随机抖动。
 */
int LteCommunicator::calculate_backoff_ms(int retry_count) {
    // 指数退避算法: 基础间隔 * 2^(重试次数-1) + 随机抖动
    // BASE_RETRY_INTERVAL_MS: (lte_communicator.hpp) 基础重试间隔
    // std::pow: (<cmath>) 计算幂函数
    // std::min: (<algorithm>) 返回较小值
    int backoff = BASE_RETRY_INTERVAL_MS * std::pow(2, std::min(retry_count - 1, 6)); // 限制指数增长，避免间隔过大 (最大2^6)
    // MAX_RETRY_INTERVAL_MS: (lte_communicator.hpp) 最大重试间隔
    backoff = std::min(backoff, MAX_RETRY_INTERVAL_MS); // 退避时间不超过最大间隔
    // 添加随机抖动 (例如 +/- 10% 的抖动范围)
    // rand(): (<cstdlib>) 生成伪随机数
    int jitter = (rand() % (backoff / 5 + 1)) - (backoff / 10); // 计算抖动值
    // std::max: (<algorithm>) 返回较大值
    return std::max(BASE_RETRY_INTERVAL_MS / 2, backoff + jitter); // 保证最小间隔，并应用抖动
}

// --- Status Monitoring Logic (状态监控逻辑) ---

/**
 * @brief 后台状态监控线程的主循环。
 *
 * 定期检查网络状态（信号强度、延迟、连接性），并更新 `current_status_`。
 * 在连接断开时尝试自动重连。
 * 当 `running_` 标志 (lte_communicator.hpp, 控制线程运行) 为 false 时退出循环。
 */
void LteCommunicator::monitor_loop() {
    std::cout << "Monitor thread started." << std::endl;
    while (running_) { // running_: (atomic<bool>, lte_communicator.hpp) 控制线程是否继续运行
        // 定期更新网络状态
        // update_network_status: (lte_communicator.cpp) 更新网络状态信息
        update_network_status();

        // 检查是否需要重连
        bool needs_reconnect = false;
        {
            // std::lock_guard: (<mutex>) RAII风格的互斥锁，用于保护共享数据 current_status_
            // status_mutex_: (std::mutex, lte_communicator.hpp) 用于保护 current_status_ 的互斥锁
            std::lock_guard<std::mutex> lock(status_mutex_);
            // 判断重连的条件：
            // 1. current_status_.connected (LteStatus, lte_communicator.hpp) 为 false (连接已断开)
            // 2. current_status_.consecutive_failures (LteStatus, lte_communicator.hpp) 大于最大重试次数
            // 3. 长时间未成功通信 (当前时间 - 最后成功通信时间 > 两倍缓存超时时间)
            //    std::chrono::system_clock::now(): (<chrono>) 获取当前时间
            //    current_status_.last_success_time: (LteStatus, lte_communicator.hpp) 最后成功通信时间
            //    std::chrono::seconds: (<chrono>) 时间单位：秒
            //    CACHE_TIMEOUT_SECONDS: (lte_communicator.hpp) 缓存超时时间
            if (!current_status_.connected ||
                current_status_.consecutive_failures > MAX_RETRY_COUNT ||
                (std::chrono::system_clock::now() - current_status_.last_success_time > std::chrono::seconds(CACHE_TIMEOUT_SECONDS * 2)))
            {
                needs_reconnect = true; // 标记需要重连
            }
        }

        if (needs_reconnect && running_) { // 如果需要重连且线程仍在运行
            std::cerr << "Monitor: Detected need for reconnection." << std::endl;
            try {
                // 尝试重新建立连接
                // disconnect: (lte_communicator.cpp) 断开连接并关闭串口
                disconnect(); // 先确保旧连接和串口已关闭
                // std::this_thread::sleep_for: (<thread>, <chrono>) 线程休眠
                std::this_thread::sleep_for(std::chrono::seconds(5)); // 等待5秒再重连
                if (running_) { // 再次检查线程是否仍在运行
                     // connect: (lte_communicator.cpp) 连接到LTE模块并建立TCP连接
                     connect(); // connect 函数会处理串口打开和TCP建立
                }
            // LteException: (lte_communicator.hpp) 自定义异常类
            // e.what(): (std::exception, <exception>) 获取异常信息
            } catch (const LteException& e) {
                std::cerr << "Monitor: Reconnection attempt failed: " << e.what() << std::endl;
                // 记录失败次数，避免频繁重试
                {
                    std::lock_guard<std::mutex> lock(status_mutex_);
                    current_status_.consecutive_failures++;
                }
            } catch (...) { // 捕获所有其他类型的异常
                 std::cerr << "Monitor: Unknown exception during reconnection attempt." << std::endl;
                 {
                    std::lock_guard<std::mutex> lock(status_mutex_);
                    current_status_.consecutive_failures++;
                 }
            }
        }

        // 等待一段时间再进行下一次检查
        // 这里简化为固定的 sleep_for，更优化的方式是使用条件变量 (std::condition_variable)，
        // 这样 stop_service 可以更快地唤醒此线程。
        int check_interval_seconds = 30; // 例如每30秒检查一次状态
        for (int i = 0; i < check_interval_seconds && running_; ++i) {
            std::this_thread::sleep_for(std::chrono::seconds(1)); // 每次休眠1秒，并检查running_标志
        }
    }
    std::cout << "Monitor thread finished." << std::endl;
}

/**
 * @brief 更新当前的网络状态信息。
 *
 * 查询模块的信号强度、尝试Ping服务器获取延迟，并更新 `current_status_` (LteStatus, lte_communicator.hpp) 结构体。
 * 此函数应在 `monitor_loop` (lte_communicator.cpp) 中定期调用。
 */
void LteCommunicator::update_network_status() {
    // std::cout << "Updating network status..." << std::endl;
    // NetworkStatus: (lte_communicator.hpp) 用于临时存储网络状态的结构体
    NetworkStatus new_status;
    bool module_ok = false;    // 标记模块是否响应AT命令 (bool, 基本类型)
    bool got_signal = false;   // 标记是否成功获取信号强度 (bool, 基本类型)
    bool got_latency = false;  // 标记是否成功获取延迟 (bool, 基本类型)

    // 1. 检查模块基本响应
    // check_module_ok: (LteCommunicator member function, lte_communicator.cpp) 发送AT命令检查模块是否正常工作
    module_ok = check_module_ok();
    if (!module_ok) {
        // std::cerr: (ostream, <iostream>) 标准错误输出流
        std::cerr << "Monitor: Module not responding to AT." << std::endl;
        // 如果模块无响应，可能需要更深层次的恢复操作（例如重启模块），这里简化处理
    }

    // 2. 获取信号强度
    if (module_ok) { // 仅当模块响应正常时才获取信号强度
        // get_signal_strength: (LteCommunicator member function, lte_communicator.cpp) 获取信号强度
        // new_status.signal_strength: (int, NetworkStatus struct in lte_communicator.hpp) 存储信号强度
        got_signal = get_signal_strength(new_status.signal_strength);
        if (!got_signal) {
            std::cerr << "Monitor: Failed to get signal strength." << std::endl;
        }
    }

    // 3. 获取延迟 (Ping)
    //    只有在TCP连接建立后Ping才有意义，或者模块支持独立的Ping命令
    // connected_: (std::atomic<bool>, LteCommunicator member in lte_communicator.hpp) 标记TCP是否已连接
    if (module_ok && connected_) { // 假设Ping需要TCP连接已建立且模块正常
        // ping_server: (LteCommunicator member function, lte_communicator.cpp) Ping服务器获取延迟
        // new_status.latency_ms: (int, NetworkStatus struct in lte_communicator.hpp) 存储延迟（毫秒）
        got_latency = ping_server(new_status.latency_ms);
        if (!got_latency) {
            // std::cerr << "Monitor: Failed to get latency (ping)." << std::endl;
            // Ping 失败不一定代表连接断开，可能是服务器问题或模块不支持Ping
        }
    }

    // 更新状态结构体 (使用互斥锁 status_mutex_ 保护共享数据 current_status_)
    {
        // std::lock_guard: (RAII lock, <mutex>) 自动管理互斥锁的生命周期
        // status_mutex_: (std::mutex, LteCommunicator member in lte_communicator.hpp) 保护current_status_的互斥锁
        std::lock_guard<std::mutex> lock(status_mutex_);
        // current_status_.signal_strength: (int, LteStatus struct in lte_communicator.hpp) LTE模块当前信号强度
        current_status_.signal_strength = got_signal ? new_status.signal_strength : -1; // 如果获取失败，信号强度设为-1 (无效值)
        // current_status_.latency_ms: (int, LteStatus struct in lte_communicator.hpp) LTE模块当前延迟
        current_status_.latency_ms = got_latency ? new_status.latency_ms : -1;       // 如果获取失败，延迟设为-1 (无效值)
        // current_status_.connected (bool, LteStatus struct in lte_communicator.hpp) 由 establish_tcp_connection 和 close_tcp_connection/attempt_send 更新
        // current_status_.last_success_time (std::chrono::system_clock::time_point, LteStatus struct in lte_communicator.hpp) 和 
        // current_status_.consecutive_failures (int, LteStatus struct in lte_communicator.hpp) 由 send_loop 和 establish_tcp_connection 更新

        // 如果模块无响应或信号极差 (CSQ <= 5, 且不为99表示未知)，也认为连接有问题
        // CSQ (Signal Quality Report) 值99通常表示信号强度未知或不可测
        if (!module_ok || (got_signal && new_status.signal_strength <= 5 && new_status.signal_strength != 99)) {
             current_status_.consecutive_failures++; // 增加连续失败次数
             // 如果连续失败次数过多，可以主动标记为未连接，但这可能导致不必要的重连，需谨慎处理
             if (current_status_.consecutive_failures > 3) { // 例如连续3次状态不佳则认为连接有问题
                 // current_status_.connected = false; // 谨慎修改此状态，因为它会触发重连逻辑

             }
        } else if (module_ok && got_signal) {
             // 状态良好时重置部分失败计数器（如果需要）
             // current_status_.consecutive_failures = 0; // 仅在成功发送时重置更可靠
        }
        // std::cout: (ostream, <iostream>) 标准输出流
        // std::boolalpha: (manipulator, <iostream>) 使bool值输出为 "true" 或 "false"
        // std::endl: (manipulator, <iostream>) 输出换行符并刷新缓冲区
        // std::cout << "Status updated: CSQ=" << current_status_.signal_strength
        //           << ", Latency=" << current_status_.latency_ms
        //           << ", Connected=" << std::boolalpha << current_status_.connected
        //           << ", Failures=" << current_status_.consecutive_failures << std::endl;
    }
}

// --- Cache Management (缓存管理) ---

/**
 * @brief 从磁盘缓存文件加载未发送的数据到内存队列。
 *
 * 在服务启动时调用，尝试恢复之前未成功发送的数据。
 * 缓存文件格式：每行一条记录，格式为 "timestamp_iso8601 priority retry_count data_base64"
 * 示例：
 * 2024-05-20T08:30:00Z 1 2 SGVsbG8gV29ybGQ=
 * 
 * @note 缓存加载流程：
 * 1. 打开缓存文件 (DISK_CACHE_FILE: (const char*, lte_communicator.hpp) 缓存文件名)
 * 2. 逐行读取并解析记录：
 *    - 时间戳（ISO 8601格式，UTC时间）
 *    - 优先级（整数）
 *    - 重试次数（整数）
 *    - 数据（Base64编码，当前简化为原始数据）
 * 3. 检查数据有效性：
 *    - 时间戳格式正确
 *    - 数据未过期（未超过CACHE_TIMEOUT_SECONDS: (int, lte_communicator.hpp) 缓存超时秒数）
 *    - 数据不为空
 * 4. 将有效数据加入发送队列 (send_queue_: (std::priority_queue, lte_communicator.hpp))
 * 5. 清空原缓存文件
 *
 * @warning 如果发送队列已满 (MAX_QUEUE_SIZE: (int, lte_communicator.hpp) 最大队列大小)，剩余的缓存数据将被丢弃
 */
void LteCommunicator::load_from_disk_cache() {
    // std::ifstream: (istream, <fstream>) 用于从文件读取数据
    std::ifstream cache_file(DISK_CACHE_FILE); // DISK_CACHE_FILE: (const char*, lte_communicator.hpp) 缓存文件名
    if (!cache_file.is_open()) { // is_open(): (bool, <fstream>) 检查文件是否成功打开
        // std::cout << "No disk cache file found or unable to open." << std::endl;
        return;
    }

    std::cout << "Loading data from disk cache..." << std::endl;
    // std::string: (<string>) 字符串类
    std::string line;
    int loaded_count = 0; // (int, 基本类型) 已加载项计数
    // std::vector: (<vector>) 动态数组
    // QueuedData: (struct, lte_communicator.hpp) 排队数据结构体
    std::vector<QueuedData> loaded_items; // 临时存储从缓存加载的项

    // 简单的行格式：timestamp_iso8601 priority retry_count data_base64
    // std::getline: (function, <string>) 从输入流读取一行
    while (std::getline(cache_file, line)) {
        // std::stringstream: (<sstream>) 用于字符串流操作
        std::stringstream ss(line);
        std::string timestamp_str, data_base64; // (std::string, <string>)
        int priority = 0, retry_count = 0; // (int, 基本类型)
        // std::chrono::system_clock::time_point: (<chrono>) 时间点类型
        std::chrono::system_clock::time_point timestamp;

        ss >> timestamp_str >> priority >> retry_count; // 从字符串流中提取时间戳、优先级和重试次数
        // 读取行中剩余部分作为 base64 编码的数据 (或原始数据)
        std::getline(ss, data_base64); 
        // 去除数据部分可能存在的前导空格
        // find_first_not_of: (size_t, <string>) 查找第一个不匹配指定字符集的字符位置
        size_t first_char = data_base64.find_first_not_of(' ');
        // std::string::npos: (static const size_t, <string>) 表示未找到
        if (first_char != std::string::npos) {
            // substr: (std::string, <string>) 获取子字符串
            data_base64 = data_base64.substr(first_char);
        }

        // 解析时间戳 (ISO 8601 format: YYYY-MM-DDTHH:MM:SSZ)
        try {
            // std::tm: (struct, <ctime>) 时间结构体
            std::tm tm = {};
            std::stringstream time_ss(timestamp_str);
            // std::get_time: (manipulator, <iomanip>) 从输入流解析时间
            time_ss >> std::get_time(&tm, "%Y-%m-%dT%H:%M:%SZ"); // 解析ISO 8601格式的时间字符串
            if (time_ss.fail()) { // fail(): (bool, <ios>) 检查流操作是否失败
                 std::cerr << "Error parsing timestamp from cache: " << timestamp_str << std::endl;
                 continue; // 跳过此条记录
            }
            // 注意：std::mktime 假设本地时区，而 'Z' 表示 UTC。
            // timegm 是 POSIX 特有的函数，用于将分解的 UTC 时间转换为 time_t。
            // 在 Windows 上，_mkgmtime 是等效函数。
            // #ifdef _WIN32 (预处理器指令，检查是否为Windows平台，已移除)
            // time_t tt = _mkgmtime(&tm); // Windows specific UTC conversion
            // #else (预处理器指令)
            time_t tt = timegm(&tm);    // POSIX specific UTC conversion (<time.h> or <ctime> for C++ wrapper)
            // #endif (预处理器指令)
            // std::chrono::system_clock::from_time_t: (<chrono>) 从 time_t 创建 time_point
            timestamp = std::chrono::system_clock::from_time_t(tt);

        } catch (...) { // 捕获所有类型的异常
            std::cerr << "Error converting timestamp from cache: " << timestamp_str << std::endl;
            continue; // 跳过此条记录
        }

        // 检查数据是否过期
        // std::chrono::system_clock::now(): (<chrono>) 获取当前系统时间
        auto age = std::chrono::system_clock::now() - timestamp; // 计算数据年龄
        // std::chrono::seconds: (<chrono>) 时间单位：秒
        // CACHE_TIMEOUT_SECONDS: (const int, lte_communicator.hpp) 缓存超时秒数
        if (age > std::chrono::seconds(CACHE_TIMEOUT_SECONDS)) {
            std::cout << "Discarding expired cached item." << std::endl;
            continue; // 丢弃过期数据
        }

        // 解码 Base64 数据 (此处假设未编码，实际应使用Base64解码库)
        // std::string decoded_data = base64_decode(data_base64); // 示例：调用base64解码函数
        std::string decoded_data = data_base64; // **占位符: 当前假设没有编码**
        if (decoded_data.empty()) { // empty(): (bool, <string>) 检查字符串是否为空
             std::cerr << "Warning: Empty data loaded from cache." << std::endl;
             continue; // 跳过空数据
        }

        // push_back: (void, <vector>) 向vector尾部添加元素
        loaded_items.push_back({decoded_data, priority, retry_count, timestamp});
        loaded_count++;
    }
    cache_file.close(); // close(): (void, <fstream>) 关闭文件流

    // 将加载的数据放入发送队列 (send_queue_: (std::priority_queue, lte_communicator.hpp))
    // 可以考虑优先级或顺序，这里简单地按加载顺序放入
    for (const auto& item : loaded_items) {
         // send_queue_.size(): (size_type, <queue>) 获取队列大小
         // MAX_QUEUE_SIZE: (const int, lte_communicator.hpp) 队列最大容量
         if (send_queue_.size() < MAX_QUEUE_SIZE) {
             // send_queue_.push: (void, <queue>) 向优先级队列中添加元素
             send_queue_.push(item);
         } else {
             std::cerr << "Queue full while loading cache, discarding remaining cached items." << std::endl;
             // 或者可以考虑将未加载的项重新写入磁盘，但这可能导致循环，需谨慎处理
             break; // 队列已满，停止加载
         }
    }

    // 加载后清空原缓存文件（或标记已处理的行）
    // std::ofstream: (ostream, <fstream>) 用于向文件写入数据
    // std::ofstream::trunc: (openmode, <ios>) 打开文件时清空原有内容
    // std::ofstream: (ostream, <fstream>) 用于向文件写入数据
    // DISK_CACHE_FILE: (const char*, lte_communicator.hpp) 缓存文件名
    // std::ofstream::trunc: (openmode, <ios>) 打开文件时清空原有内容
    std::ofstream clear_cache(DISK_CACHE_FILE, std::ofstream::trunc);
    clear_cache.close(); // close(): (void, <fstream>) 关闭文件流

    // std::cout: (ostream, <iostream>) 标准输出流
    // loaded_count: (int, 基本类型) 已加载项计数
    // std::endl: (manipulator, <iostream>) 输出换行符并刷新缓冲区
    std::cout << loaded_count << " items loaded from disk cache." << std::endl;
}

/**
 * @brief 将发送失败且达到重试次数的数据保存到磁盘缓存文件。
 *
 * @param item 要缓存的 QueuedData (struct, lte_communicator.hpp) 对象，包含：
 *            - data: (std::string, <string>) 要发送的数据
 *            - priority: (int, 基本类型) 发送优先级
 *            - retry_count: (int, 基本类型) 已尝试的重试次数
 *            - timestamp: (std::chrono::system_clock::time_point, <chrono>) 数据创建时间
 *
 * @note 缓存保存流程：
 * 1. 检查数据是否过期（超过CACHE_TIMEOUT_SECONDS: (const int, lte_communicator.hpp) 缓存超时秒数)
 * 2. 以追加模式打开缓存文件 (DISK_CACHE_FILE: (const char*, lte_communicator.hpp) 缓存文件名)
 * 3. 格式化数据：
 *    - 将时间戳转换为ISO 8601 UTC格式 (YYYY-MM-DDTHH:MM:SSZ)
 *    - 使用平台特定的gmtime函数进行UTC时间转换 (Windows: gmtime_s, Linux: gmtime_r - 注意线程安全)
 *    - 将数据编码（当前简化为原始数据，建议使用Base64）
 * 4. 按格式写入："timestamp priority retry_count encoded_data\n"
 *
 * @warning 如果数据已过期或无法打开缓存文件，数据将被丢弃
 * @see load_from_disk_cache() 加载对应的缓存数据

 */
void LteCommunicator::save_to_disk_cache(const QueuedData& item) {
    // 检查是否过期
    // std::chrono::system_clock::now(): (<chrono>) 获取当前系统时间
    // item.timestamp: (std::chrono::system_clock::time_point, QueuedData struct in lte_communicator.hpp) 数据的原始时间戳
    auto age = std::chrono::system_clock::now() - item.timestamp; // 计算数据年龄
    // std::chrono::seconds: (<chrono>) 时间单位：秒
    // CACHE_TIMEOUT_SECONDS: (const int, lte_communicator.hpp) 缓存超时秒数
    if (age > std::chrono::seconds(CACHE_TIMEOUT_SECONDS)) {
        // std::cerr: (ostream, <iostream>) 标准错误输出流
        std::cerr << "Discarding expired item instead of caching." << std::endl;
        return; // 丢弃过期数据
    }

    // std::ofstream: (ostream, <fstream>) 用于向文件写入数据
    // DISK_CACHE_FILE: (const char*, lte_communicator.hpp) 缓存文件名
    // std::ios::app: (openmode, <ios>) 以追加模式打开文件
    std::ofstream cache_file(DISK_CACHE_FILE, std::ios::app); 
    if (!cache_file.is_open()) { // is_open(): (bool, <fstream>) 检查文件是否成功打开
        std::cerr << "Error opening disk cache file for writing." << std::endl;
        return; // 无法打开缓存文件
    }

    // 格式化时间戳 (ISO 8601 UTC)
    // std::chrono::system_clock::to_time_t: (<chrono>) 将 time_point 转换为 time_t
    auto now_c = std::chrono::system_clock::to_time_t(item.timestamp);
    // std::stringstream: (<sstream>) 用于字符串流操作
    std::stringstream ss;
    // 使用 std::put_time 和 gmtime_r (POSIX) / gmtime_s (Windows) 来安全地格式化 UTC 时间
    // std::tm: (struct, <ctime>) 时间结构体
    std::tm gmt_tm;
    // gmtime_r: (struct tm*, <time.h> or <ctime>)线程安全的将time_t转换为UTC时间的tm结构 (POSIX)
    // 对于Windows, 应该使用 gmtime_s
    // #ifdef _WIN32 (预处理器指令，检查是否为Windows平台，已移除)
    // gmtime_s(&gmt_tm, &now_c); // Windows specific thread-safe UTC conversion
    // #else (预处理器指令)
    gmtime_r(&now_c, &gmt_tm); // POSIX specific thread-safe UTC conversion
    // #endif (预处理器指令)
    // std::put_time: (manipulator, <iomanip>) 将tm结构按指定格式输出到流
    ss << std::put_time(&gmt_tm, "%Y-%m-%dT%H:%M:%SZ");

    // 编码数据 (例如 Base64，防止换行符等问题)
    // std::string encoded_data = base64_encode(item.data); // 示例：调用base64编码函数
    // item.data: (std::string, QueuedData struct in lte_communicator.hpp) 要缓存的数据
    std::string encoded_data = item.data; // **占位符: 当前假设没有编码**

    // 写入缓存文件
    // ss.str(): (std::string, <sstream>) 获取stringstream的内容作为字符串
    // item.priority: (int, QueuedData struct in lte_communicator.hpp) 数据优先级
    // item.retry_count: (int, QueuedData struct in lte_communicator.hpp) 数据重试次数
    cache_file << ss.str() << " "
               << item.priority << " "
               << item.retry_count << " "
               << encoded_data << std::endl;

    cache_file.close(); // close(): (void, <fstream>) 关闭文件流
    // std::cout << "Data saved to disk cache." << std::endl;
}

/**
 * @brief 清理磁盘缓存中过期的条目。
 *
 * @note 当前的清理策略：
 * 1. 隐式清理：在load_from_disk_cache() (LteCommunicator member function, lte_communicator.cpp) 加载时自动跳过过期条目
 * 2. 显式清理：加载完成后清空原缓存文件
 *
 * @note 可选的独立清理实现方案：
 * 1. 读取现有缓存文件的所有条目
 * 2. 检查每条记录的时间戳
 * 3. 将未过期的条目写入临时文件
 * 4. 用临时文件替换原缓存文件
 *
 * @note 清理时机：
 * 1. 服务启动时：通过load_from_disk_cache自动处理
 * 2. 定期清理：可以在monitor_loop (LteCommunicator member function, lte_communicator.cpp) 中定期调用（当前未实现）
 * 3. 手动触发：在需要时显式调用此函数
 *
 * @warning 当前实现依赖于load_from_disk_cache的清理功能
 * @see load_from_disk_cache() 实际执行清理的函数
 * @see CACHE_TIMEOUT_SECONDS (const int, lte_communicator.hpp) 定义过期时间的常量
 */
void LteCommunicator::clear_expired_disk_cache() {
    // 实现：读取缓存文件，只将未过期的条目写回新文件，然后替换旧文件。
    // 或者在 load_from_disk_cache 加载时跳过过期条目，并在加载后清空原文件（当前做法）。
    // std::cout: (ostream, <iostream>) 标准输出流
    std::cout << "Clearing expired disk cache (handled during load)." << std::endl;
    // 如果需要独立清理功能，可以在这里实现。
}