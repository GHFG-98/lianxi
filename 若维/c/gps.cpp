// 包含 gps.h 和 lte.h 头文件
#include "gps.h"
#include "lte.h"

// 定义 GPS 数据读取缓冲区大小
#define GPS_LEN 1024

// GPS 串口文件描述符
int GPS_fd=0;
// GPS 数据打印/发送开关 (由 main.cpp 控制，通过 extern 引用)
extern int gps_lock;	//GPS打印开关

// GPS 初始化函数
// 打开 GPS 模块连接的串口设备 (/dev/ttymxc3)，并设置串口参数 (9600 波特率, 8 数据位, 无校验, 1 停止位)
// 返回值: 成功返回 1, 失败返回 -1
int GPS_Init()
{
    char dev_name[]="/dev/ttymxc3";	//打开ttymxc3串口


    // 打开串口设备，设置为读写、非阻塞、非控制终端模式
    if((GPS_fd=open(dev_name,O_RDWR|O_NOCTTY|O_NDELAY))<0)
    {
            printf("Can't Open the ttymx3 Serial Port\n"); // 打开失败则打印错误信息
            return -1;
    }
    set_serial( GPS_fd,9600,8,'N',1);//设置波特率
    return 1;
}

// GPS 数据分析线程函数
// 循环读取 GPS 串口数据，解析 GPRMC 语句，打印解析结果，并将格式化后的数据添加到 LTE 发送队列
// param: 线程参数 (运行控制标志指针)
void *gps_analysis(void* param)
{
    int *run=(int*)param;      //线程启动，退出控制标志指针
    int n=0; // 读取到的字节数
    GPRMC gprmc; // GPRMC 数据结构体
    char buff[GPS_LEN]; // GPS 数据读取缓冲区

    while((*run)&0x0f) // 循环直到退出标志被设置
    {
        sleep(2); // 每 2 秒读取一次数据

        if(gps_lock) // 检查 GPS 数据处理开关是否打开
        {
            // 读取串口数据
            if((n=read(GPS_fd,buff,sizeof(buff)))<0)
             {
                printf("gps read error\n"); // 读取错误则打印信息并尝试重启 GPS
                GPS_Restart();
             }
    //        printf("buff:%s\n",buff); // (调试用) 打印原始数据

             memset(&gprmc, 0 , sizeof(gprmc)); // 清空 GPRMC 结构体

             gps_analyse(buff,&gprmc); // 解析 GPRMC 数据

             print_gps(&gprmc); // 打印解析结果并将数据添加到 LTE 队列
        }

    }
    pthread_exit(0); // 线程退出
}

// GPS 重启函数
// 关闭并重新初始化 GPS 串口
void GPS_Restart()
{
    GPS_Close();
    GPS_Init();
}

// GPS 关闭函数
// 关闭 GPS 串口文件描述符
void GPS_Close()
{
    close(GPS_fd);
}

// 串口设置函数
// fd: 文件描述符
// nSpeed: 波特率
// nBits: 数据位 (7 or 8)
// nEvent: 校验位 ('O', 'E', 'N')
// nStop: 停止位 (1 or 2)
// 返回值: 成功返回 0, 失败返回 -1
int set_serial(int GPS_fd,int nSpeed,int nBits,char nEvent,int nStop)

{

    struct termios newttys1,oldttys1; // termios 结构体，用于存储和修改串口属性



     /*保存原有串口配置*/

     if(tcgetattr(GPS_fd,&oldttys1)!=0) // 获取当前串口属性并保存到 oldttys1

     {

          printf("Setupserial 1"); // 获取失败打印错误信息

          return -1;

     }

     memset(&newttys1,0,sizeof(newttys1));/* 先将新串口配置清0 */

     newttys1.c_cflag|=(CLOCAL|CREAD ); /* CREAD 开启串行数据接收，CLOCAL并打开本地连接模式 (忽略调制解调器状态线) */



     newttys1.c_cflag &=~CSIZE;/* 设置数据位前先清除 CSIZE 标志 */

     /* 数据位选择 */

     switch(nBits)

     {

         case 7:

             newttys1.c_cflag |=CS7;

             break;

         case 8:

             newttys1.c_cflag |=CS8;

             break;

     }

     /* 设置奇偶校验位 */

     switch( nEvent )

     {

         case '0':  /* 奇校验 (这里应该是 'O'?) */

             newttys1.c_cflag |= PARENB;/* 开启奇偶校验 */

             newttys1.c_iflag |= (INPCK | ISTRIP);/*INPCK打开输入奇偶校验；ISTRIP去除字符的第八个比特  */

             newttys1.c_cflag |= PARODD;/*启用奇校验(默认为偶校验)*/

             break;

         case 'E':/*偶校验*/

             newttys1.c_cflag |= PARENB; /*开启奇偶校验  */

             newttys1.c_iflag |= ( INPCK | ISTRIP);/*打开输入奇偶校验并去除字符第八个比特*/

             newttys1.c_cflag &= ~PARODD;/*启用偶校验*/

             break;

         case 'N': /*无奇偶校验*/

             newttys1.c_cflag &= ~PARENB;

             break;

     }

     /* 设置波特率 */

    switch( nSpeed )

    {

        case 2400:

            cfsetispeed(&newttys1, B2400); // 设置输入波特率

            cfsetospeed(&newttys1, B2400); // 设置输出波特率

            break;

        case 4800:

            cfsetispeed(&newttys1, B4800);

            cfsetospeed(&newttys1, B4800);

            break;

        case 9600:

            cfsetispeed(&newttys1, B9600);

            cfsetospeed(&newttys1, B9600);

            break;

        case 115200:

            cfsetispeed(&newttys1, B115200);

            cfsetospeed(&newttys1, B115200);

            break;

        default: // 默认设置为 9600

            cfsetispeed(&newttys1, B9600);

            cfsetospeed(&newttys1, B9600);

            break;

    }

     /*设置停止位*/

    if( nStop == 1)/* 设置停止位；若停止位为1，则清除CSTOPB，若停止位为2，则激活CSTOPB */

    {

        newttys1.c_cflag &= ~CSTOPB;/*默认为一位停止位； */

    }

    else if( nStop == 2)

    {

        newttys1.c_cflag |= CSTOPB;/* CSTOPB表示送两位停止位 */

    }



    /* 设置最少字符和等待时间，对于接收字符和等待时间没有特别的要求时*/
    // 设置为非规范模式 (原始模式) 下的读取行为
    newttys1.c_cc[VTIME] = 0;/* 非规范模式读取时的超时时间 (单位：0.1秒)，0 表示不超时 */

    newttys1.c_cc[VMIN]  = 0; /* 非规范模式读取时的最小字符数，0 表示 read() 立即返回 (非阻塞) */

    tcflush(GPS_fd ,TCIFLUSH);/* tcflush清空终端未完成的输入/输出请求及数据；TCIFLUSH表示清空正收到的数据，且不读取出来 */



     /*激活配置使其生效*/

    if((tcsetattr( GPS_fd, TCSANOW,&newttys1))!=0) // 应用新的串口设置 (TCSANOW: 立即生效)

    {

        printf("com set error"); // 设置失败打印错误信息并退出

        exit(1);

    }



    return 0;

}

// GPS 数据解析函数 (GPRMC 语句)
// buff: 包含 GPRMC 语句的字符串缓冲区
// gps_data: 指向 GPRMC 结构体的指针，用于存储解析结果
// 返回值: 成功返回 0, 失败返回 -1
int gps_analyse (char *buff,GPRMC *gps_data)

{

    char *ptr=NULL; // 指向 GPRMC 语句起始位置的指针

     if(gps_data==NULL) // 检查指针是否为空

      {

         return -1;

      }

      if(strlen(buff)<10) // 检查缓冲区长度是否足够

      {

         return -1;

      }

/* 如果buff字符串中包含字符"$GPRMC"则将$GPRMC的地址赋值给ptr */

      if(NULL==(ptr=strstr(buff,"$GPRMC"))) // 查找 "$GPRMC" 子串

      {

         return -1; // 未找到则返回失败

      }

/* sscanf函数为从字符串输入，意思是将ptr内存单元的值作为输入分别输入到后面的结构体成员 */
      // 从 GPRMC 语句中解析数据
      // 注意：这里的解析格式字符串可能不完全健壮，例如速度和日期之间的空字段没有处理
      // 磁偏角和模式之间的空字段也没有处理
      sscanf(ptr,"$GPRMC,%d.00,%c,%f,N,%f,E,%f,,%d,,,%c*",&(gps_data->time),&(gps_data->pos_state),&(gps_data->latitude),&(gps_data->longitude),&(gps_data->speed),&(gps_data->date),&(gps_data->mode));



//      printf("ls\n");
//      printf("$GPRMC,%d.00,%c,%f,N,%f,E,%f,,%d,,,%c*",(gps_data->time),(gps_data->pos_state),(gps_data->latitude),(gps_data->longitude),(gps_data->speed),(gps_data->date),(gps_data->mode));
//      printf("\nls");

      return 0;
}

// GPS 数据打印并将格式化数据添加到 LTE 发送队列
// gps_data: 指向 GPRMC 结构体的指针
void print_gps (GPRMC *gps_data)
{
    char GPS_send[512]; // LTE 发送缓冲区
    char buf[512]; // 临时格式化缓冲区
    memset(GPS_send,0,512);
    memset(buf,0,512);
	//格式化写入GPS数据并打印到控制台
    printf("===========================================================\n");
    printf("==   GPS state bit : %c  [A:有效状态 V:无效状态]              \n",gps_data->pos_state);
    sprintf(buf,"GPS state bit : %c",gps_data->pos_state); // 格式化状态位
    strcpy(GPS_send,buf); // 复制到发送缓冲区
    memset(buf,0,512);

    printf("==   GPS mode  bit : %c  [A:自主定位 D:差分定位]               \n", gps_data->mode);
    sprintf(buf,"PS mode  bit : %c",gps_data->mode); // 格式化模式位
    strcat(GPS_send,buf); // 追加到发送缓冲区
    memset(buf,0,512);

    // 打印日期 (注意：这里假设年份是 20xx 年)
    printf("==   Date : 20%02d-%02d-%02d                                  \n",gps_data->date%100,(gps_data->date%10000)/100,gps_data->date/10000);
    sprintf(buf,"Date : 20%02d-%02d-%02d",gps_data->date%100,(gps_data->date%10000)/100,gps_data->date/10000); // 格式化日期
    strcat(GPS_send,buf);
    memset(buf,0,512);

    // 打印时间 (注意：这里将 UTC 时间 +8 小时转换为北京时间)
    printf("==   Time : %02d:%02d:%02d                                   \n",(gps_data->time/10000+8)%24,(gps_data->time%10000)/100,gps_data->time%100);
    sprintf(buf,"Time : %02d:%02d:%02d",(gps_data->time/10000+8)%24,(gps_data->time%10000)/100,gps_data->time%100); // 格式化时间
    strcat(GPS_send,buf);
    memset(buf,0,512);

    // 打印纬度 (将 ddmm.mmmm 格式转换为度分秒格式)
    printf("==   纬度 : 北纬:%d度%d分%d秒                              \n", ((int)gps_data->latitude) / 100, (int)(gps_data->latitude - ((int)gps_data->latitude / 100 * 100)), (int)(((gps_data->latitude - ((int)gps_data->latitude / 100 * 100)) - ((int)gps_data->latitude - ((int)gps_data->latitude / 100 * 100))) * 60.0));
    sprintf(buf,"Northern Latitude : %ddeg%d'%d''",((int)gps_data->latitude) / 100, (int)(gps_data->latitude - ((int)gps_data->latitude / 100 * 100)), (int)(((gps_data->latitude - ((int)gps_data->latitude / 100 * 100)) - ((int)gps_data->latitude - ((int)gps_data->latitude / 100 * 100))) * 60.0)); // 格式化纬度
    strcat(GPS_send,buf);
    memset(buf,0,512);

    // 打印经度 (将 dddmm.mmmm 格式转换为度分秒格式)
    printf("==   经度 : 东经:%d度%d分%d秒                              \n", ((int)gps_data->longitude) / 100, (int)(gps_data->longitude - ((int)gps_data->longitude / 100 * 100)), (int)(((gps_data->longitude - ((int)gps_data->longitude / 100 * 100)) - ((int)gps_data->longitude - ((int)gps_data->longitude / 100 * 100))) * 60.0));
    sprintf(buf,"East Longitude : %ddeg%d'%d''",((int)gps_data->longitude) / 100, (int)(gps_data->longitude - ((int)gps_data->longitude / 100 * 100)), (int)(((gps_data->longitude - ((int)gps_data->longitude / 100 * 100)) - ((int)gps_data->longitude - ((int)gps_data->longitude / 100 * 100))) * 60.0)); // 格式化经度
    strcat(GPS_send,buf);
    memset(buf,0,512);

    // 打印速度 (注意：原始单位是 knots，这里直接打印，注释为 m/s 可能不准确，1 knot ≈ 0.514 m/s)
    printf("==   速度 : %.3f  m/s                                      \n",gps_data->speed);
    sprintf(buf,"Speed : %.3f  m/s",gps_data->speed); // 格式化速度
    strcat(GPS_send,buf);
    memset(buf,0,512);

    printf("==                                                       \n");

    printf("===========================================================\n");

    LTE_GPS_List(GPS_send);	//将格式化后的 GPS 数据字符串插入 LTE 发送队列


}
