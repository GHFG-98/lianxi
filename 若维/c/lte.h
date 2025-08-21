#ifndef LTE_H
#define LTE_H

// 包含必要的系统和库头文件
#include<fcntl.h>    // 文件控制选项
#include<stdlib.h>   // 标准库函数
#include<stdio.h>    // 标准输入输出
#include<unistd.h>   // POSIX 操作系统 API
#include<string.h>   // 字符串操作
#include <termios.h> // 终端 I/O 控制
#include<sys/types.h> // 基本系统数据类型
#include<sys/stat.h>  // 文件状态信息
#include<sys/signal.h>// 信号处理
#include <pthread.h> // POSIX 线程库

// 函数声明

/**
 * @brief 初始化 LTE 模块 (EC20)。
 *        打开串口设备 (/dev/ttyUSB2)，并进行串口参数配置。
 */
void LTE_Init();

/**
 * @brief 打开 LTE 连接。
 *        执行一系列 AT 命令来检查 SIM 卡状态、网络注册、设置 APN、激活 PDP 上下文、
 *        并建立 TCP 连接到指定服务器。
 *        同时初始化用于 CAN、GPS、VIDEO 数据的队列和锁。
 */
void LTE_Open();

/**
 * @brief 重启 LTE 连接过程。
 *        在连接失败时调用，尝试关闭并重新打开连接。
 *        如果多次失败，会尝试重启模块或退出程序。
 */
void LTE_Restart();

/**
 * @brief 关闭 LTE 连接。
 *        发送 AT 命令关闭 TCP 连接和 PDP 上下文。
 *        销毁用于 CAN、GPS、VIDEO 数据的队列和锁。
 */
void LTE_Close();

/**
 * @brief 将 CAN 数据加入 LTE 发送队列。
 * @param data 要发送的 CAN 数据字符串。
 */
void LTE_CAN_List(char data[]);

/**
 * @brief 将 GPS 数据加入 LTE 发送队列。
 * @param data 要发送的 GPS 数据字符串。
 */
void LTE_GPS_List(char data[]);

/**
 * @brief 将 VIDEO (人脸识别) 数据加入 LTE 发送队列。
 * @param data 要发送的 VIDEO 数据字符串。
 */
void LTE_VIDEO_List(char data[]);

/**
 * @brief LTE 数据发送线程函数。
 *        循环检查 CAN、GPS、VIDEO 数据队列，
 *        如果队列中有数据，则通过 AT+QISEND 命令发送数据到服务器。
 * @param param 指向线程运行控制标志的指针。
 * @return NULL。
 */
void *LTE_send(void* param);

/**
 * @brief LTE AT 指令接收和处理线程函数。
 *        循环读取串口数据，解析 AT 指令的响应或服务器下发的数据。
 *        更新 LTE 状态 (LTE_State)，处理服务器下发的控制指令。
 * @param param 指向线程运行控制标志的指针。
 * @return NULL。
 */
void *LTE_recv(void* param);

/**
 * @brief 设置串口波特率。
 * @param fd 文件描述符。
 * @param speed 波特率值 (例如 B115200)。
 */
void set_speed (int fd, int speed);

/**
 * @brief 设置串口的数据位、停止位和校验位。
 * @param fd 文件描述符。
 * @param databits 数据位 (通常是 8)。
 * @param stopbits 停止位 (通常是 1)。
 * @param parity 校验位 (通常是 'N' 表示无校验)。
 * @return 成功返回 0，失败返回 -1。
 */
int set_Parity (int fd, int databits, int stopbits, int parity);

/**
 * @brief 初始化串口。
 *        调用 set_speed 和 set_Parity 设置串口参数。
 * @param fd 文件描述符。
 */
void serial_init(int fd);


#endif // LTE_H
