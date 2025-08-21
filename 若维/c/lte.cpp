// 包含 LTE 模块相关的头文件
#include"lte.h"

// LTE 模块 AT 指令状态结构体
struct AT_State{                 //定义链队列
    int CPIN;   // SIM 卡状态
    int CREG;   // 网络注册状态 (CS)
    int CGREG;  // 网络注册状态 (GPRS)
    int QICSGP; // 配置 TCP/IP 上下文
    int QIACT;  // 激活 PDP 上下文
    int QIOPEN; // 打开 Socket 服务
    int QISTATE;// 查询 Socket 服务状态
    int QISEND; // 发送数据准备就绪
    int QISENT; // 数据发送成功
}LTE_State;

// 数据队列节点结构体
struct Data{                 //定义链队列
    char data[512]; // 存储数据的缓冲区
    struct Data *next; // 指向下一个节点的指针
};

// CAN 数据队列头尾指针
struct Data *can_head,*can_rear;  //定义队列头尾部
static pthread_rwlock_t can_rwlock; // CAN 数据队列读写锁

// GPS 数据队列头尾指针
struct Data *gps_head,*gps_rear;
static pthread_rwlock_t gps_rwlock; // GPS 数据队列读写锁

// 视频/人脸识别数据队列头尾指针
struct Data *video_head,*video_rear;
static pthread_rwlock_t video_rwlock; // 视频数据队列读写锁

int EC20_fd; // EC20 LTE 模块的文件描述符
int wait_flag = 0; // 等待标志 (未使用?)
int count=0; // 用于 LTE_Restart 重启计数 和 LTE_send 队列切换
extern int gps_lock; // GPS 数据发送锁 (由 main.cpp 控制)

// EC20模块初始化函数
// 打开串口设备 /dev/ttyUSB2，并进行串口初始化设置
void LTE_Init()
{
    EC20_fd=open( "/dev/ttyUSB2", O_RDWR|O_NOCTTY|O_NDELAY); // 打开串口设备
    if (EC20_fd == -1)
    {
        printf("Can't Open Serial Port\n"); // 打开失败则打印错误信息
    }
    serial_init(EC20_fd);   //设置波特率并设置为终端状态
    memset(&LTE_State,0,sizeof(struct AT_State)); // 初始化 LTE 状态结构体

}

// EC20模块连接服务器函数
// 初始化数据队列 (CAN, GPS, Video)，并发送一系列 AT 指令配置 LTE 模块并连接到服务器
void LTE_Open()
{
    char CAN_send[512]; // AT 指令发送缓冲区
    int ret; // 存储 pthread_rwlock_init 的返回值

    struct Data *can_q; // CAN 队列临时指针

    printf("LTE Opening\n\n"); // 打印 LTE 正在打开的信息
    //CAN队列初始化
    can_q=(struct Data *)malloc(sizeof(struct Data)); // 分配头节点内存
    can_head=can_rear=can_q; // 初始化头尾指针

    ret=pthread_rwlock_init(&can_rwlock,NULL);//初始化读写锁
    if (ret != 0)
    {
        perror("can_rwlock initialization failed"); // 初始化失败则打印错误并退出
        exit(1);
    }
    struct Data *gps_q; // GPS 队列临时指针
    //GPS队列初始化
    gps_q=(struct Data *)malloc(sizeof(struct Data)); // 分配头节点内存
    gps_head=gps_rear=gps_q; // 初始化头尾指针

    ret=pthread_rwlock_init(&gps_rwlock,NULL);//初始化读写锁
    if (ret != 0)
    {
        perror("gps_rwlock initialization failed"); // 初始化失败则打印错误并退出
        exit(1);
    }
    struct Data *video_q; // Video 队列临时指针
    //video队列初始化
    video_q=(struct Data *)malloc(sizeof(struct Data)); // 分配头节点内存
    video_head=video_rear=video_q; // 初始化头尾指针

    ret=pthread_rwlock_init(&video_rwlock,NULL);//初始化读写锁
    if (ret != 0)
    {
        perror("video_rwlock initialization failed"); // 初始化失败则打印错误并退出
        exit(1);
    }

    // 发送 AT+CPIN? 查询 SIM 卡状态
    memset(CAN_send,0,512);
    strcpy(CAN_send,"AT+CPIN?\x0d\x0a");
    write(EC20_fd,&CAN_send,strlen(CAN_send));
    sleep(1); // 等待响应
    if(LTE_State.CPIN==0) // 检查状态
    {
        printf("CPIN error\n");
        LTE_Restart(); // 出错则尝试重启
    }
    printf("CPIN ok\n\n");

    // 发送 AT+CREG? 查询 CS 网络注册状态
    memset(CAN_send,0,512);
    strcpy(CAN_send,"AT+CREG?\x0d\x0a");
    write(EC20_fd,&CAN_send,strlen(CAN_send));
    sleep(1);
    if(LTE_State.CREG==0)
    {
        printf("CREG error\n");
        LTE_Restart();
    }
    printf("CREG ok\n\n");

    // 发送 AT+CGREG? 查询 GPRS 网络注册状态
    memset(CAN_send,0,512);
    strcpy(CAN_send,"AT+CGREG?\x0d\x0a");
    write(EC20_fd,&CAN_send,strlen(CAN_send));
    sleep(1);
    if(LTE_State.CGREG==0)
    {
        printf("CGREG error\n");
        LTE_Restart();
    }
    printf("CGREG ok\n\n");

    // 发送 AT+QICSGP 配置 TCP/IP 上下文 (APN: CNNET)
    memset(CAN_send,0,512);
    strcpy(CAN_send,"AT+QICSGP=1,1,\"CNNET\",\"\",\"\",1\x0d\x0a");
    write(EC20_fd,&CAN_send,strlen(CAN_send));
    sleep(1);
    // 查询配置结果
    memset(CAN_send,0,512);
    strcpy(CAN_send,"AT+QICSGP=1\x0d\x0a");
    write(EC20_fd,&CAN_send,strlen(CAN_send));
    sleep(1);
    if(LTE_State.QICSGP==0)
    {
        printf("QICSGP error\n");
        LTE_Restart();
    }
    printf("QICSGP ok\n\n");

    // 发送 AT+QIACT=1 激活 PDP 上下文
    memset(CAN_send,0,512);
    strcpy(CAN_send,"AT+QIACT=1\x0d\x0a");
    write(EC20_fd,&CAN_send,strlen(CAN_send));
    sleep(1);
    // 查询激活状态
    memset(CAN_send,0,512);
    strcpy(CAN_send,"AT+QIACT?\x0d\x0a");
    write(EC20_fd,&CAN_send,strlen(CAN_send));
    sleep(1);
    if(LTE_State.QIACT==0)
    {
        printf("QIACT error\n");
        LTE_Restart();
    }
    printf("QIACT ok\n\n");

    // 发送 AT+QIOPEN 打开 TCP 连接 (服务器 IP: 118.184.176.34, 端口: 21846)
    memset(CAN_send,0,512);
    strcpy(CAN_send,"AT+QIOPEN=1,0,\"TCP\",\"118.184.176.34\",21846,0,0\x0d\x0a");
    write(EC20_fd,&CAN_send,strlen(CAN_send));
    sleep(1);
    if(LTE_State.QIOPEN==0)
    {
        printf("QIOPEN error\n");
        LTE_Restart();
    }
    printf("QIOPEN ok\n\n");

    // 发送 AT+QISTATE 查询 Socket 连接状态
    memset(CAN_send,0,512);
    strcpy(CAN_send,"AT+QISTATE=0,1\x0d\x0a");
    write(EC20_fd,&CAN_send,strlen(CAN_send));
    sleep(1);
    if(LTE_State.QISTATE==0)
    {
        printf("QIOPEN error\n"); // 这里应该是 QISTATE error
        LTE_Restart();
    }
    printf("OPENED !\n\n"); // 打印连接成功信息
    gps_lock=1; // 允许 GPS 数据发送

}

// EC20模块断开或重启函数
// 根据错误次数尝试断开重连或重启模块，超过次数则退出程序
void LTE_Restart()
{
    char CAN_send[512]; // AT 指令发送缓冲区

    count++; // 增加重启计数
    if(count<=3) // 前三次尝试断开重连
    {
        memset(&LTE_State,0,sizeof(struct AT_State)); // 重置状态
        LTE_Close(); // 关闭连接
        LTE_Open(); // 重新打开连接
    }
    else if(count==3) // 第四次尝试重启模块 (这里逻辑似乎有误，应该是 count > 3?)
    {
        memset(&LTE_State,0,sizeof(struct AT_State)); // 重置状态
        LTE_Close(); // 关闭连接
        // 发送 AT+CFUN=0 关闭射频功能
        memset(CAN_send,0,512);
        strcpy(CAN_send,"AT+CFUN=0\x0d\x0a");
        write(EC20_fd,&CAN_send,strlen(CAN_send));
        sleep(1);
        // 发送 AT+CFUN=1 开启射频功能 (重启)
        memset(CAN_send,0,512);
        strcpy(CAN_send,"AT+CFUN=1\x0d\x0a");
        write(EC20_fd,&CAN_send,strlen(CAN_send));
        sleep(1);
        LTE_Open(); // 重新打开连接
    }
    else // 超过重启次数，退出程序
    {
        LTE_Close(); // 关闭连接
        printf("Please check SIM card\n"); // 提示检查 SIM 卡
        exit(0); // 退出程序
    }
    printf("Restart ok\n"); // 打印重启成功信息
}

// 断开服务器连接函数
// 发送 AT 指令关闭 Socket 连接并取消 PDP 上下文激活，销毁读写锁
void LTE_Close()
{
    char CAN_send[512]; // AT 指令发送缓冲区
    gps_lock=0; // 禁止 GPS 数据发送

    // 发送 AT+QICLOSE 关闭 Socket 连接
    memset(CAN_send,0,512);
    strcpy(CAN_send,"AT+QICLOSE=0\x0d\x0a");
    write(EC20_fd,&CAN_send,strlen(CAN_send));
    sleep(1);
    printf("QICLOSE ok\n\n");
    // 发送 AT+QIDEACT 取消 PDP 上下文激活
    memset(CAN_send,0,512);
    strcpy(CAN_send,"AT+QIDEACT=1\x0d\x0a");
    write(EC20_fd,&CAN_send,strlen(CAN_send));
    sleep(1);
    printf("QIDEACT ok\n\n");
	//销毁读写锁
    pthread_rwlock_destroy(&can_rwlock);
    pthread_rwlock_destroy(&gps_rwlock);
    pthread_rwlock_destroy(&video_rwlock);
}

// CAN 数据入队函数
// 将 CAN 数据添加到 CAN 数据队列尾部 (线程安全)
void LTE_CAN_List(char data[])
{
    struct Data *p; // 新节点指针
    //将接受数据插入CAN队列
    pthread_rwlock_wrlock(&can_rwlock); // 获取写锁
    p=(struct Data *)malloc(sizeof(struct Data)); // 分配新节点内存
    strcpy(p->data,data); // 复制数据
    p->next=NULL; // 新节点是尾节点
    can_rear->next=p; // 原尾节点指向新节点
    can_rear=p; // 更新尾指针
    pthread_rwlock_unlock(&can_rwlock); // 释放写锁
}

// GPS 数据入队函数
// 将 GPS 数据添加到 GPS 数据队列尾部 (线程安全)
void LTE_GPS_List(char data[])
{
    struct Data *p; // 新节点指针
    //将接受数据插入GPS队列
    pthread_rwlock_wrlock(&gps_rwlock); // 获取写锁
    p=(struct Data *)malloc(sizeof(struct Data)); // 分配新节点内存
    strcpy(p->data,data); // 复制数据
    p->next=NULL; // 新节点是尾节点
    gps_rear->next=p; // 原尾节点指向新节点
    gps_rear=p; // 更新尾指针
    pthread_rwlock_unlock(&gps_rwlock); // 释放写锁
}

// 视频/人脸识别数据入队函数
// 将 Video 数据添加到 Video 数据队列尾部 (线程安全)
void LTE_VIDEO_List(char data[])
{
    struct Data *p; // 新节点指针
    //将接受数据插入VIDEO队列
    pthread_rwlock_wrlock(&video_rwlock); // 获取写锁
    p=(struct Data *)malloc(sizeof(struct Data)); // 分配新节点内存
    strcpy(p->data,data); // 复制数据
    p->next=NULL; // 新节点是尾节点
    video_rear->next=p; // 原尾节点指向新节点
    video_rear=p; // 更新尾指针
    pthread_rwlock_unlock(&video_rwlock); // 释放写锁
}

// EC20模块接收线程函数
// 循环读取串口数据，解析 AT 指令响应，并更新 LTE_State 状态
void *LTE_recv(void* param)
{
    int *run=(int*)param;       //线程启动，退出控制标志指针
    int nread; // 读取到的字节数
    // AT 指令响应回调字符串结构体
    struct AT_Callback{

        char CPIN[64]="+CPIN: READY"; // SIM 卡就绪
        char CREG[64]="+CREG: 0,1";   // CS 网络注册成功
        char CGREG[64]="+CGREG: 0,1";  // GPRS 网络注册成功
        char QICSGP[64]="+QICSGP: 1,\"CNNET\",\"\",\"\",1"; // TCP/IP 上下文配置成功
        //"+QIACT: 1,1,1,"10.47.0.143"

OK
" // PDP 上下文激活成功示例
        char QIACT[64]="+QIACT: 1,1,1"; // PDP 上下文激活成功标识
        char QIOPEN[64]="+QIOPEN: 0,0"; // Socket 打开成功
        //"+QISTATE: 0,"TCP","118.184.176.34",21846,17595,2,1,0,0,"usbat"

OK
" // Socket 状态查询成功示例
        char QISTATE[64]="+QISTATE: 0,\"TCP\""; // Socket 状态查询成功标识
        char QISEND[64]=">"; // 准备好接收发送数据
        char QISENT[64]="SEND OK"; // 数据发送成功

    }LTE_Callback;

    char CAN_recv[512]; // 串口接收缓冲区
    memset (CAN_recv, 0, sizeof(CAN_recv)); // 清空缓冲区
    while((*run)&0x0f) // 循环直到退出标志被设置
    {
        memset (CAN_recv, 0, sizeof(CAN_recv)); // 清空缓冲区
        nread=read (EC20_fd, CAN_recv, 512); // 读取串口数据
        //验证连接成功
		if(nread>0&&nread!=512) // 如果读取到数据且不是完整缓冲区 (避免部分读取?)
        {
            printf ("nread=%d,%s\x0d\x0a", nread, CAN_recv); // 打印接收到的数据
            // 检查是否包含特定 AT 指令响应，并更新状态
            if(strstr(CAN_recv,LTE_Callback.CPIN))
            {
                //printf ("nread=%d,%s\x0d\x0a", nread, CAN_recv);
                LTE_State.CPIN=1;
            }
            if(strstr(CAN_recv,LTE_Callback.CREG))
            {
                //printf ("nread=%d,%s\x0d\x0a", nread, CAN_recv);
                LTE_State.CREG=1;
            }
            if(strstr(CAN_recv,LTE_Callback.CGREG))
            {
                //printf ("nread=%d,%s\x0d\x0a", nread, CAN_recv);
                LTE_State.CGREG=1;
            }
            if(strstr(CAN_recv,LTE_Callback.QICSGP))
            {
                //printf ("nread=%d,%s\x0d\x0a", nread, CAN_recv);
                LTE_State.QICSGP=1;
            }
            if(strstr(CAN_recv,LTE_Callback.QIACT))
            {
                //printf ("nread=%d,%s\x0d\x0a", nread, CAN_recv);
                LTE_State.QIACT=1;
            }
            if(strstr(CAN_recv,LTE_Callback.QIOPEN))
            {
                //printf ("nread=%d,%s\x0d\x0a", nread, CAN_recv);
                LTE_State.QIOPEN=1;
            }
            if(strstr(CAN_recv,LTE_Callback.QISTATE))
            {
                //printf ("nread=%d,%s\x0d\x0a", nread, CAN_recv);
                LTE_State.QISTATE=1;
            }
            if(strstr(CAN_recv,LTE_Callback.QISEND)) // 收到 '>' 表示可以发送数据
            {
                //printf ("nread=%d,%s\x0d\x0a", nread, CAN_recv);
                LTE_State.QISEND=1;
            }
            if(strstr(CAN_recv,LTE_Callback.QISENT)) // 收到 "SEND OK" 表示数据发送成功
            {
                //printf ("nread=%d,%s\x0d\x0a", nread, CAN_recv);
                LTE_State.QISENT=1;
            }
        }
    }
    pthread_exit(0);   //线程关闭
}

// 数据发送线程函数
// 循环轮询 CAN、GPS、Video 数据队列，将队列中的数据通过 LTE 模块发送出去
void *LTE_send(void* param)
{
    struct Data *p;          // 临时节点指针，用于释放出队节点内存
    char CAN_send[512]; // AT 指令发送缓冲区
    char data[512]; // 数据发送缓冲区
    int *run=(int*)param;       //线程启动，退出控制标志指针
    static pthread_rwlock_t *lte_rwlock; // 当前操作队列的读写锁指针
    struct Data *(*lte_head),*(*lte_rear); // 当前操作队列的头尾指针的指针


    while((*run)&0x0f) // 循环直到退出标志被设置
    {
        count++; // 队列切换计数器
		//循环切换队列 (CAN -> GPS -> Video -> CAN ...)
        switch (count) {
        case 1: // 处理 CAN 队列
            lte_rwlock=&can_rwlock;
            pthread_rwlock_rdlock(lte_rwlock); // 获取 CAN 队列读锁 (实际应该获取写锁? 因为要修改队列)
            lte_head=&can_head;
            lte_rear=&can_rear;
            break;
        case 2: // 处理 GPS 队列
            lte_rwlock=&gps_rwlock;
            pthread_rwlock_rdlock(lte_rwlock); // 获取 GPS 队列读锁
            lte_head=&gps_head;
            lte_rear=&gps_rear;
            break;
        case 3: // 处理 Video 队列
            lte_rwlock=&video_rwlock;
            pthread_rwlock_rdlock(lte_rwlock); // 获取 Video 队列读锁
            lte_head=&video_head;
            lte_rear=&video_rear;
            count=0; // 重置计数器，下次从 CAN 开始
            break;
        default: // 理论上不会执行到这里
            count=0;
            break;
        }


        if(*lte_head!=*lte_rear) // 如果当前队列不为空
        {
            // 发送 AT+QISEND=0 指令，准备发送数据
            memset(CAN_send,0,512);
            strcpy(CAN_send,"AT+QISEND=0\x0d\x0a");
            write(EC20_fd,&CAN_send,strlen(CAN_send));

            // 从队列头部取出一个数据节点
            p=(*lte_head)->next; // p 指向第一个有效数据节点
            strcpy(data,p->data); // 复制数据到发送缓冲区
            (*lte_head)->next=p->next; // 头节点指向下一个节点
            if(p->next==NULL) // 如果取出的是最后一个节点
            {
                *lte_rear=*lte_head; // 更新尾指针指向头节点 (队列变空)
                printf("ok"); // 打印信息 (意义不明)
            }
            free(p); // 释放取出的节点内存

            usleep(100000); // 等待 100ms，确保收到 '>' 响应
            if(LTE_State.QISEND==1) // 如果收到了 '>' 响应
            {
                memset(CAN_send,0,512);
                strcpy(CAN_send,data); // 将数据复制到发送缓冲区
                printf(CAN_send); // 打印要发送的数据
                printf("\n");
                strcat(CAN_send,"\x1a"); // 追加 CTRL+Z 作为结束符
                write(EC20_fd,&CAN_send,strlen(CAN_send)); // 发送数据

                usleep(100000);     //发送间隔100ms
                LTE_State.QISEND=0; // 重置 QISEND 状态
                if(LTE_State.QISENT==1) // 如果收到了 "SEND OK" 响应
                {
                    LTE_State.QISENT=0; // 重置 QISENT 状态
                    printf("SENT\n"); // 打印发送成功信息
                }
                else // 如果没有立即收到 "SEND OK"，尝试再次发送
                {
                    memset(CAN_send,0,512);
                    strcpy(CAN_send,data);
                    strcat(CAN_send,"\x1a");
                    write(EC20_fd,&CAN_send,strlen(CAN_send));

                    sleep(1); // 等待 1 秒
                    if(LTE_State.QISENT==1) // 再次检查是否收到 "SEND OK"
                    {

                        LTE_State.QISENT=0;
                        printf("SENT\n");
                    }
                    else // 仍然失败，则认为发送错误，尝试重启 LTE
                    {
                        printf("SEND error\n");
                        LTE_Restart();
                    }
                }
            }
            else // 如果没有收到 '>' 响应，认为发送错误，尝试重启 LTE
            {
                printf("SEND error\n");
                LTE_Restart();
            }
        }
        pthread_rwlock_unlock(lte_rwlock); // 释放当前队列的锁
    }
}

// 串口初始化函数
// 配置串口参数 (波特率 9600, 8 数据位, 1 停止位, 无校验, 禁用流控)
void serial_init(int fd)
{
    struct termios options; // termios 结构体，用于存储和修改串口属性
    tcgetattr(fd, &options); // 获取当前串口属性
    options.c_cflag |= ( CLOCAL | CREAD ); // 设置 CLOCAL: 忽略调制解调器状态线, CREAD: 使能接收
    options.c_cflag &= ~CSIZE; // 清除数据位设置
    options.c_cflag &= ~CRTSCTS; // 禁用 RTS/CTS 硬流控
    options.c_cflag |= CS8; // 设置数据位为 8 位
    options.c_cflag &= ~CSTOPB; // 设置停止位为 1 位 (CSTOPB 表示 2 位)
    options.c_iflag |= IGNPAR; // 忽略奇偶校验错误
    options.c_oflag = 0; // 禁用所有输出处理
    options.c_lflag = 0; // 设置为非规范模式 (原始模式)

    cfsetispeed(&options, B9600); // 设置输入波特率为 9600
    cfsetospeed(&options, B9600); // 设置输出波特率为 9600
    tcsetattr(fd,TCSANOW,&options); // 应用新的串口设置 (TCSANOW: 立即生效)
}
