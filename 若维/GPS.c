

/*********************************************************************************
 *      Copyright:  (C) 2017 zoulei
 *                  All rights reserved.
 *
 *       Filename:  GPS.c
 *    Description:  GPS数据处理程序，主要功能：
 *                  - 从串口读取GPS原始数据
 *                  - 解析GPRMC格式的GPS数据
 *                  - 格式化输出GPS定位信息
 *
 *        Version:  1.0.0(2017年06月19日)
 *         Author:  zoulei <zoulei121@gmail.com>
 *      ChangeLog:  1, Release initial version on "2017年06月19日 14时55分30秒"
 *
 ********************************************************************************/

#include <sys/types.h>

#include <sys/stat.h>

#include <fcntl.h>

#include <errno.h>

#include <stdio.h>

#include <string.h>

#include "gps.h"

#define GPS_LEN 1024

int set_serial(int fd,int nSpeed, int nBits, char nEvent, int nStop);

int gps_analyse(char *buff,GPRMC *gps_data);

int print_gps(GPRMC *gps_data);



/* 主函数：GPS数据采集和处理主循环
 * 参数：
 *   argc - 命令行参数个数
 *   argv - 命令行参数数组
 * 返回值：
 *   0 - 正常退出
 *  -1 - 错误退出
 */
int main (int argc, char **argv)
{
    int fd=0;       // 串口文件描述符
    int n=0;        // 读取字节数
    GPRMC gprmc;    // GPS数据结构体
    char buff[GPS_LEN]; // GPS原始数据缓冲区
    char *dev_name="/dev/ttyUSB0"; // 默认串口设备

    /* 打开串口设备 */
    if((fd=open(dev_name,O_RDWR|O_NOCTTY|O_NDELAY))<0)
    {
        perror("Can't Open the ttyUSB0 Serial Port");
        return -1;
    }

    /* 设置串口参数：波特率9600，8数据位，无校验，1停止位 */
    set_serial(fd,9600,8,'N',1);

    /* 主循环：持续读取和处理GPS数据 */
    while(1)
    {
       sleep(2); // 2秒读取一次

       /* 从串口读取GPS原始数据 */
       if((n=read(fd,buff,sizeof(buff)))<0)
       {
           perror("read error");
           return -1;
       }

       printf("buff:%s\n",buff); // 打印原始数据

       /* 初始化GPS数据结构体 */
       memset(&gprmc, 0 , sizeof(gprmc));

       /* 解析GPS数据 */
       gps_analyse(buff,&gprmc);

       /* 打印格式化GPS信息 */
       print_gps(&gprmc);
    }

    close(fd); // 关闭串口
    return 0;
}
    return 0;

}









/*********************************************************************************

 *      Copyright:  (C) 2017 zoulei

 *                  All rights reserved.

 *

 *       Filename:  gps_analyse.c

 *    Description:  This file

 *

 *        Version:  1.0.0(2017��06��19��)

 *         Author:  zoulei <zoulei121@gmail.com>

 *      ChangeLog:  1, Release initial version on "2017��06��19�� 12ʱ16��39��"

 *

 ********************************************************************************/

#include <string.h>

#include <stdio.h>

#include <errno.h>

#include "gps.h"



/* GPS数据解析函数：解析GPRMC格式的GPS数据
 * GPRMC格式示例：$GPRMC,123519,A,4807.038,N,01131.000,E,022.4,084.4,230394,003.1,W*6A
 * 字段说明：
 *   1) UTC时间：hhmmss.ss
 *   2) 状态：A=有效定位，V=无效定位
 *   3) 纬度：ddmm.mmmm
 *   4) 纬度半球：N/S
 *   5) 经度：dddmm.mmmm
 *   6) 经度半球：E/W
 *   7) 地面速率：000.0~999.9节
 *   8) 地面航向：000.0~359.9度
 *   9) UTC日期：ddmmyy
 *  10) 磁偏角：000.0~180.0度
 *  11) 磁偏角方向：E/W
 *  12) 模式指示：A=自主定位，D=差分定位
 *
 * 参数：
 *   buff - 包含GPS原始数据的缓冲区
 *   gps_data - 存储解析结果的GPRMC结构体指针
 * 返回值：
 *   0 - 成功
 *  -1 - 失败
 */
int gps_analyse (char *buff,GPRMC *gps_data)
{
    char *ptr=NULL;

    /* 检查输入参数有效性 */
    if(gps_data==NULL)
    {
        return -1;
    }

    /* 检查数据长度是否足够 */
    if(strlen(buff)<10)
    {
        return -1;
    }

    /* 查找GPRMC数据起始位置 */
    if(NULL==(ptr=strstr(buff,"$GPRMC")))
    {
        return -1;
    }

    /* 解析GPRMC数据到结构体 */
    sscanf(ptr,"$GPRMC,%d.000,%c,%f,N,%f,E,%f,%f,%d,,,%c*",
           &(gps_data->time),
           &(gps_data->pos_state),
           &(gps_data->latitude),
           &(gps_data->longitude),
           &(gps_data->speed),
           &(gps_data->direction),
           &(gps_data->date),
           &(gps_data->mode));

    return 0;
}



/* GPS信息打印函数：格式化输出GPS定位信息
 * 参数：
 *   gps_data - 包含GPS数据的GPRMC结构体指针
 * 返回值：
 *   0 - 成功
 *
 * 显示内容：
 *   1. 标题和作者信息
 *   2. GPS状态和模式
 *   3. 日期和时间（UTC+8时区）
 *   4. 经纬度（度分秒格式）
 *   5. 地面速度
 */
int print_gps (GPRMC *gps_data)
{
    /* 打印标题和作者信息 */
    printf("                                                           \n");
    printf("                                                           \n");
    printf("===========================================================\n");
    printf("==                  全球GPS定位测试模块                 ==\n");
    printf("==              Author: zoulei                           ==\n");
    printf("==              Email: zoulei121@gmail.com               ==\n");
    printf("==              Platform: fl2440                         ==\n");
    printf("===========================================================\n");
    printf("                                                           \n");
    printf("===========================================================\n");

    /* 打印GPS状态信息 */
    printf("==   GPS state bit : %c  [A:有效状态 V:无效状态]          \n",gps_data->pos_state);
    printf("==   GPS mode  bit : %c  [A:自动定位 D:差分定位]          \n", gps_data->mode);

    /* 打印日期和时间（转换为本地时间） */
    printf("==   Date : 20%02d-%02d-%02d                              \n",gps_data->date%100,(gps_data->date%10000)/100,gps_data->date/10000);
    printf("==   Time : %02d:%02d:%02d                                \n",(gps_data->time/10000+8)%24,(gps_data->time%10000)/100,gps_data->time%100);

    /* 打印经纬度（度分秒格式） */
    printf("==   纬度 : 北纬:%d度%d分%d秒                             \n",
           ((int)gps_data->latitude) / 100,
           (int)(gps_data->latitude - ((int)gps_data->latitude / 100 * 100)),
           (int)(((gps_data->latitude - ((int)gps_data->latitude / 100 * 100)) -
                 ((int)gps_data->latitude - ((int)gps_data->latitude / 100 * 100))) * 60.0));

    printf("==   经度 : 东经:%d度%d分%d秒                             \n",
           ((int)gps_data->longitude) / 100,
           (int)(gps_data->longitude - ((int)gps_data->longitude / 100 * 100)),
           (int)(((gps_data->longitude - ((int)gps_data->longitude / 100 * 100)) -
                 ((int)gps_data->longitude - ((int)gps_data->longitude / 100 * 100))) * 60.0));

    /* 打印速度信息 */
    printf("==   速度 : %.3f  m/s                                    \n",gps_data->speed);
    printf("==                                                       \n");
    printf("============================================================\n");

    return 0;
}
}

