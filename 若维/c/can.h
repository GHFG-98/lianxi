#ifndef CAN
#define CAN

// 包含必要的系统和库头文件
#include <stdio.h>    // 标准输入输出库，提供printf等基本的I/O操作
#include <stdlib.h>   // 标准库函数，提供内存管理、字符串转换等功能
#include <string.h>   // 字符串处理函数库，提供memset等内存操作函数
#include <unistd.h>   // UNIX标准函数库，提供close等系统调用
#include <net/if.h>   // 网络接口定义，提供网络接口操作相关的常量和结构
#include <sys/ioctl.h>  // 设备控制接口，用于控制CAN设备的I/O操作
#include <sys/socket.h> // Socket编程接口，提供socket通信相关函数
#include <linux/can.h>  // Linux CAN协议定义，包含CAN帧结构等核心定义
#include <linux/can/raw.h> // 原始CAN socket接口，用于直接访问CAN总线
#include <pthread.h>  // POSIX线程库，用于创建和管理多线程CAN通信
#include <termios.h>  // 终端I/O控制，用于配置串口和终端参数
#include <time.h>     // 时间相关函数，用于消息时间戳和延时操作
#include <fcntl.h>    // 文件控制选项，提供文件和设备的访问控制

// 函数声明

/**
 * @brief 显示帮助信息或程序状态。
 */
void Info();

/**
 * @brief 配置 CAN 总线接口，包括初始化和设置过滤器。
 */
void CAN_Configure();

/**
 * @brief 初始化指定端口的 CAN 接口，设置波特率。
 * @param port CAN 端口号 (例如 0 代表 can0)。
 * @param bitrate 波特率 (例如 125000 代表 125kbps)。
 */
void CAN_Init(int port, int bitrate);

/**
 * @brief 打开指定端口的 CAN 接口，创建 socket。
 * @param port CAN 端口号。
 * @return 成功返回 0 或文件描述符，失败返回 -1。
 */
int CAN_Open(int port);

/**
 * @brief 关闭指定端口的 CAN 接口。
 * @param port CAN 端口号。
 */
void CAN_Close(int port);

/**
 * @brief 设置 CAN 接收过滤器。
 * @param port CAN 端口号。
 * @param id CAN ID。
 * @param mask CAN ID 掩码。
 * @param filter 过滤器模式 (1 表示启用，0 表示禁用或接收所有)。
 * @return 成功返回 0。
 */
int CAN_Filter(int port, int id, int mask, int filter);

/**
 * @brief 初始化用于存储 CAN 消息的链表队列和读写锁。
 */
void LIST_Init();

/**
 * @brief 销毁链表队列使用的资源 (读写锁)。
 */
void LIST_Destory();

/**
 * @brief CAN0 接收线程函数。
 * @param param 线程参数 (通常是运行控制标志的指针)。
 * @return 线程退出状态。
 */
void *can0_receive(void* param);

/**
 * @brief CAN1 接收线程函数。
 * @param param 线程参数。
 * @return 线程退出状态。
 */
void *can1_receive(void* param);

/**
 * @brief CAN DBC 文件解析线程函数。
 * @param param 线程参数。
 * @return 线程退出状态。
 */
void *dbc_analysis(void* param);

/**
 * @brief 程序运行状态控制线程函数 (处理用户输入，控制其他线程启停)。
 * @param param 线程参数。
 * @return 线程退出状态。
 */
void *running(void* param);

/**
 * @brief 检测键盘是否有按键按下 (非阻塞)。
 * @return 如果有按键按下返回非 0 值，否则返回 0。
 */
int kbhit(void);

/**
 * @brief 创建并绑定 CAN socket。
 * @param port CAN 端口号。
 * @return 成功返回 socket 文件描述符，失败返回 -1。
 */
int socket_listen(const int port);

#endif // CAN
