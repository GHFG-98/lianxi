#include "can.h"
#include "lte.h" // 包含 LTE 相关头文件，可能用于将 CAN 数据通过 LTE 发送

// 静态全局变量，存储 CAN 发送和接收的 socket 文件描述符
// 数组索引 0 代表 can0, 索引 1 代表 can1
static int  send_socket_fd[2] = {-1,-1};
static int  recv_socket_fd[2] = {-1,-1};

// 定义用于存储 CAN 消息的链表节点结构
struct Message{
    unsigned int ID;        // CAN 消息 ID
    unsigned char data[8];  // CAN 消息数据 (最多 8 字节)
    struct Message *next;   // 指向下一个节点的指针
};

// CAN 消息链表队列的头指针和尾指针
struct Message *head,*rear;
// 用于保护 CAN 消息链表队列访问的读写锁
static pthread_rwlock_t rwlock;

// 全局标志位，用于控制程序行为
int print_lock=1;               // 控制是否打印接收到的 CAN 报文 (1: 打印, 0: 不打印)
int analysis_lock=1;            // 控制是否解析 CAN 报文 (1: 解析, 0: 不解析)
int print_can_0=1;              // 控制是否打印来自 CAN0 的报文 (1: 打印, 0: 不打印)
int print_can_1=1;              // 控制是否打印来自 CAN1 的报文 (1: 打印, 0: 不打印)
int gps_lock=1;                 // 控制是否打印 GPS 信息 (1: 打印, 0: 不打印)
int video_lock=1;               // 控制是否进行人脸识别 (1: 进行, 0: 不进行)

/**
 * @brief 配置 CAN 接口。
 *        初始化 CAN0 和 CAN1，设置波特率，打开接口，并设置过滤器。
 */
void CAN_Configure()
{
    int port,bitrate;

    // 初始化 CAN0
    port=0;
    bitrate=125*1000; // 设置波特率为 125kbps
    CAN_Init(port,bitrate);
    if(CAN_Open(port)==-1)
    {
        perror("can 0 open errror");
        exit(1);
    }

    // 初始化 CAN1
    port=1;
    bitrate=125*1000; // 设置波特率为 125kbps
    CAN_Init(port,bitrate);
    if(CAN_Open(port)==-1)
    {
        perror("can 1 open errror");
        exit(1);
    }

    printf("\n");

    // 设置 CAN 过滤器 (当前配置为接收所有帧)
    int id=0;
    int mask=0xFFFFFFFF; // 掩码，0xFFFFFFFF 表示不关心 ID 的任何位
    int filter=1;        // 1 表示启用过滤器 (虽然当前规则是接收所有)
    CAN_Filter(port,id,mask,filter); // 注意：这里只为 port=1 (CAN1) 设置了过滤器
}

/**
 * @brief 初始化指定的 CAN 接口。
 *        使用系统命令先关闭接口，然后设置波特率。
 * @param port CAN 端口号 (0 或 1)。
 * @param bitrate 波特率。
 */
void CAN_Init(int port,int bitrate)
{
    char buf[128];
    // 设置波特率之前，先关闭 CAN 接口
    memset(buf,0,128);
    sprintf(buf,"ifconfig can%d down",port);
    system(buf);
    // 设置 CAN 接口类型和波特率
    memset(buf,0,128);
    sprintf(buf,"/sbin/ip link set can%d type can bitrate %d",port,bitrate);
    system(buf);
    memset(buf,0,128);
}

/**
 * @brief 打开指定的 CAN 接口。
 *        使用系统命令启用接口，并创建发送和接收的 socket。
 * @param port CAN 端口号 (0 或 1)。
 * @return 成功返回 0，失败返回 -1。
 */
int CAN_Open(int port)
{
    char buf[128];
    // 启用 CAN 接口
    memset(buf,0,128);
    sprintf(buf,"ifconfig can%d up",port);
    system(buf);

    // 创建发送和接收的 socket
    send_socket_fd[port] = socket_listen(port);
    recv_socket_fd[port] = socket_listen(port);
    if (send_socket_fd[port] < 0 || recv_socket_fd[port] < 0) // 修正：检查 recv_socket_fd
    {
        close(send_socket_fd[port]);
        close(recv_socket_fd[port]);
        printf("\n打开socket can错误\n");
        return  -1;
    }
    // 初始化 CAN 消息队列 (如果尚未初始化)
    // 注意：LIST_Init() 在这里被调用，意味着每次打开 CAN 口都会尝试初始化列表，
    // 但实际上列表和锁是全局的，应该只初始化一次。考虑移到 CAN_Configure 或 main 函数开头。
    LIST_Init();
    return 0; // 成功返回 0
}

/**
 * @brief 关闭指定的 CAN 接口。
 *        关闭 socket 文件描述符，并使用系统命令禁用接口。
 * @param port CAN 端口号 (0 或 1)。
 */
void CAN_Close(int port)
{
    char buf[128];
    // 关闭 socket
    close(send_socket_fd[port]);
    close(recv_socket_fd[port]);
    // 禁用 CAN 接口
    memset(buf,0,128);
    sprintf(buf,"ifconfig can%d down",port);
    system(buf);  // 执行系统命令关闭指定CAN端口(port为0或1对应can0/can1)
}

/**
 * @brief 设置 CAN 接收过滤器。
 * @param port CAN 端口号。
 * @param id CAN ID。
 * @param mask CAN ID 掩码。
 * @param filter 过滤器模式 (1 表示启用，0 表示禁用或接收所有)。
 * @return 总是返回 0。
 */
int CAN_Filter(int port,int id,int mask,int filter)
{
    const int n = 1; // 过滤器规则数量
    struct can_filter rfilter[n];

    if(filter)
    {
        // 启用过滤器
        // 规则: (received_can_id & mask) == (id & mask)
        rfilter[0].can_id   = id;
        rfilter[0].can_mask = mask;
        // 设置发送 socket 的过滤器 (通常过滤器是为接收设置的，这里可能意图是设置接收 socket)
        // 修正：应该设置 recv_socket_fd[port]
        // (void)setsockopt(send_socket_fd[port], SOL_CAN_RAW, CAN_RAW_FILTER, rfilter, n * sizeof(struct can_filter));
        (void)setsockopt(recv_socket_fd[port], SOL_CAN_RAW, CAN_RAW_FILTER, rfilter, n * sizeof(struct can_filter));
    }
    else
    {
        // 禁用过滤器 (接收所有帧)
        (void)setsockopt(recv_socket_fd[port], SOL_CAN_RAW, CAN_RAW_FILTER, NULL, 0);
    }

    return  0;
}

/**
 * @brief 初始化 CAN 消息链表队列。
 *        分配头节点内存，初始化头尾指针，并初始化读写锁。
 *        注意：此函数可能被多次调用 (在 CAN_Open 中)，但队列和锁是全局的，
 *        应确保只初始化一次，或者处理重复初始化的情况。
 */
void LIST_Init()
{
    // 检查是否已初始化，避免重复初始化 (简单示例，可能需要更健壮的检查)
    static int list_initialized = 0;
    if (list_initialized) return;

    int ret;
    struct Message *q;
    // 分配头节点
    q=(struct Message *)malloc(sizeof(struct Message));
    if (q == NULL) {
        perror("Failed to allocate memory for list head");
        exit(1);
    }
    head=rear=q;
    head->next = NULL; // 确保头节点的 next 为 NULL

    // 初始化读写锁
    ret=pthread_rwlock_init(&rwlock,NULL);
    if (ret != 0)
    {
        perror("rwlock initialization failed");
        // 释放已分配的内存
        free(q);
        exit(1);
    }
    list_initialized = 1; // 标记为已初始化
}

/**
 * @brief 销毁 CAN 消息队列使用的资源。
 *        主要是销毁读写锁。注意：未释放链表内存。
 */
void LIST_Destory()
{
    pthread_rwlock_destroy(&rwlock);    // 销毁读写锁
    // 理想情况下，这里还应该释放链表中所有节点的内存
    // struct Message *p = head;
    // while (p != NULL) {
    //     struct Message *temp = p;
    //     p = p->next;
    //     free(temp);
    // }
    // head = rear = NULL; // 重置指针
}

/**
 * @brief CAN0 接收线程函数。
 *        循环读取 CAN0 接口的数据，如果接收到数据且允许打印，则打印报文信息，
 *        并将消息 (ID 和数据) 加入全局链表队列。
 * @param param 指向线程运行控制标志的指针。
 * @return NULL。
 */
void *can0_receive(void* param)
{
    int nbytes=0;               // read 函数返回值，接收到的字节数
    int count=0;                // 打印报文的序号
    int i;
    struct Message *p;          // 指向新创建的消息节点的指针
    int *run=(int*)param;       // 线程运行控制标志
    int port=0;                 // CAN 端口号

    struct can_frame frame0;    // 用于存储接收到的 CAN 帧

    // 循环直到 run 标志的最低位为 0
    while((*run)&0x0f)
    {
        memset(&frame0, 0x00, sizeof(struct can_frame));
        // 从 CAN0 socket 读取一帧数据 (阻塞操作)
        nbytes = read(recv_socket_fd[port], &frame0, sizeof(struct can_frame));

        // 如果允许打印 CAN0 报文
        if(print_can_0)
        {
            // 如果成功读取到数据 (nbytes > 0)
            if(nbytes > 0) // 修正：检查 nbytes > 0 而不是 nbytes
            {
                // 如果允许打印报文
                if(print_lock)
                {
                    printf("Index:%04d  ",count);
                    printf("CAN%d RX Length:%d DLC=%d ID=0x%X\n",
                           port+1, nbytes, frame0.can_dlc, frame0.can_id); // 修正：长度应为 nbytes
                    printf(" data:0x");
                    for(i = 0; i < frame0.can_dlc; i++)
                    {
                        printf(" %02X", frame0.data[i]);
                    }
                    count++;
                    printf("\n");
                }

                // 将接收到的消息加入队列
                pthread_rwlock_wrlock(&rwlock); // 获取写锁
                p=(struct Message *)malloc(sizeof(struct Message));
                if (p == NULL) {
                    pthread_rwlock_unlock(&rwlock);
                    perror("Failed to allocate memory for CAN message");
                    // 可以考虑继续运行或采取其他错误处理
                    continue;
                }
                p->ID=frame0.can_id;
                memcpy(p->data, frame0.data, frame0.can_dlc); // 使用 memcpy 更安全
                // for(i = 0; i < frame0.can_dlc; i++)
                // {
                //     p->data[i]=frame0.data[i];
                // }
                p->next=NULL;
                rear->next=p; // 将新节点连接到队尾
                rear=p;       // 更新队尾指针
                pthread_rwlock_unlock(&rwlock); // 释放写锁
            }
            else if (nbytes < 0) {
                // 读取出错处理
                perror("CAN0 read error");
                // 可以考虑退出循环或等待一段时间
                usleep(10000); // 稍微等待避免忙循环
            }
            // nbytes == 0 通常表示非阻塞模式下没有数据，或对方关闭连接 (对于 socket)
            // 在阻塞模式下，read 通常不会返回 0，除非指定了读取 0 字节
        }
        else {
             // 如果不允许打印 CAN0，可以稍微休眠一下避免忙等 CPU
             usleep(10000); // 休眠 10ms
        }
    }
    pthread_exit(NULL); // 正常退出线程
}

/**
 * @brief CAN1 接收线程函数。
 *        与 can0_receive 类似，但处理 CAN1 接口。
 * @param param 指向线程运行控制标志的指针。
 * @return NULL。
 */
void *can1_receive(void* param)
{
    int nbytes=0;
    int count=0;
    int i;
    struct Message *p;
    int *run=(int*)param;
    int port=1; // CAN 端口号为 1

    struct can_frame frame1;

    while((*run)&0x0f)
    {
        memset(&frame1, 0x00, sizeof(struct can_frame));
        nbytes = read(recv_socket_fd[port], &frame1, sizeof(struct can_frame));

        if(print_can_1) // 检查是否打印 CAN1
        {
            if(nbytes > 0) // 修正：检查 nbytes > 0
            {
                if(print_lock)
                {
                    printf("Index:%04d  ",count);
                    printf("CAN%d RX Length:%d DLC=%d ID=0x%X\n",
                           port+1, nbytes, frame1.can_dlc, frame1.can_id); // 修正：长度应为 nbytes
                    printf(" data:0x");
                    for(i = 0; i < frame1.can_dlc; i++)
                    {
                        printf(" %02X", frame1.data[i]);
                    }
                    count++;
                    printf("\n");
                }

                // 入队操作
                pthread_rwlock_wrlock(&rwlock);
                p=(struct Message *)malloc(sizeof(struct Message));
                if (p == NULL) {
                    pthread_rwlock_unlock(&rwlock);
                    perror("Failed to allocate memory for CAN message");
                    continue;
                }
                p->ID=frame1.can_id;
                memcpy(p->data, frame1.data, frame1.can_dlc); // 使用 memcpy
                // for(i = 0; i < frame1.can_dlc; i++)
                // {
                //     p->data[i]=frame1.data[i];
                // }
                p->next=NULL;
                rear->next=p;
                rear=p;
                pthread_rwlock_unlock(&rwlock);
            }
            else if (nbytes < 0) {
                perror("CAN1 read error");
                usleep(10000);
            }
        }
         else {
             usleep(10000);
        }
    }
    pthread_exit(NULL);
}

/**
 * @brief CAN DBC 解析线程函数。
 *        循环从全局链表队列中取出 CAN 消息，如果允许解析，则根据 CAN ID (PGN)
 *        解析数据，并将解析结果格式化为字符串，通过 LTE_CAN_List 函数发送出去。
 * @param param 指向线程运行控制标志的指针。
 * @return NULL。
 */
void *dbc_analysis(void* param)
{
    int i;
    struct Message *p;          // 指向要处理的节点的指针
    struct Message *prev;       // 指向 p 前一个节点的指针 (用于删除 p)
    int *run=(int*)param;       // 线程运行控制标志
    unsigned int ID=0;          // 存储取出的 CAN ID
    unsigned char data[8];      // 存储取出的 CAN 数据
    char CAN_send[512];         // 存储格式化后的解析结果字符串

    while((*run)&0x0f)
    {
        int found_message = 0; // 标记本次循环是否处理了消息
        // 尝试获取读锁以检查队列是否为空
        pthread_rwlock_rdlock(&rwlock);
        if(head != rear) // 队列非空
        {
            pthread_rwlock_unlock(&rwlock); // 释放读锁，准备获取写锁

            // 获取写锁以取出并删除节点
            pthread_rwlock_wrlock(&rwlock);
            // 再次检查队列是否为空 (可能在释放读锁和获取写锁之间被其他线程清空)
            if (head != rear) {
                p = head->next; // 获取第一个实际消息节点
                ID = p->ID;
                memcpy(data, p->data, 8); // 复制数据
                // for(i=0;i<8;i++)
                // {
                //     data[i]=p->data[i];
                // }

                // 从链表中移除节点 p
                head->next = p->next;
                if(head->next == NULL) // 如果移除的是最后一个节点
                {
                    rear = head; // 更新尾指针
                }
                free(p); // 释放节点内存
                found_message = 1; // 标记已处理消息
            }
            pthread_rwlock_unlock(&rwlock); // 释放写锁
        }
        else
        {
            pthread_rwlock_unlock(&rwlock); // 队列为空，释放读锁
        }

        // 如果成功取出了消息
        if (found_message)
        {
            // 如果允许解析
            if(analysis_lock)
            {
                memset(CAN_send,0,512);
                // 根据 PGN (ID 的一部分) 解析 J1939 格式报文
                switch((ID<<8)>>16) // 提取 PGN (Parameter Group Number)
                {
                    /* 发动机转速 (PGN 61444, 0xF004) */
                    case 61444: sprintf(CAN_send,"\nEngSpeed: %.3f rpm\n",((data[4]*256+data[3])*0.125)); break; // 注意：字节顺序 data[4] 在前？通常是 data[3]*256+data[4]
                    /* 发动机冷却液温度 (PGN 65262, 0xFEEA) */
                    case 65262: sprintf(CAN_send,"\nEngCoolantTemp: %d ℃\n",(data[0]-40)); break;
                    /* 发动机油位, 发动机油压, 发动机冷却液液位 (PGN 65263, 0xFEEB) */
                    case 65263: sprintf(CAN_send,"\nEngOilLevel :%.1f %%\nEngOilPress : %d Kpa\nEngCoolantLevel %.1f %%:\n",(data[2]*0.4),(data[3]*4),(data[7]*0.4)); break;
                    /* 纬度, 经度 (PGN 65267, 0xFEEF) - 解析似乎有问题，需要验证 */
                    case 65267: sprintf(CAN_send,"\nLatitude : %.8f deg\nLongitude : %.8f deg\n",((unsigned int)(data[3]*256*256*256)+(data[2]*256*256)+(data[1]*256)+data[0])*(1e-7) - 210 ,((unsigned int)(data[7]*256*256*256)+(data[6]*256*256)+(data[5]*256)+data[4])*(1e-7) - 210); break; // 修正：字节顺序和计算方式可能需要根据 J1939 标准调整
                    /* 水累计使用量, 水流量 (PGN 65295, 0xFF0F) */
                    case 65295: sprintf(CAN_send,"\nWaterconsumption: %.1f T\nWaterdischarge : %.1f L/s\n",((unsigned int)(data[3]*256*256*256)+(data[2]*256*256)+(data[1]*256)+data[0])*0.1,((data[5]*256)+data[4])*0.1); break; // 修正：字节顺序和单位 L//s?
                    /* 泡沫液累计使用量, 泡沫液流量 (PGN 65306, 0xFF1A) */
                    case 65306: sprintf(CAN_send,"\nFoamconsumption: %.1f L\nFoamdischarge : %.1f L/s\n",((unsigned int)(data[3]*256*256*256)+(data[2]*256*256)+(data[1]*256)+data[0])*0.1,((data[5]*256)+data[4])*0.1); break; // 修正：字节顺序和单位 L//s?
                    /* 容罐液位 (PGN 65312, 0xFF20) */
                    case 65312: sprintf(CAN_send,"\nTankliquidlevel: %.1f %%\n",(data[0]*0.4)); break; // 修正：根据标准确认因子
                    /* 干粉重量 (PGN 65313, 0xFF21) */
                    case 65313: sprintf(CAN_send,"\nDrypowderweight: %d KG\n",(data[4]*256+data[3])); break; // 修正：字节顺序
                    /* 上装燃油箱液位高度 (PGN 65333, 0xFF35) */
                    case 65333: sprintf(CAN_send,"\nFuellevel: %.1f %%\n",(data[0]*0.4)); break; // 修正：根据标准确认因子
                    default: break; // 未知 PGN，不处理
                }
                // 如果生成了有效的发送字符串 (非空)
                if (strlen(CAN_send) > 0) {
                    LTE_CAN_List(CAN_send); // 将解析结果加入 LTE 发送队列
                }
            }
        }
        else
        {
            // 队列为空，短暂休眠避免忙等
            usleep(10000); // 休眠 10ms
        }
    }
    pthread_exit(NULL);
}

/**
 * @brief 程序运行状态控制线程函数。
 *        检测键盘输入，根据按键切换全局标志位 (如打印、解析、退出等)。
 * @param param 指向线程运行控制标志的指针。
 * @return 指向最终运行状态的指针 (0 表示退出)。
 */
void *running(void* param)
{
    int *run=(int*)param;      // 线程运行控制标志
    static unsigned run_state=1; // 线程自身的运行状态，用于返回给 main 函数

    while((*run)&0x0f) // 循环直到主线程设置停止标志
    {
        if( kbhit() ) // 检测是否有键盘输入
        {
           const int key = getchar(); // 读取按键
           switch(key) {
               case 'q': // 退出
                   run_state=0;
                   // 设置标志位以尽快停止其他依赖打印的线程
                   print_can_0=0;
                   print_can_1=0;
                   gps_lock = 0;
                   analysis_lock = 0;
                   video_lock = 0;
                   *run = 0; // 通知主线程和其他线程退出 (更直接的方式)
                   printf("\nQuit signal received.\n");
                   goto exit_loop; // 直接跳出循环
               case 'p': // 切换通用报文打印状态
                   print_lock=!print_lock;
                   printf("\nMessage printing state changed to: %d\n", print_lock);
                   break;
               case 'a': // 切换报文解析状态
                   analysis_lock=!analysis_lock;
                   printf("\nMessage analysing state changed to: %d\n", analysis_lock);
                   break;
               case '1': // 切换 CAN0 打印状态
                   print_can_0=!print_can_0;
                   printf("\nCAN0 printing state changed to: %d\n", print_can_0);
                   break;
               case '2': // 切换 CAN1 打印状态
                   print_can_1=!print_can_1;
                   printf("\nCAN1 printing state changed to: %d\n", print_can_1);
                   break;
               case 'g': // 切换 GPS 打印状态
                   gps_lock=!gps_lock;
                   printf("\nGPS printing state changed to: %d\n", gps_lock);
                   break;
               case 'f': // 切换人脸识别状态
                   video_lock=!video_lock;
                   printf("\nFace detecting state changed to: %d\n", video_lock);
                   break;
               default:
                   // 可选：处理未知按键
                   break;
           }
        }
        usleep(50000); // 短暂休眠，避免 CPU 占用过高
    }

exit_loop:
    return (void*)&run_state; // 返回最终状态
    // pthread_exit(NULL); // 这行代码不会被执行，因为 return 已经退出
}

/**
 * @brief 检测标准输入是否有字符可读 (非阻塞)。
 *        修改终端设置以实现非阻塞读取。
 * @return 如果有字符可读返回 1，否则返回 0。
 */
// 检测键盘输入的非阻塞函数
// 返回值: 1表示检测到按键, 0表示没有按键
int kbhit()
{
// 定义终端设置结构体变量
struct termios oldt, newt;
int ch;  // 存储读取的字符
int oldf; // 存储文件状态标志

// 示例1: 获取当前终端设置
// tcgetattr函数获取当前终端的属性设置
// STDIN_FILENO是标准输入的文件描述符(值为0)
tcgetattr(STDIN_FILENO, &oldt);
// 示例2: 创建新的终端设置并修改
// 复制旧的设置到新变量
newt = oldt;
// 关闭规范模式(ICANON)和回显(ECHO)
// ~表示按位取反, &=表示按位与后赋值
// 这样设置后终端将不会等待回车键, 也不会显示输入的字符
newt.c_lflag &= ~(ICANON | ECHO);

// 示例3: 应用新的终端设置
// TCSANOW表示立即应用更改
tcsetattr(STDIN_FILENO, TCSANOW, &newt);

// 示例4: 设置非阻塞模式
// F_GETFL获取当前文件状态标志
oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
// F_SETFL设置文件状态标志, O_NONBLOCK表示非阻塞模式
// 这样getchar()不会等待输入, 会立即返回
fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

// 尝试读取一个字符
ch = getchar();

// 恢复旧的终端设置
tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
// 恢复旧的文件状态标志
fcntl(STDIN_FILENO, F_SETFL, oldf);

// 如果读取到字符(不是EOF)
if(ch != EOF)
{
// 示例5: 将字符放回输入缓冲区
// ungetc将字符放回标准输入流, 以便后续getchar()读取
ungetc(ch, stdin);
return 1; // 检测到按键
}
{
return 0; // 没有检测到按键
}

/**
 * @brief 创建、绑定并返回一个 CAN socket 文件描述符。
 * @param port CAN 接口号 (0 或 1)。
 * @return 成功返回 socket 文件描述符，失败返回 -1。
 */
int socket_listen(const int port)
{
    int sockfd = -1;
    struct sockaddr_can _addr; // CAN socket 地址结构
    struct ifreq _ifreq;       // 网络接口请求结构，用于获取接口索引
    char buf[256];             // 临时缓冲区，用于格式化错误信息
    int ret = 0;

     /* 创建 CAN socket (原始套接字，CAN_RAW 协议) */
    sockfd = socket(PF_CAN, SOCK_RAW, CAN_RAW);
    if (sockfd < 0)
    {
        sprintf(buf, "\n\t打开 socket can%d 错误\n\n", port); // 修正：端口号是 port，不是 port+1
        perror("socket creation failed"); // 使用 perror 输出系统错误信息
        // printf(buf);
        return  -1;
    }

     /* 获取 CAN 接口的索引 (index) */
    sprintf(buf, "can%d", port); // 构造接口名称，如 "can0"
    strcpy(_ifreq.ifr_name, buf);
    ret = ioctl(sockfd, SIOCGIFINDEX, &_ifreq); // 通过 ioctl 获取接口索引
    if (ret < 0)
    {
        sprintf(buf, "ioctl SIOCGIFINDEX for can%d failed", port);
        perror(buf);
        // sprintf(buf, "\n\t匹配 socket can%d 错误\n\n", port);
        // printf(buf);
        close(sockfd); // 关闭已创建的 socket
        return  -1;
    }

    /* 绑定 socket 到指定的 CAN 接口 */
    _addr.can_family = AF_CAN;           // 地址族为 AF_CAN
    _addr.can_ifindex = _ifreq.ifr_ifindex; // 设置接口索引

    ret = bind(sockfd, (struct sockaddr *)&_addr, sizeof(_addr));
    if ( ret < 0)
    {
        sprintf(buf, "bind socket to can%d failed", port);
        perror(buf);
        // if (sockfd != -1) // sockfd 肯定不为 -1，否则前面就返回了
        // {
        //     close(sockfd);
        // }
        close(sockfd);
        // sprintf(buf, "\n\t绑定 socket can%d 错误\n\n", port);
        // printf(buf);
        return  -1;
    }

    // 成功
    return  sockfd;
}
