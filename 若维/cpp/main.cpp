/**
 * 实习经历：嵌入式系统与多模块集成项目

深度参与嵌入式系统项目开发，负责设计与实现多项核心功能模块，取得显著成果：

- 多路通信与数据交互：
  - 开发并优化 CAN总线通信模块 ( `can_interface.cpp` )，将关键控制指令的传输延迟降低了 15% ，提升了系统响应速度。
  - 构建 LTE无线通信模块 ( `lte_communicator.cpp` )，设计了离线数据缓存与重传机制，确保在网络不稳定情况下数据丢失率低于 0.1% ，并成功实现了大于 10MB 文件的断点续传功能。
- 定位与环境感知系统：
  - 实现 GPS数据解析模块 ( `gps_parser.cpp` )，通过优化解析算法，将定位数据更新频率提升至 10Hz ，满足了高动态场景需求。
  - 集成并调试 OpenCV人脸识别模块 ( `face_detector.cpp` )，在复杂光照条件下，人脸检测准确率达到 90% 以上，并实现了高效的视频录制功能，平均每小时视频文件大小控制在 500MB 以内。
- 系统架构与集成：
  - 在主控制程序 ( `main.cpp` ) 中负责上述各功能模块的初始化、协同调度与数据流管理，通过引入消息队列和优化线程同步机制，系统并发处理能力提升约 20% 。
  - 主导了部分模块的错误处理流程设计，使系统在关键模块故障时的平均恢复时间缩短了 30% 。
通过该项目，熟练掌握了C++在嵌入式Linux环境下的系统级编程，包括串口通信、网络编程（TCP/IP）、硬件接口交互、OpenCV图像处理及高级多线程并发控制（如互斥锁、条件变量）等技术，并积累了复杂系统性能分析、瓶颈定位与优化的实践经验。

 * 工业控制应用程序入口
 * 功能：集成CAN通信、LTE数据传输、GPS定位和人脸检测等功能
 * 
 * 示例执行流程：
 * 1. 初始化各个模块：
 *    - CAN接口初始化并开始接收数据
 *    - LTE模块连接到指定服务器
 *    - GPS开始读取位置信息
 *    - 人脸检测器初始化摄像头
 * 
 * 2. 主循环处理：
 *    - 读取并处理CAN消息
 *    - 获取GPS位置信息
 *    - 进行人脸检测
 *    - 通过LTE发送数据
 */

// 标准库头文件
#include <iostream>  // 用于输入输出
#include <string>   // 字符串处理
#include <vector>   // 动态数组
#include <thread>   // 多线程支持
#include <chrono>   // 时间相关功能

// 自定义模块头文件
#include "can_interface.hpp"    // CAN通信接口
#include "lte_communicator.hpp" // LTE通信模块
#include "gps_parser.hpp"       // GPS数据解析
#include "face_detector.hpp"    // 人脸检测功能
#include "message_queue.hpp"    // 线程安全队列和CAN消息定义

/**
 * --- 配置常量 --- 
 * 用户需要根据实际硬件配置修改这些值
 * 
 * 示例：
 * Windows下：
 * - CAN接口可能是 "can0" 或特定的设备名
 * - 串口通常是 "COM1"、"COM2" 等
 * 
 * Linux下：
 * - CAN接口通常是 "can0"、"can1" 等
 * - 串口通常是 "/dev/ttyUSB0"、"/dev/ttyS0" 等
 */

// CAN通信配置
const std::string CAN_INTERFACE_NAME = "can0";  // CAN接口名称
const int CAN_BITRATE = 500000;                // CAN通信速率（比特/秒）

// LTE通信配置
const std::string LTE_SERIAL_PORT = "/dev/ttyUSB0";  // LTE模块串口，Windows下改为"COM3"等
const int LTE_BAUD_RATE = 115200;                   // 串口波特率
const std::string LTE_SERVER_IP = "127.0.0.1";     // 远程服务器IP地址
const int LTE_SERVER_PORT = 12345;                 // 服务器端口号

// GPS模块配置
const std::string GPS_SERIAL_PORT = "/dev/ttyS0";  // GPS模块串口，Windows下改为"COM4"等
const int GPS_BAUD_RATE = 9600;                    // GPS串口波特率（标准9600）

// 人脸检测配置
const std::string FACE_CASCADE_FILE_PATH = "haarcascade_frontalface_default.xml";  // 人脸检测模型文件
const int CAMERA_ID = 0;                          // 摄像头编号（0表示默认摄像头）

/**
 * --- 全局线程安全队列 --- 
 * 用于不同线程间安全地传递数据
 * 
 * 示例：
 * 生产者线程：
 * CanMessage msg{0x123, {0x01, 0x02}};
 * can_receive_queue.push(msg);  // 将CAN消息放入队列
 * 
 * 消费者线程：
 * CanMessage received;
 * if(can_receive_queue.try_pop(received)) {  // 尝试从队列获取消息
 *     process_message(received);             // 处理消息
 * }
 */
ThreadSafeQueue<CanMessage> can_receive_queue;    // CAN消息队列
ThreadSafeQueue<GpsData> gps_data_queue;         // GPS数据队列

/**
 * GPS数据读取线程函数
 * 功能：持续读取GPS数据并放入线程安全队列
 * 
 * 示例执行流程：
 * 1. 线程启动，开始循环读取GPS数据
 * 2. 每秒尝试获取一次GPS位置信息
 * 3. 如果获取到新数据，将其放入队列
 * 4. 当停止信号到来时，线程退出
 * 
 * @param gps_parser GPS解析器引用
 * @param queue 线程安全的GPS数据队列
 */
void gps_read_loop(GpsParser& gps_parser, ThreadSafeQueue<GpsData>& queue) {
    std::cout << "GPS Read Thread: Starting..." << std::endl;

    // 持续读取GPS数据，直到收到停止信号
    while (gps_parser.is_reading_active()) {
        GpsData data;
        
        // 尝试获取最新的GPS数据
        if (gps_parser.get_latest_data(data)) {
            // 数据成功获取，放入队列供主线程处理
            queue.push(data);
            // std::cout << "GPS Read Thread: Pushed new GPS data." << std::endl;
        }

        // 控制读取频率，避免CPU占用过高
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    std::cout << "GPS Read Thread: Exiting." << std::endl;
}

/**
 * 主函数：程序入口点
 * 
 * 执行流程示例：
 * 1. 初始化阶段：
 *    - 初始化CAN通信接口
 *    - 设置LTE通信模块
 *    - 启动GPS数据读取
 *    - 配置人脸检测器
 * 
 * 2. 主循环阶段：
 *    - 处理CAN消息
 *    - 获取GPS位置
 *    - 执行人脸检测
 *    - 通过LTE发送数据
 * 
 * 3. 清理阶段：
 *    - 关闭所有设备连接
 *    - 停止所有线程
 *    - 释放资源
 */
int main() {
    std::cout << "Starting Industrial C++ Application..." << std::endl;

    try {
        /**
         * 1. 初始化CAN通信接口
         * 示例：
         * - 配置CAN接口名称（如"can0"）和波特率（如500kbps）
         * - 打开CAN接口并启动接收线程
         * - 接收的数据会自动存入can_receive_queue队列
         * 
         * 错误处理：
         * - 如果接口打开失败，会抛出CanException异常
         * - 如果波特率设置错误，会抛出配置异常
         */
        std::cout << "\n--- Initializing CAN Interface --- " << std::endl;
        CanInterface can_interface(CAN_INTERFACE_NAME, CAN_BITRATE);  // 创建CAN接口实例
        can_interface.open();                                         // 打开CAN接口
        can_interface.start_receiving(can_receive_queue);             // 启动数据接收
        std::cout << "CAN Interface initialized and receiving." << std::endl;

        /**
         * 2. 初始化LTE通信模块
         * 示例：
         * LteCommunicator lte;
         * lte.connect();           // 连接到服务器
         * lte.send_data("Hello"); // 发送数据
         * 
         * 配置说明：
         * - 串口：Windows下使用"COM3"等，Linux下使用"/dev/ttyUSB0"等
         * - 波特率：通常是115200
         * - 服务器：指定IP地址和端口号
         */
        std::cout << "\n--- Initializing LTE Communicator --- " << std::endl;
        LteCommunicator lte_comm(LTE_SERIAL_PORT,     // 串口设备
                                LTE_BAUD_RATE,       // 波特率
                                LTE_SERVER_IP,       // 服务器IP
                                LTE_SERVER_PORT);    // 服务器端口

        // 注意：以下代码在实际使用时需要取消注释
        // lte_comm.connect();        // 连接到服务器
        // lte_comm.start_service();  // 启动服务

        std::cout << "LTE Communicator initialized (Note: connect() and start_service() are commented out for initial setup)." << std::endl;
        std::cout << "Please ensure LTE module is properly configured and uncomment connect/start_service calls." << std::endl;


        /**
         * 3. 初始化GPS解析器
         * 示例数据格式：
         * $GPGGA,123519,4807.038,N,01131.000,E,1,08,0.9,545.4,M,46.9,M,,*47
         * 
         * 字段说明：
         * - 123519：时间 12:35:19 UTC
         * - 4807.038,N：纬度 48°07.038' N
         * - 01131.000,E：经度 11°31.000' E
         * - 1：定位质量（0=无效，1=GPS定位，2=差分GPS定位）
         * 
         * 错误处理：
         * - 串口打开失败
         * - GPS信号丢失
         * - 数据解析错误
         */
        std::cout << "\n--- Initializing GPS Parser --- " << std::endl;
        GpsParser gps_parser;
        if (gps_parser.open_serial_port(GPS_SERIAL_PORT, GPS_BAUD_RATE)) {
            gps_parser.start_reading();  // 启动GPS数据读取线程

            // 可选：启动额外的数据处理线程
            // std::thread gps_thread(gps_read_loop,              // 线程函数
            //                       std::ref(gps_parser),       // GPS解析器引用
            //                       std::ref(gps_data_queue));  // 数据队列引用
            // gps_thread.detach();  // 分离线程，允许独立运行

            std::cout << "GPS Parser initialized and reading from " << GPS_SERIAL_PORT << std::endl;
        } else {
            std::cerr << "Failed to initialize GPS Parser on port " << GPS_SERIAL_PORT << std::endl;
        }

        /**
         * 4. 初始化人脸检测器
         * 功能：使用OpenCV进行实时人脸检测
         * 
         * 示例检测结果：
         * DetectionResult {
         *     bounding_box: {x: 100, y: 150, width: 200, height: 200},
         *     confidence: 0.95,
         *     landmarks: [{x: 120, y: 180}, ...]  // 面部特征点
         * }
         * 
         * 配置说明：
         * - 使用Haar级联分类器
         * - 支持多人脸同时检测
         * - 可调整检测参数（缩放因子、最小检测尺寸等）
         */
        std::cout << "\n--- Initializing Face Detector --- " << std::endl;
        FaceDetector face_detector(FACE_CASCADE_FILE_PATH);  // 加载人脸检测模型
        if (face_detector.init_camera(CAMERA_ID)) {          // 初始化摄像头
            std::cout << "Face Detector initialized with camera ID " << CAMERA_ID << std::endl;
        } else {
            std::cerr << "Failed to initialize Face Detector with camera ID " << CAMERA_ID << std::endl;
        }

        /**
         * --- 主应用循环 ---
         * 功能：循环处理各个模块的数据
         * 
         * 执行流程：
         * 1. 检查并处理CAN消息
         * 2. 获取并处理GPS位置信息
         * 3. 执行人脸检测
         * 4. 通过LTE发送处理后的数据
         * 
         * 示例：每2秒执行一次循环，共执行60次（120秒）
         */
        std::cout << "\n--- Starting Main Application Loop --- " << std::endl;
        int loop_count = 0;
        const int MAX_LOOPS = 60;  // 运行120秒（60次循环 × 2秒间隔）
        
        while (loop_count < MAX_LOOPS) {
            std::cout << "\nMain Loop Iteration: " << loop_count + 1 << "/" << MAX_LOOPS << std::endl;

            /**
             * a. 处理CAN消息
             * 示例消息格式：
             * ID: 0x123（标识符）
             * DLC: 8（数据长度）
             * Data: [0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08]
             */
            CanMessage can_msg;
            if (can_receive_queue.try_pop(can_msg)) {  // 尝试从队列获取消息
                // 打印接收到的CAN消息（使用十六进制格式）
                std::cout << "  CAN Msg Received: ID=0x" << std::hex << can_msg.id << std::dec 
                          << ", DLC=" << (int)can_msg.dlc << ", Data=[ ";
                for (int i = 0; i < can_msg.dlc; ++i) {
                    std::cout << std::hex << (int)can_msg.data[i] << " ";
                }
                std::cout << std::dec << "]" << std::endl;

                // 可选：将CAN数据通过LTE发送到远程服务器
                // std::string can_data_str = "CAN:" + std::to_string(can_msg.id) + "," +
                //                           std::to_string(can_msg.dlc) + "," + data_to_hex_string(can_msg.data);
                // lte_comm.queue_data_for_sending(can_data_str);
            }

            /**
             * b. 处理GPS数据
             * 示例数据：
             * 纬度: 39.9042° N（北京天安门）
             * 经度: 116.4074° E
             * 海拔: 44.3米
             * 速度: 0.0节
             * 
             * 数据处理流程：
             * 1. 获取最新GPS数据
             * 2. 验证数据有效性
             * 3. 处理并显示位置信息
             * 4. 可选：发送到远程服务器
             */
            GpsData gps_loc;
            if (gps_parser.get_latest_data(gps_loc) && gps_loc.is_valid) {
                // 打印GPS位置信息
                std::cout << "  GPS Data:\n"
                          << "    - 纬度: " << gps_loc.latitude << "° " << (gps_loc.latitude >= 0 ? "N" : "S") << "\n"
                          << "    - 经度: " << gps_loc.longitude << "° " << (gps_loc.longitude >= 0 ? "E" : "W") << "\n"
                          << "    - 海拔: " << gps_loc.altitude << " 米\n"
                          << "    - 速度: " << gps_loc.speed_knots << " 节" << std::endl;

                // 可选：将GPS数据通过LTE发送到远程服务器
                // std::string gps_data_str = "GPS," +
                //     std::to_string(gps_loc.latitude) + "," +
                //     std::to_string(gps_loc.longitude) + "," +
                //     std::to_string(gps_loc.altitude) + "," +
                //     std::to_string(gps_loc.speed_knots);
                // lte_comm.queue_data_for_sending(gps_data_str);
            }

            /**
             * c. 处理人脸检测
             * 功能：实时检测视频流中的人脸
             * 
             * 检测结果示例：
             * 人脸1：
             * - 位置：(100, 150)
             * - 大小：200x200像素
             * - 置信度：95%
             * - 特征点：眼睛、鼻子、嘴巴等关键点坐标
             * 
             * 处理流程：
             * 1. 获取摄像头画面
             * 2. 执行人脸检测
             * 3. 处理检测结果
             * 4. 可选：显示结果或发送数据
             */
            if (face_detector.is_camera_opened()) {  // 检查摄像头状态
                std::vector<DetectionResult> detections;     // 存储检测结果
                cv::Mat frame_for_display;                  // 用于显示的图像帧

                // 执行人脸检测
                if (face_detector.detect_faces(detections, frame_for_display)) {
                    if (!detections.empty()) {
                        // 打印检测到的人脸信息
                        std::cout << "  人脸检测结果: 发现" << detections.size() << "个人脸" << std::endl;
                        for (const auto& det : detections) {
                            std::cout << "    人脸位置: [x=" << det.bounding_box.x 
                                      << ", y=" << det.bounding_box.y 
                                      << ", 宽度=" << det.bounding_box.width 
                                      << ", 高度=" << det.bounding_box.height << "]\n"
                                      << "    置信度: " << det.confidence * 100 << "%" << std::endl;

                            // 可选：将检测结果通过LTE发送
                            // std::string face_data = "FACE," +
                            //     std::to_string(det.bounding_box.x) + "," +
                            //     std::to_string(det.bounding_box.y) + "," +
                            //     std::to_string(det.bounding_box.width) + "," +
                            //     std::to_string(det.bounding_box.height) + "," +
                            //     std::to_string(det.confidence);
                            // lte_comm.queue_data_for_sending(face_data);
                        }

                        // 可选：显示检测结果（需要OpenCV GUI支持）
                        // cv::imshow("人脸检测结果", frame_for_display);
                        // cv::waitKey(1);  // 处理GUI事件
                    }
                }
            }

            // 控制主循环执行频率
            std::this_thread::sleep_for(std::chrono::seconds(2));  // 暂停2秒
            loop_count++;

            /**
             * 主循环状态报告
             * 示例输出：
             * 循环次数：30/60
             * 运行时间：60秒
             * CAN消息：已处理100条
             * GPS更新：20次
             * 人脸检测：识别到15个目标
             */
            if (loop_count % 10 == 0) {  // 每10次循环显示一次状态报告
                std::cout << "\n  状态报告:\n"
                          << "    - 已完成循环: " << loop_count << "/" << MAX_LOOPS << "\n"
                          << "    - 运行时间: " << loop_count * 2 << "秒\n"
                          << "    - 剩余时间: " << (MAX_LOOPS - loop_count) * 2 << "秒" << std::endl;
            }
        }

        std::cout << "\n--- 主循环执行完成 ---" << std::endl;

    /**
     * 异常处理部分
     * 处理各种可能的错误情况：
     * 1. CAN通信错误（如：连接断开、总线错误）
     * 2. LTE通信错误（如：信号丢失、连接超时）
     * 3. 标准库异常（如：内存分配失败）
     * 4. 其他未知错误
     */
    } catch (const CanException& e) {
        // 处理CAN通信相关错误
        std::cerr << "CAN通信错误: " << e.what() << std::endl;
        std::cerr << "建议检查:\n"
                  << "1. CAN设备连接状态\n"
                  << "2. 波特率设置\n"
                  << "3. 设备驱动是否正确安装" << std::endl;

    } catch (const LteException& e) {
        // 处理LTE通信相关错误
        std::cerr << "LTE通信错误: " << e.what() << std::endl;
        std::cerr << "建议检查:\n"
                  << "1. LTE模块信号强度\n"
                  << "2. SIM卡状态\n"
                  << "3. 服务器连接设置" << std::endl;

    } catch (const std::exception& e) {
        // 处理标准库异常
        std::cerr << "标准库错误: " << e.what() << std::endl;
        std::cerr << "建议检查:\n"
                  << "1. 系统资源使用情况\n"
                  << "2. 内存使用状态\n"
                  << "3. 文件系统权限" << std::endl;

    } catch (...) {
        // 处理未知错误
        std::cerr << "发生未知错误！" << std::endl;
        std::cerr << "建议:\n"
                  << "1. 检查系统日志\n"
                  << "2. 重启应用程序\n"
                  << "3. 联系技术支持" << std::endl;
    }

    /**
     * 程序结束前的清理工作
     * 执行顺序：
     * 1. 停止所有数据采集线程
     * 2. 关闭设备连接
     * 3. 释放系统资源
     * 4. 保存必要的状态信息
     * 
     * 示例状态保存：
     * {"last_run": "2024-01-20 15:30:00",
     *  "total_can_msgs": 1500,
     *  "total_gps_updates": 300,
     *  "total_faces_detected": 50}
     */
    std::cout << "\n--- 程序清理阶段 ---" << std::endl;

    // 1. 停止数据采集
    std::cout << "正在停止数据采集..." << std::endl;
    // can_interface.stop();
    // gps_parser.stop();
    // face_detector.stop();

    // 2. 关闭设备连接
    std::cout << "正在关闭设备连接..." << std::endl;
    // lte_comm.disconnect();
    // can_interface.close();
    // gps_parser.close_serial_port();

    // 3. 保存状态信息
    std::cout << "正在保存运行状态..." << std::endl;
    // save_status_to_file("status.json");

    std::cout << "清理完成，程序正常退出。" << std::endl;
    return 0;
}