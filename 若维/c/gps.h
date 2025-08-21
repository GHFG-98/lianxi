#ifndef __GPS_H__
#define __GPS_H__

// 包含系统类型、文件状态、文件控制、终端控制、标准输入输出、标准库、字符串处理、POSIX API 和线程库的头文件
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <termios.h> /* PPSIX 终端控制定义*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

// 定义无符号整型和字节类型别名 (BYTE 定义为 int 似乎不太常见，通常是 unsigned char)
typedef unsigned int UINT;
typedef int BYTE;

// GPRMC (Recommended Minimum Specific GPS/TRANSIT Data) 语句解析后的数据结构体
typedef struct __gprmc__
{

   UINT time;/* gps定位时间 (UTC 时间，格式 hhmmss) */

   char pos_state;/*gps状态位 ('A' = 数据有效, 'V' = 数据无效) */

   float latitude;/*纬度 (格式 ddmm.mmmm) */

   float longitude;/* 经度 (格式 dddmm.mmmm) */

   float speed; /* 地面速率 (单位：节 knots) */

   float direction;/* 地面航向 (单位：度 degrees) */

   UINT date;  /*日期 (格式 ddmmyy) */

   float declination; /* 磁偏角 (单位：度) */

   char dd; // 磁偏角方向 ('E' = 东, 'W' = 西) (这里变量名 dd 可能有误，应与 declination 对应)

   char mode;/* GPS模式位 ('A' = 自主定位, 'D' = 差分, 'E' = 估算, 'N' = 数据无效) */

}GPRMC;

// 函数声明

// 设置串口参数
// fd: 文件描述符
// nSpeed: 波特率
// nBits: 数据位
// nEvent: 校验位 ('N', 'O', 'E')
// nStop: 停止位 (1 or 2)
// 返回值: 成功返回 0, 失败返回 -1
int set_serial(int fd,int nSpeed, int nBits, char nEvent, int nStop);

// 解析 GPRMC 语句
// buff: 包含 GPRMC 语句的字符串缓冲区
// gps_data: 指向 GPRMC 结构体的指针，用于存储解析结果
// 返回值: 成功返回 1, 失败返回 0
int gps_analyse(char *buff,GPRMC *gps_data);

// 打印 GPRMC 数据 (调试用)
// gps_data: 指向 GPRMC 结构体的指针
void print_gps(GPRMC *gps_data);

// 初始化 GPS 模块 (打开串口等)
// 返回值: 成功返回文件描述符, 失败返回 -1 (或其他错误码? 看实现)
int GPS_Init();

// GPS 数据解析线程函数
// param: 线程参数 (通常是运行控制标志)
void *gps_analysis(void* param);

// 关闭 GPS 模块 (关闭串口等)
void GPS_Close();

// 重启 GPS 模块 (如果需要)
void GPS_Restart();

#endif
