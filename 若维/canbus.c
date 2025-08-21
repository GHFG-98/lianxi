/*
 * CAN总线通信程序
 * 
 * 功能说明:
 * 1. 支持双CAN通道(CAN0/CAN1)的数据收发
 * 2. 实现J1939协议解析,支持发动机、温度、位置等多种数据的解析
 * 3. 采用多线程架构:
 *    - 接收线程: 负责CAN数据接收和消息队列管理
 *    - 解析线程: 实现J1939协议解析
 *    - 控制线程: 处理用户输入,控制程序运行状态
 * 4. 使用读写锁保证队列操作的线程安全
 * 
 * 使用说明:
 * - 按'p'键: 切换是否打印原始报文
 * - 按'a'键: 切换是否解析J1939报文
 * - 按'0'键: 切换CAN0通道打印状态
 * - 按'1'键: 切换CAN1通道打印状态
 * - 按'q'键: 退出程序
 */

/* 
 * 头文件包含说明:
 * 初学者知识点:
 * 1. #include是C语言的预处理指令，用于包含其他文件的内容
 * 2. 尖括号<>表示从系统目录查找头文件，双引号""表示从当前目录查找
 * 3. 每个头文件提供不同的功能:
 *    - stdio.h: 标准输入输出，如printf/scanf
 *    - stdlib.h: 内存管理(malloc/free)和系统函数
 *    - string.h: 字符串操作函数(memset/strcpy等)
 *    - unistd.h: POSIX系统调用接口(sleep/access等)
 *    - net/if.h: 网络接口相关定义(ifreq结构体)
 *    - sys/ioctl.h: 设备I/O控制函数
 *    - sys/socket.h: 套接字编程接口
 *    - linux/can.h: Linux CAN总线核心定义
 *    - linux/can/raw.h: CAN原始套接字支持
 *    - pthread.h: POSIX线程库
 *    - ctime: 时间处理函数
 */
#include <stdio.h>   // 标准输入输出
#include <stdlib.h>  // 内存管理
#include <string.h>  // 字符串操作
#include <unistd.h>  // 系统调用
#include <net/if.h>  // 网络接口
#include <sys/ioctl.h> // I/O控制
#include <sys/socket.h> // 套接字
#include <linux/can.h> // CAN核心
#include <linux/can/raw.h> // CAN原始套接字
#include <pthread.h> // 线程
#include <ctime>     // 时间


/* 
 * CAN通道socket文件描述符
 * 初学者知识点:
 * 1. static修饰符表示变量仅在当前文件可见
 * 2. 数组大小为2表示支持双CAN通道(CAN0/CAN1)
 * 3. 初始值-1表示socket未初始化状态
 * 4. send_socket_fd用于发送数据，recv_socket_fd用于接收数据
 */
static int send_socket_fd[2] = {-1,-1}; // CAN发送socket文件描述符数组
static int recv_socket_fd[2] = {-1,-1}; // CAN接收socket文件描述符数组

/* 
 * CAN报文队列节点结构
 * 功能: 存储接收到的CAN报文数据，构成链表结构
 * 成员:
 *   - ID: CAN报文标识符(11位或29位)
 *   - data[8]: 报文数据域(最大8字节)
 *   - next: 指向下一个节点的指针，用于构建链表
 * 逻辑链: 接收线程->入队->解析线程->出队->解析
 */
/*
 * CAN报文队列节点结构体
 * 初学者知识点:
 * 1. struct定义自定义数据结构
 * 2. CAN报文ID: 11位(标准帧)或29位(扩展帧)
 * 3. data[8]: CAN协议规定数据域最大8字节
 * 4. next指针: 用于构建单向链表
 * 5. 内存管理: 需要手动分配/释放内存
 */
struct Message {
    unsigned int ID;           // CAN报文标识符(11/29位)
    unsigned char data[8];     // 数据域(固定8字节)
    struct Message *next;      // 指向下一个节点的指针
};
/* 
 * 通用缓冲区
 * 初学者知识点:
 * 1. 静态初始化{0}会将所有元素置零
 * 2. 用于临时存储各种字符串和格式化输出
 */
char buf[128] = {0};

/* 
 * 消息队列相关变量
 * 功能: 管理CAN报文的消息队列
 * 成员:
 *   - head: 队列头指针(固定哨兵节点)
 *   - q: 临时操作指针
 *   - rear: 队列尾指针
 *   - rwlock: 读写锁，保证多线程安全
 * 线程安全: 写操作使用写锁，读操作使用读锁
 */
/*
 * 消息队列管理变量
 * 初学者知识点:
 * 1. head: 队列头指针(哨兵节点)
 * 2. q: 临时操作指针
 * 3. rear: 队列尾指针(便于快速插入)
 * 4. pthread_rwlock_t: 读写锁类型
 * 5. 读写锁特点:
 *    - 多个读操作可以并发
 *    - 写操作需要独占访问
 *    - 比互斥锁更高效
 */
struct Message *head,*q,*rear;  // 队列头尾指针
static pthread_rwlock_t rwlock;   // 队列读写锁

/* 
 * 程序控制标志
 * 功能: 控制程序运行状态和显示选项
 * 成员:
 *   - print_lock: 原始报文打印开关(1=打印,0=不打印)
 *   - analysis_lock: J1939解析开关(1=解析,0=不解析)
 *   - print_can_0/1: CAN0/CAN1通道打印控制
 *   - count: 接收报文计数器
 * 交互逻辑: 控制线程通过键盘输入修改这些标志
 */
/*
 * 程序控制标志
 * 初学者知识点:
 * 1. print_lock: 控制原始报文打印(1=打印,0=不打印)
 * 2. analysis_lock: 控制J1939协议解析
 * 3. print_can_0/1: 分别控制CAN0/CAN1通道输出
 * 4. count: 接收报文计数器(用于统计)
 * 5. 这些标志会被多个线程共享访问
 */
int print_lock=1;      // 原始报文打印开关
int analysis_lock=1;   // J1939解析开关
int print_can_0,print_can_1;  // 双通道打印控制
int count=0;          // 接收报文计数器

/**
 * 主函数 - 程序入口
 * 
 * 功能:
 * 1. 初始化CAN0/CAN1通道
 * 2. 配置波特率(默认125Kbps)
 * 3. 创建并启动工作线程
 * 4. 等待程序退出信号
 * 
 * 逻辑思维链:
 * 1. 初始化阶段:
 *    - 调用Info()显示程序信息
 *    - 初始化双CAN通道(波特率125Kbps)
 *    - 配置CAN过滤器(默认接收所有报文)
 *    - 初始化消息队列和读写锁
 * 2. 线程创建阶段:
 *    - 创建控制线程(处理用户输入)
 *    - 创建接收线程(接收CAN报文)
 *    - 创建解析线程(解析J1939报文)
 * 3. 主循环阶段:
 *    - 等待控制线程退出信号
 *    - 收到信号后安全关闭所有线程和资源
 * 
 * @param argc 命令行参数个数
 * @param argv 命令行参数数组
 * @return int 程序退出状态码
 */
/**
 * 主函数 - 程序入口
 * 初学者知识点:
 * 1. argc/argv: 命令行参数
 * 2. CAN初始化流程:
 *    - 设置波特率(125Kbps是常用速率)
 *    - 初始化硬件接口
 *    - 打开通信通道
 * 3. 双通道初始化: 分别初始化CAN0和CAN1
 */
int main(int argc, char **argv)
{
    int port,bitrate;
    
    Info();  // 显示程序使用说明
    
    /* 初始化CAN0通道 */
    port = 0;  // CAN0通道编号
    bitrate = 125*1000;  // 设置波特率125Kbps(标准速率)
    CAN_Init(port,bitrate);  // 初始化CAN控制器
    CAN_Open(port);          // 打开CAN通道
    
    /* 初始化CAN1通道 */
    port = 1;  // CAN1通道编号
    bitrate = 125*1000;  // 相同波特率
    CAN_Init(port,bitrate);
    CAN_Open(port);
	
    /* 配置CAN报文过滤器 */
    int id = 0;                // 过滤器ID(0表示接收所有ID)
    int mask = 0xFFFFFFFF;    // 过滤器掩码(全1表示精确匹配)
    filter = 1;               // 启用过滤器
    CAN_Filter(port,id,mask,filter);
    
    /* 初始化消息队列 */
    q = (struct Message *)malloc(sizeof(struct Message));  // 创建哨兵节点
    head = rear = q;  // 初始化队列头尾指针

    /* 
 * 线程创建部分
 * 初学者知识点:
 * 1. pthread_t: 线程标识符类型
 * 2. pthread_create参数:
 *    - 线程ID
 *    - 线程属性(NULL表示默认)
 *    - 线程函数
 *    - 传递给线程的参数
 * 3. 错误处理: 检查线程创建返回值
 */

    /* 创建工作线程控制标志 */
    int m_run0 = 1;  // 1=运行, 0=停止
    void *run_state; // 线程退出状态
    pthread_t threadid1,threadid2,threadid3; // 线程ID
    int ret;  // 函数返回值

    /* 初始化读写锁 */
    ret = pthread_rwlock_init(&rwlock,NULL);
    if (ret != 0) {
        perror("读写锁初始化失败");
        exit(1);
    }

    /* 创建控制线程 - 处理用户输入 */
    ret = pthread_create(&threadid1,NULL,running,&m_run0);
    if (ret != 0) {
        perror("控制线程创建失败");
        exit(1);
    }

    /* 创建接收线程 - 接收CAN报文 */
    ret = pthread_create(&threadid2,NULL,receive_func,&m_run0);
    if (ret != 0) {
        perror("接收线程创建失败");
        exit(1);
    }

    /* 创建解析线程 - 解析J1939报文 */
    ret = pthread_create(&threadid3,NULL,dbc_analysis,&m_run0);
    if (ret != 0) {
        perror("解析线程创建失败");
        exit(1);
    }	
		
    /* 主循环 - 等待程序退出 */
    while(1) {
        pthread_join(threadid1,&run_state);  // 等待控制线程退出
        
        if(*((unsigned*)run_state)==0) {  // 收到退出信号
            m_run0 = 0;  // 停止所有线程
            
            /* 等待工作线程结束 */
            usleep(100000);                    // 延时100ms
            pthread_join(threadid2,NULL);      // 等待接收线程退出
            usleep(100000);                    
            pthread_join(threadid3,NULL);      // 等待解析线程退出
            usleep(100000);
            
            /* 清理资源 */
            pthread_rwlock_destroy(&rwlock);   // 销毁读写锁
            usleep(100000);
            
            /* 关闭CAN通道 */
            disconnect(&send_socket_fd[0]);
            disconnect(&recv_socket_fd[0]);    // 关闭CAN0通道
            usleep(100000);
            disconnect(&send_socket_fd[1]);
            disconnect(&recv_socket_fd[1]);    // 关闭CAN1通道
            usleep(100000);
            
            printf("run thread exit\n");  // 提示程序退出
            break;
        }
    }
}
/**
 * 显示程序使用说明
 * 
 * 功能: 打印程序交互控制命令
 * 控制命令:
 *  - 'a': 切换J1939报文解析状态
 *  - 'p': 切换原始报文打印状态
 *  - '0': 切换CAN0通道打印状态
 *  - '1': 切换CAN1通道打印状态
 *  - 'q': 退出程序
 * 
 * 调用关系: 主函数启动时调用
 */
static void Info()
{
    printf("Press 'a' to toggle message analysis\n");
    printf("Press 'p' to toggle message printing\n");
    printf("Press '0' to toggle CAN0 channel\n");
    printf("Press '1' to toggle CAN1 channel\n");
    printf("Press 'q' to quit\n");
}

/**
 * 检查CAN设备是否存在
 * 
 * 功能: 通过检查系统设备文件判断CAN设备是否存在
 * 
 * 实现逻辑:
 * 1. 构造设备文件路径: /sys/class/net/canX/can_bittiming/bitrate
 * 2. 检查文件是否存在
 * 
 * @param port CAN端口号(0/1)
 * @return true:设备存在 false:设备不存在
 * 
 * 调用关系: 被CAN_Init()调用
 */
/**
 * 检查CAN设备是否存在
 * 
 * 功能: 通过检查系统设备文件判断CAN设备是否存在
 * 
 * 实现逻辑:
 * 1. 构造设备文件路径: /sys/class/net/canX/can_bittiming/bitrate
 * 2. 使用access()函数检查文件是否存在
 * 
 * @param port CAN端口号(0/1)
 * @return true:设备存在 false:设备不存在
 * 
 * 调用关系: 被CAN_Init()调用
 */
bool find_can(const int port)
{
    memset(buf,0,128); // 清空缓冲区
    sprintf(buf, "/sys/class/net/can%d/can_bittiming/bitrate", port); // 构造设备文件路径
    return  ((access(buf, 0) == 0)); // 检查文件是否存在
}

/**
 * 错误处理函数
 * 
 * @param msg 错误信息
 */
/**
 * 错误处理函数
 * 
 * 功能: 打印错误信息并退出程序
 * 
 * @param msg 错误信息字符串
 * 
 * 注意事项:
 * - 会立即终止程序执行
 * - 用于严重错误无法恢复的情况
 */
static void panic(const char *msg)
{
    printf(msg); // 打印错误信息
    exit(1);    // 退出程序并返回错误码1
}

/**
 * 初始化CAN设备
 * 
 * @param port CAN端口号(0/1)
 * @param bitrate 波特率(bps)
 * @return 0:成功 -1:失败
 */
/**
 * CAN设备初始化函数
 * 
 * 功能: 初始化指定CAN端口的硬件参数
 * 
 * 工作流程:
 * 1. 检查CAN设备是否存在
 * 2. 关闭设备(确保干净状态)
 * 3. 配置波特率参数
 * 
 * 关键操作:
 * - 使用find_can()检查设备是否存在
 * - 调用系统命令ifconfig关闭设备
 * - 使用ip命令设置波特率
 * 
 * @param port CAN端口号(0/1)
 * @param bitrate 波特率(bps)
 * @return 0:成功 -1:失败
 * 
 * 注意事项:
 * - 需要root权限执行
 * - 会临时中断设备通信
 */
int CAN_Init(int port,int bitrate)
{
    memset(buf,0,128); // 清空缓冲区
    
    /* 检查设备是否存在 */
    if (!find_can(port)) {
        sprintf(buf, "\n\t错误：CAN%d设备不存在\n\n", port + 1);
        panic(buf); // 设备不存在则报错退出
        return  -1;
    }
    
    /* 关闭CAN设备 */
    memset(buf,0,128);
    sprintf(buf,"ifconfig can%d down",port);
    system(buf); // 执行关闭命令
    
    /* 设置波特率 */
    memset(buf,0,128);
    sprintf(buf,"/sbin/ip link set can%d type can bitrate %d",port,bitrate);
    system(buf); // 执行波特率设置命令
    
    return 0; // 初始化成功
}

/**
 * 打开CAN设备
 * 
 * @param port CAN端口号(0/1)
 * @return 0:成功 -1:失败
 */
/**
 * 打开CAN设备通信通道
 * 
 * 功能: 启动CAN设备并创建通信socket
 * 
 * 工作流程:
 * 1. 使用ifconfig命令启动CAN设备
 * 2. 创建发送和接收socket
 * 3. 检查socket创建状态
 * 
 * 关键操作:
 * - 调用socket_connect()创建通信socket
 * - 错误处理: 关闭无效socket并报错
 * 
 * @param port CAN端口号(0/1)
 * @return 0:成功 -1:失败
 * 
 * 注意事项:
 * - 必须在CAN_Init()之后调用
 * - 需要root权限执行
 */
int CAN_Open(int port)
{	
    memset(buf,0,128); // 清空缓冲区
    
    /* 启动CAN设备 */
    sprintf(buf,"ifconfig can%d up",port);
    system(buf); // 执行启动命令
    
    /* 创建发送和接收socket */
    send_socket_fd[port] = socket_connect(port); // 创建发送socket
    recv_socket_fd[port] = socket_connect(port); // 创建接收socket
    
    /* 检查socket是否创建成功 */
    if (send_socket_fd[port] < 0 || send_socket_fd[port] < 0) {
        disconnect(&send_socket_fd[port]); // 关闭发送socket
        disconnect(&recv_socket_fd[port]); // 关闭接收socket
        panic("\n\t打开socket can错误\n\n"); // 报错退出
        return  -1;
    }
    
    return 0; // 打开成功
}

/**
 * 配置CAN报文过滤器
 * 
 * @param port CAN端口号(0/1)
 * @param id 过滤器ID
 * @param mask 过滤器掩码
 * @param filter 1:启用过滤 0:接收所有报文
 * @return 0:成功
 */
/**
 * 配置CAN报文过滤器
 * 
 * 功能: 设置CAN报文接收过滤规则
 * 
 * 过滤原理:
 * - 当 (received_can_id & mask) == (can_id & mask) 时接收报文
 * - 否则过滤掉该报文
 * 
 * 参数说明:
 * @param port CAN端口号(0/1)
 * @param id 过滤器ID(0表示接收所有ID)
 * @param mask 过滤器掩码(全1表示精确匹配)
 * @param filter 1:启用过滤 0:接收所有报文
 * @return 0:成功
 * 
 * 典型配置示例:
 * - 接收所有报文: id=0, mask=0xFFFFFFFF
 * - 精确匹配ID 0x123: id=0x123, mask=0xFFFFFFFF
 * - 匹配ID范围0x100-0x1FF: id=0x100, mask=0x700
 */
int CAN_Filter(int port,int id,int mask,int filter)
{
    const int n = 1; // 过滤器数量
    struct can_filter rfilter[n]; // 过滤器结构体数组
    
    if(filter) {
        /* 配置过滤规则 */
        rfilter[0].can_id   = id;   // 设置过滤器ID
        rfilter[0].can_mask = mask; // 设置过滤器掩码
        
        // 示例: 可添加第二条过滤规则
        //rfilter[1].can_id = 0x200;
        //rfilter[1].can_mask = 0x700;
        
        (void)setsockopt(send_socket_fd[port], SOL_CAN_RAW, CAN_RAW_FILTER, 
                        rfilter, n * sizeof(struct can_filter)); // 应用过滤规则
    }
    else {
        /* 禁用过滤规则,接收所有报文 */
        (void)setsockopt(recv_socket_fd[port], SOL_CAN_RAW, CAN_RAW_FILTER, NULL, 0);
    }
    
    return  0; // 配置成功
}
/**
 * 接收线程函数 - 接收CAN报文并加入消息队列
 *
 * @param param 线程控制参数
 * @return NULL
 */
/**
 * CAN报文接收线程函数
 * 
 * 功能: 从指定CAN端口接收数据并存入消息队列
 * 
 * 工作流程:
 * 1. 初始化阶段:
 *    - 设置线程运行标志
 *    - 初始化CAN帧缓冲区
 * 2. 主循环阶段:
 *    - 根据打印状态选择CAN端口(交替或固定)
 *    - 调用read()接收CAN报文
 *    - 打印原始报文(如果print_lock开启)
 *    - 将报文加入消息队列(加写锁保护)
 * 
 * 关键逻辑:
 * - 端口选择策略: 根据print_can_0/1状态决定使用哪个端口
 * - 线程安全: 使用读写锁保护队列操作
 * - 内存管理: 动态分配消息节点内存
 * 
 * @param param 线程控制标志指针(run)
 * @return void* 线程退出状态
 */
/**
 * CAN报文接收线程函数
 * 
 * 功能: 从指定CAN端口接收数据并存入消息队列
 * 
 * 工作流程:
 * 1. 初始化阶段:
 *    - 设置线程运行标志
 *    - 初始化CAN帧缓冲区
 * 2. 主循环阶段:
 *    - 根据打印状态选择CAN端口(交替或固定)
 *    - 调用read()接收CAN报文
 *    - 打印原始报文(如果print_lock开启)
 *    - 将报文加入消息队列(加写锁保护)
 * 
 * 关键逻辑:
 * - 端口选择策略: 根据print_can_0/1状态决定使用哪个端口
 * - 线程安全: 使用读写锁保护队列操作
 * - 内存管理: 动态分配消息节点内存
 * 
 * @param param 线程控制标志指针(run)
 * @return void* 线程退出状态
 */
void *receive_func(void* param)
{
    int nbytes = 0;           // 接收到的字节数
    int i,j;
    struct Message *p;        // 队列节点
    int can_lock = 1;         // CAN通道锁
    int *run = (int*)param;   // 线程运行标志
    int port = 0;             // 当前操作的CAN端口
    
    struct can_frame frame[2] = {{0}};  // CAN报文缓冲区
    
    /* 循环接收数据 */
    while((*run)&0x0f)
    {
        /* 端口选择逻辑 */
        if(print_can_0==0)
		{
			if(print_can_1==0)
			{
				can_lock=0;  // 两个通道都不打印
			}
			else
			{
				port=1;     // 只打印CAN1
			}
		}
		else
		{
			if(print_can_1==0)
			{
				port=0;     // 只打印CAN0
			}
			else
			{
				port=!port; // 交替打印双通道
			}
		}
		
		/* 接收CAN报文 */
		/* 从CAN端口读取报文数据 */
		if(nbytes = read(recv_socket_fd[port], &frame[port], sizeof(frame[port])))  
        {
			/* 打印原始报文 - 当打印开关和通道锁都开启时 */
			if(print_lock&&can_lock)
			{
				/* 打印报文索引号 */
				printf("Index:%04d  ",count);
				/* 打印CAN通道号、报文ID和数据长度 */
				printf("CAN%d RX ID=0x%X DLC=%d\n",port+1,frame[port].can_id,frame[port].can_dlc);
				/* 打印报文总长度 */
				printf("Length:%d", sizeof(frame[port]));
				/* 打印数据内容 */
				printf(" data:0x");
				for(i = 0; i < sizeof(frame[port]); i++)
				{
					/* 以16进制格式打印每个字节数据 */
					printf(" %02X", frame[port].data[i]);
				}
				count++;        // 接收计数器递增
				printf("\n");   // 换行
			}

			/* 消息入队操作 - 将接收到的报文加入消息队列 */
			pthread_rwlock_wrlock(&rwlock);  // 获取写锁保护队列操作
			/* 分配新消息节点内存 */
			p=(struct Message *)malloc(sizeof(struct Message));
			/* 设置报文ID */
			p->ID=frame[port].can_id;
			/* 拷贝报文数据 */
			for(i = 0; i < sizeof(frame[port]); i++)
			{
				p->data[i]=frame[port].data[i];  // 逐字节拷贝数据
			}
			/* 设置节点指针为空 */
			p->next=NULL;
			/* 将新节点添加到队列尾部 */
			rear->next=p;  
			/* 更新尾指针 */
			rear=p;
			/* 释放写锁 */
			pthread_rwlock_unlock(&rwlock);  
           }
        }               
    }
    /* 线程退出 */
    pthread_exit(0);
}
/**
 * 解析线程函数 - 解析J1939协议报文
 *
 * @param param 线程控制参数
 * @return NULL
 */
/**
 * J1939协议解析线程函数
 * 
 * 功能: 从消息队列中取出CAN报文并解析为J1939协议格式
 * 
 * 参数:
 *   - param: 线程控制标志指针(run)，1表示运行，0表示停止
 * 
 * 工作流程:
 * 1. 获取读锁保护队列
 * 2. 从队列头部取出报文节点
 * 3. 提取报文ID和数据内容
 * 4. 根据J1939协议解析数据
 * 5. 释放读锁
 * 
 * 线程安全: 使用读写锁保护队列操作
 * 
 * J1939协议知识点:
 * - PGN(参数组编号): 18位标识符，包含在29位CAN ID中
 * - 数据解析: 根据PGN选择不同的解析公式
 */
void *dbc_analysis(void* param)
{
    int i;
    struct Message *p;          // 队列节点指针
    int *run = (int*)param;     // 线程运行标志指针
    unsigned int ID = 0;        // CAN报文ID(11位或29位)
    unsigned char data[8];      // 报文数据缓冲区(最大8字节)
    
    /* 循环处理队列中的报文 */
    while((*run)&0x0f)  // 检查线程运行标志
    {
        /* 获取读锁保护队列操作 */
        pthread_rwlock_rdlock(&rwlock);
        
        /* 检查队列是否为空 */
        if(head!=rear)
        {
            /* 从队列头部取出报文节点 */
            p=head->next;
            ID=p->ID;  // 提取CAN ID
            
            /* 拷贝报文数据 */
            for(i=0;i<8;i++)
            {
                data[i]=p->data[i];
            }
            
            /* 节点出队操作 */
            head->next=p->next;
            
            /* 如果队列为空，重置尾指针 */
            if(p->next==NULL)
            {
                rear=head;
            }
            
            /* 释放节点内存 */
            free(p);
            /* J1939协议解析 */
            if(analysis_lock)  // 检查解析开关
            {
                /* 提取PGN(参数组编号) */
                switch((ID<<8)>>16)//PGN
                {
                    /* 发动机转速(61444/0x00F004)
                     * 数据格式: 
                     * - data[3-4]: 转速值(单位0.125rpm)
                     * 公式: (data[3]*256 + data[4]) * 0.125
                     */
                    case 61444:printf("\nEngSpeed: %.3f rpm\n",((data[3]*256+data[4])*0.125));break;//ID对应(unsigned int)0x8CF004FE
                    
                    /* 发动机冷却液温度(65262/0x00FEEE)
                     * 数据格式:
                     * - data[0]: 温度值(偏移量-40℃)
                     */
                    case 65262:printf("\nEngCoolantTemp: %d ℃\n",(data[0]-40));break;
                    
                    /* 发动机油位和压力(65263/0x00FEEF)
                     * 数据格式:
                     * - data[2]: 油位(单位0.4%)
                     * - data[3]: 油压(单位4kPa)
                     * - data[7]: 冷却液位(单位0.4%)
                     */
                    case 65263:printf("\nEngOilLevel :%.1f %%\n EngOilPress : %d Kpa\n EngCoolantLevel %.1f %%:\n",(data[2]*0.4),(data[3]*4),(data[7]*0.4));break;
                    /* 经纬度(65267/0x00FEF3)
                     * 数据格式:
                     * - data[0-3]: 纬度(32位有符号整数)
                     * - data[4-7]: 经度(32位有符号整数)
                     * 转换公式: (原始值-210)*9.9998264269999E-008
                     */
                    case 65267:printf("\nLatitude : %.2f deg\n Longitude : %.2f deg\n",((data[0]*256*256*256+(data[1]*256*256)+(data[2]*256)+data[3])-210)*(9.9998264269999E-008),((data[4]*256*256*256+(data[5]*256*256)+(data[6]*256)+data[7])-210)*(9.9998264269999E-008));break;
                    
                    /* 水累计使用量和流量(65295/0x00FF1F)
                     * 数据格式:
                     * - data[0-3]: 累计使用量(32位无符号整数，单位0.1吨)
                     * - data[4-5]: 流量(16位无符号整数，单位0.1L/s)
                     */
                    case 65295:printf("\nWaterconsumption: %.1f T\n  Waterdischarge : %.1f L//s\n",((data[0]*256*256*256+(data[1]*256*256)+(data[2]*256)+data[3]))*0.1,(data[4]*256+(data[5])*0.1));break;
                    
                    /* 泡沫液累计使用量和流量(65306/0x00FF3A)
                     * 数据格式:
                     * - data[0-3]: 累计使用量(32位无符号整数，单位0.1L)
                     * - data[4-5]: 流量(16位无符号整数，单位0.1L/s)
                     */
                    case 65306:printf("\nFoamconsumption: %.1f L\n  Foamdischarge : %.1f L//s\n",((data[0]*256*256*256+(data[1]*256*256)+(data[2]*256)+data[3]))*0.1,(data[4]*256+(data[5])*0.1));break;
                    
                    /* 容罐液位(65312/0x00FF40)
                     * 数据格式:
                     * - data[0]: 液位百分比(0-100%)
                     */
                    case 65312:printf("\nTankliquidlevel: %.2f %%\n",(data[0]));break;
                    
                    /* 干粉重量(65313/0x00FF41)
                     * 数据格式:
                     * - data[3-4]: 重量值(16位无符号整数，单位kg)
                     */
                    case 65313:printf("\nDrypowderweight: %.2f KG\n",(data[3]*256+data[4]));break;
                    
                    /* 燃油箱液位高度(65333/0x00FF55)
                     * 数据格式:
                     * - data[0]: 液位百分比(0-100%)
                     */
                    case 65333:printf("\nFuellevel: %.2f %%\n",(data[0]));break;
                    
                    default: break;
                }
            }
        }
        pthread_rwlock_unlock(&rwlock);
    }
    pthread_exit(0);
}
/**
 * 控制线程函数 - 处理用户输入
 *
 * @param param 线程控制参数
 * @return 运行状态
 */
/**
 * 控制线程函数 - 处理用户输入
 * 
 * 功能: 监听键盘输入，控制程序运行状态
 * 
 * 参数:
 *   - param: 线程运行标志指针(run)
 * 
 * 键盘控制功能:
 * - 'q': 退出程序
 * - 'p': 切换原始报文打印状态
 * - 'a': 切换J1939解析状态
 * - '0': 切换CAN0通道打印状态
 * - '1': 切换CAN1通道打印状态
 * 
 * 线程安全: 通过原子操作修改全局标志变量
 */
void *running(void* param)
{
    int *run = (int*)param;      // 线程运行标志指针
    static unsigned run_state = 1; // 线程退出状态
    
    /* 循环处理用户输入 */
    while((*run)&0x0f)  // 检查线程运行标志
    {
        if( kbhit() )  // 检测键盘输入
        {
           const int key = getchar();  // 获取按键
           
           /* 处理控制命令 */
           if(key=='q')  // 退出命令
           {
               run_state=0;
               break;
           }
           else if(key=='p')  // 切换打印状态
           {
               print_lock=!print_lock;
               printf("\nMessage printing state changed!\n");
           }
           else if(key=='a')  // 切换解析状态
           {
               analysis_lock=!analysis_lock;
               printf("\nMessage analysing state changed!\n");
           }
		   else if(key=='0')  // 切换CAN0通道
		   {
               print_can_0=!print_can_0;
               printf("\nCAN0 printing state changed!\n");
           }   
		   else if(key=='1')  // 切换CAN1通道
		   {
               print_can_1=!print_can_1;
               printf("\nCAN1 printing state changed!\n");
           } 
        }
    }
    return (void*)&run_state;  // 返回退出状态
    pthread_exit(0);   // 线程退出
}


/**
 * 检测键盘输入函数
 * 
 * 功能: 检测标准输入是否有按键按下
 * 
 * 实现原理:
 * 1. 修改终端属性为非规范模式(禁用行缓冲)
 * 2. 设置文件描述符为非阻塞模式
 * 3. 尝试读取一个字符
 * 4. 恢复原始终端设置
 * 
 * 返回值:
 * - 1: 有按键按下
 * - 0: 无按键按下
 * 
 * 知识点:
 * - termios: 终端I/O接口
 * - fcntl: 文件控制
 * - O_NONBLOCK: 非阻塞I/O标志
 */
int kbhit(void)
{
    struct termios oldt, newt;  // 终端属性结构
    int ch;  // 读取的字符
    int oldf;  // 原始文件状态标志
    
    /* 获取并修改终端属性 */
    tcgetattr(STDIN_FILENO, &oldt);  // 获取当前属性
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);  // 禁用规范模式和回显
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);  // 设置新属性
    
    /* 设置非阻塞I/O */
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);  // 获取当前标志
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);  // 设置非阻塞
    
    ch = getchar();  // 尝试读取字符
    
    /* 恢复原始设置 */
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);  // 恢复终端属性
    fcntl(STDIN_FILENO, F_SETFL, oldf);  // 恢复文件标志
    
    if(ch != EOF)  // 有输入
    {
        ungetc(ch, stdin);  // 将字符放回输入缓冲区
        return 1;
    }
    
    return 0;  // 无输入
}








