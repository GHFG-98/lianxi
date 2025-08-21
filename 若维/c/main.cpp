// 包含各个模块的头文件
#include "can.h"    // CAN 总线通信相关
#include "lte.h"    // LTE 模块通信相关
#include "gps.h"    // GPS 模块相关
#include "face.h"   // 人脸识别相关

// 主函数入口
int main(int argc, char **argv)
{
    // 显示帮助信息
    Info(); // from can.h
    // 配置 CAN 总线
    CAN_Configure(); // from can.h
    // 初始化 EC20 LTE 模块
    LTE_Init(); // from lte.h
    // 线程配置与创建
    int m_run0=1; // 线程运行控制标志，1 表示运行，0 表示停止
    void *run_state; // 用于接收线程退出状态
    pthread_t threadid1,threadid2,threadid3,threadid4,threadid5,threadid6,threadid7,threadid8; // 线程 ID
    int ret; // 存储 pthread_create 的返回值

    // 创建运行状态控制线程 (开关线程)
    ret=pthread_create(&threadid1,NULL,running,&m_run0); // running from can.h
    if (ret != 0)
    {
        perror("pthread1 creating failed");
        exit(1);
    }

    // 创建 EC20 AT 指令接收线程
    ret=pthread_create(&threadid5,NULL,LTE_recv,&m_run0); // LTE_recv from lte.h
    if (ret != 0)
    {
        perror("pthread5 creating failed");
        exit(1);
    }
    // 打开 LTE 连接 (连接服务器等操作)
    LTE_Open(); // from lte.h
    // 创建 LTE 数据发送线程
    ret=pthread_create(&threadid7,NULL,LTE_send,&m_run0); // LTE_send from lte.h
    if (ret != 0)
    {
        perror("pthread7 creating failed");
        exit(1);
    }
    // 创建 CAN0 接收线程
    ret=pthread_create(&threadid2,NULL,can0_receive,&m_run0); // can0_receive from can.h
    if (ret != 0)
    {
        perror("pthread2 creating failed");
        exit(1);
    }
    // 创建 CAN1 接收线程
    ret=pthread_create(&threadid3,NULL,can1_receive,&m_run0); // can1_receive from can.h
    if (ret != 0)
    {
        perror("pthread3 creating failed");
        exit(1);
    }
    // 创建 CAN DBC 解析线程
    ret=pthread_create(&threadid4,NULL,dbc_analysis,&m_run0); // dbc_analysis from can.h
    if (ret != 0)
    {
        perror("pthread4 creating failed");
        exit(1);
    }
    // 初始化 GPS 模块
    if(GPS_Init()!=1) // from gps.h
    {
        perror("gps open error");
        exit(1);
    }
    // 创建 GPS 解析线程
    ret=pthread_create(&threadid6,NULL,gps_analysis,&m_run0); // gps_analysis from gps.h
    if (ret != 0)
    {
        perror("pthread6 creating failed");
        exit(1);
    }
    // 初始化摄像头
    if(Camera_Init()!=1) // from face.h
    {
        printf("camera open error");
        exit(1);
    }
    // 创建人脸识别线程
    ret=pthread_create(&threadid8,NULL,face_dectect,&m_run0); // face_dectect from face.h
    if (ret != 0)
    {
        perror("pthread8 creating failed");
        exit(1);
    }

    // 主循环，等待退出信号
    while(1)
    {
        // 等待运行状态控制线程 (threadid1) 结束
        pthread_join(threadid1,&run_state);
        // 检查退出状态，如果为 0，则开始清理和退出
        if(*((unsigned*)run_state)==0)
        {
            usleep(100000);                 	// 延时 100ms，确保其他线程有时间响应停止信号
            m_run0=0;                       // 设置全局停止标志
            CAN_Close(0);                   	// 关闭 CAN0 通道 (from can.h)
            printf("\nCAN0 Close\n");
            CAN_Close(1);                   	// 关闭 CAN1 通道 (from can.h)
            printf("\nCAN1 Close\n");

            // 等待各个线程结束
            pthread_join(threadid2,NULL);   	// 等待 CAN0 接收线程关闭
            printf("\nrun thread2 exit\n");
            usleep(100000);
            pthread_join(threadid3,NULL);   	// 等待 CAN1 接收线程关闭
            printf("\nrun thread3 exit\n");
            usleep(100000);
            pthread_join(threadid4,NULL);   	// 等待 CAN_DBC 解析线程关闭
            printf("\nrun thread4 exit\n");
            usleep(100000);
            LIST_Destory();						// 销毁 CAN 数据队列使用的资源 (如锁) (from can.h)
            pthread_join(threadid6,NULL);		// 等待 GPS 解析线程关闭
            printf("\nrun thread6 exit\n");
            usleep(100000);
            GPS_Close();						// 关闭 GPS 模块 (from gps.h)
            pthread_join(threadid8,NULL);		// 等待人脸识别线程关闭
            printf("\nrun thread8 exit\n");
            usleep(100000);
            pthread_join(threadid7,NULL);		// 等待 LTE 发送线程关闭
            printf("\nrun thread7 exit\n");
            usleep(100000);
            pthread_join(threadid5,NULL);		// 等待 EC20 AT 指令接收线程关闭
            printf("\nrun thread5 exit\n");
            usleep(100000);
            printf("\n");
            LTE_Close();						// 关闭 LTE 模块连接 (from lte.h)

            printf("\nStop\n");					// 打印退出信息
            break;                          // 退出主循环
        }
    }
    return 0; // 程序正常退出
}

// 显示帮助信息函数
void Info() // from can.h
{
    printf("\nPress 'g' to change Message printing state \n"); // 切换 GPS 打印状态?

    printf("\nPress 'p' to change Message printing state \n"); // 切换通用消息打印状态?

    printf("\nPress 'a' to change Message analysing state \n"); // 切换报文解析状态

    printf("\nPress '1' to change CAN0 printing state \n"); // 切换 CAN0 打印状态

    printf("\nPress '2' to change CAN1 printing state \n"); // 切换 CAN1 打印状态

    printf("\nPress 'q' to quit \n\n"); // 退出程序
}
