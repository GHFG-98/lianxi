/**
 * @file face_detector.cpp
 * @brief 人脸检测与视频录制模块实现文件
 *
 * 本文件实现了FaceDetector类，用于人脸检测和视频录制。
 * 主要功能包括：
 * - 使用OpenCV Haar级联分类器进行人脸检测
 * - 初始化和管理摄像头
 * - 实时捕获视频帧并进行人脸检测
 * - 将检测结果（边界框）绘制在视频帧上
 * - 支持将处理后的视频流保存到本地文件（.avi格式）
 * - 自动生成带有时间戳的视频文件名
 *
 * 示例执行过程：
 * 1. 创建检测器：FaceDetector detector("haarcascade_frontalface_default.xml");
 * 2. 初始化摄像头：detector.init_camera(0);
 * 3. 开始录制（可选）：detector.start_recording("output_videos/");
 * 4. 循环检测人脸：detector.detect_faces(detections, frame);
 * 5. 处理并显示结果
 * 6. 停止录制（如果已开始）：detector.stop_recording();
 * 7. 释放摄像头：detector.release_camera();
 *
 * @author [作者姓名，如果需要填写]
 * @date [当前日期，例如 2023-10-28]
 * @version 1.1 // 增加了视频录制功能
 */

#include "face_detector.hpp" // 引入自定义的人脸检测器头文件
#include <iostream> // 引入标准输入输出流库，用于控制台输出
#include <chrono> // 引入时间库，用于处理时间相关的操作，如计算帧率和生成时间戳
#include <iomanip> // 引入格式化输出库，用于控制输出的格式
#include <sstream> // 引入字符串流库，用于方便地构建字符串，如文件名
#include <sys/stat.h> // 引入系统状态头文件，包含文件状态信息和目录操作函数（Linux）
#include <sys/types.h> // 引入系统类型头文件，包含各种系统数据类型（Linux）
#include <fstream> // 引入文件流库，用于文件操作，如检查文件是否存在
#include <mutex> // 引入互斥锁库，用于线程同步，确保在多线程环境下安全访问共享资源

// 构造函数
// 示例执行过程（以加载分类器为例）：
// 1. 传入分类器文件路径："haarcascade_frontalface_default.xml"
// 2. 调用face_cascade_.load()加载分类器
// 3. 检查加载结果，失败则输出错误信息
// 构造函数：初始化人脸检测器
// 参数：cascade_file_path - 分类器模型文件路径(如haarcascade_frontalface_default.xml)
FaceDetector::FaceDetector(const std::string& cascade_file_path) {
    // 加载OpenCV Haar级联分类器
    // 返回值：bool - 加载是否成功
    if (!face_cascade_.load(cascade_file_path)) {
        // 输出错误信息到标准错误流
    // 格式："Error: Could not load face cascade classif (!face_cascade_.load(cascade_file_path)) {
        // 输出错误信息到标准错误流
        // 格式："Error: Could not load face cascade classifier from: [文件路径]"
        std::cerr << "Error: Could not load face cascade classifier from: " << cascade_file_path << std::endl;
        
        // 建议：可以抛出异常以增强错误处理
        // throw std::runtime_error("Failed to load cascade classifier: " + cascade_file_path);
        
        // 注意：当前实现仅输出错误信息，不中断程序执行
    }
    // Initialize recording flag
    is_recording_ = false;
}

// 析构函数
// 示例执行过程（以资源释放为例）：
// 1. 对象销毁时自动调用
// 2. 调用release_camera()释放摄像头资源
// 析构函数：释放资源
// 功能：
// 1. 自动调用release_camera()释放摄像头资源
// 2. 确保所有资源在对象销毁前被正确释放
FaceDetector::~FaceDetector() {
    // 调用release_camera()方法
    // 该方法会检查摄像头状态并安全释放资源
    // Stop recording if active to prevent corrupted files
    if (is_recording_) {
        stop_recording();
    }
    release_camera();
    
    // 注意：
    // - 不需要手动释放face_cascade_，OpenCV会处理
    // - 如果还有其他资源需要释放，应在此添加
}

// 初始化摄像头
// 示例执行过程（以摄像头初始化为例）：
// 1. 检查摄像头是否已打开
// 2. 调用video_capture_.open()打开指定ID的摄像头
// 3. 检查打开结果，失败则输出错误信息
bool FaceDetector::init_camera(int camera_id) { // 函数定义在 face_detector.hpp 中，实现依赖 OpenCV (cv::VideoCapture)
    // 检查摄像头是否已经打开
    if (video_capture_.isOpened()) { // cv::VideoCapture::isOpened() 方法，来自 OpenCV
        std::cout << "Camera already initialized." << std::endl; // std::cout 用于标准输出，来自 <iostream>
        return true; // 返回 true 表示初始化成功
    }
    // 尝试打开指定ID的摄像头
    video_capture_.open(camera_id); // cv::VideoCapture::open() 方法，来自 OpenCV
    // 检查摄像头是否成功打开
    if (!video_capture_.isOpened()) { // cv::VideoCapture::isOpened() 方法，来自 OpenCV
        std::cerr << "Error: Could not open camera with ID: " << camera_id << std::endl; // std::cerr 用于标准错误输出，来自 <iostream>
        camera_initialized_ = false; // 设置摄像头初始化状态为 false
        return false; // 返回 false 表示初始化失败
    }
    camera_initialized_ = true; // 设置摄像头初始化状态为 true
    std::cout << "Camera with ID " << camera_id << " opened successfully." << std::endl; // std::cout 用于标准输出，来自 <iostream>
    return true; // 返回 true 表示初始化成功
}

// Private helper to generate video filenames
// 私有辅助函数，用于生成视频文件名
std::string FaceDetector::generate_video_filename() const { // 函数定义在 face_detector.hpp 中
    // 获取当前系统时间点
    auto now = std::chrono::system_clock::now(); // std::chrono::system_clock::now()，来自 <chrono>
    // 将时间点转换为 time_t 类型
    auto in_time_t = std::chrono::system_clock::to_time_t(now); // std::chrono::system_clock::to_time_t()，来自 <chrono>

    // 用于存储本地时间的结构体
    std::tm bt{}; // std::tm 结构体，来自 <ctime> (通过 <chrono> 或 <iomanip> 间接引入)
    // Using localtime_r for thread-safety on Linux.
    // 在 Linux 上使用 localtime_r 获取线程安全的本地时间
    localtime_r(&in_time_t, &bt); // localtime_r() 函数，来自 <ctime> (POSIX 标准，通常在 <time.h> 或 <ctime> 中)

    // 创建一个字符串流对象
    std::ostringstream oss; // std::ostringstream，来自 <sstream>
    // 将格式化后的时间字符串和文件名后缀写入字符串流
    oss << "video_" << std::put_time(&bt, "%Y%m%d_%H%M%S") << ".avi"; // std::put_time() 用于格式化时间，来自 <iomanip>
    // 返回生成的视频文件名字符串
    return oss.str(); // std::ostringstream::str() 方法，来自 <sstream>
}

// Start video recording
// 开始视频录制
bool FaceDetector::start_recording(const std::string& output_dir) { // 函数定义在 face_detector.hpp 中，实现依赖 OpenCV (cv::VideoWriter) 和系统调用 (mkdir)
    // 检查摄像头是否已初始化并打开
    if (!camera_initialized_ || !video_capture_.isOpened()) { // 检查布尔变量和 cv::VideoCapture::isOpened()
        std::cerr << "Error: Camera not initialized. Cannot start recording." << std::endl; // std::cerr 用于标准错误输出，来自 <iostream>
        return false; // 返回 false 表示无法开始录制
    }
    // 检查是否已经在录制中
    if (is_recording_) { // 检查布尔变量
        std::cout << "Recording is already in progress." << std::endl; // std::cout 用于标准输出，来自 <iostream>
        return true; // 返回 true 表示已经在录制中
    }

    // Create output directory if it doesn't exist (C++11 compatible)
    // 如果输出目录不存在，则创建它 (C++11 兼容方式)
    if (!output_dir.empty()) { // 检查输出目录路径是否为空字符串
        // Check if directory exists
        // 检查目录是否存在 (简单的文件流检查，可能不够健壮)
        std::ifstream dir_check(output_dir); // std::ifstream 用于文件输入流，来自 <fstream>
        // 检查文件流是否正常且不是空文件 (简单的存在性检查)
        bool dir_exists = dir_check.good() && dir_check.peek() != std::ifstream::traits_type::eof(); // std::ifstream::good(), std::ifstream::peek(), std::ifstream::traits_type::eof()，来自 <fstream>
        dir_check.close(); // 关闭文件流

        // A more robust way to check if it's a directory (though still not perfect without OS-specific calls)
        // 检查它是否是目录的更健壮方法 (尽管没有操作系统特定的调用仍然不完美)
        // For simplicity, we'll assume if it exists, it's a directory or we can create it.
        // 为简单起见，我们假设如果它存在，它是一个目录，或者我们可以创建它。
        // A truly robust C++11 solution for checking if a path is a directory is non-trivial.
        // 检查路径是否是目录的真正健壮的 C++11 解决方案并非易事。
        // We will attempt to create it and handle errors.
        // 我们将尝试创建它并处理错误。

        if (!dir_exists) { // 如果目录不存在
            int result = -1; // 初始化结果变量
            // Create directory with read/write/execute permissions for owner (Linux specific)
            // 创建目录，并设置所有者读/写/执行权限 (Linux 特定)
            result = mkdir(output_dir.c_str(), 0755); // mkdir() 函数，来自 <sys/stat.h> (POSIX 标准)
            if (result == 0) { // 如果创建成功
                std::cout << "Created output directory: " << output_dir << std::endl; // std::cout 用于标准输出，来自 <iostream>
            } else { // 如果创建失败
                // Check if it already exists (another process might have created it)
                // 检查它是否已经存在 (可能由另一个进程创建)
                std::ifstream retry_dir_check(output_dir); // std::ifstream 用于文件输入流，来自 <fstream>
                if (!retry_dir_check.good()) { // 如果再次检查目录仍然不存在或有问题
                     retry_dir_check.close(); // 关闭文件流
                     std::cerr << "Error creating directory " << output_dir << ". Error code: " << errno << std::endl; // std::cerr 用于标准错误输出，errno 用于获取错误码，来自 <iostream> 和 <cerrno> (通过 <sys/stat.h> 间接引入)
                     return false; // 返回 false 表示创建目录失败
                }
                retry_dir_check.close(); // 关闭文件流
            }
        }
    }

    // 构建完整的输出视频文件路径
    output_video_path_ = (output_dir.empty() || output_dir == "." ? "" : output_dir + "/") + generate_video_filename(); // 字符串拼接和条件运算符

    // 获取摄像头的帧率
    double fps = video_capture_.get(cv::CAP_PROP_FPS); // cv::VideoCapture::get() 方法，cv::CAP_PROP_FPS 属性，来自 OpenCV
    // 如果获取的帧率无效或小于等于0
    if (fps <= 0) { // FPS might not be available or reliable from all cameras
        fps = 30.0; // Default to 30 FPS if not available
        std::cout << "Warning: Could not get FPS from camera, defaulting to " << fps << std::endl; // std::cout 用于标准输出，来自 <iostream>
    }
    // 获取摄像头的帧尺寸 (宽度和高度)
    cv::Size frame_size(static_cast<int>(video_capture_.get(cv::CAP_PROP_FRAME_WIDTH)), // cv::Size 结构体，cv::CAP_PROP_FRAME_WIDTH 属性，来自 OpenCV
                        static_cast<int>(video_capture_.get(cv::CAP_PROP_FRAME_HEIGHT))); // cv::CAP_PROP_FRAME_HEIGHT 属性，来自 OpenCV

    // 如果获取的帧尺寸无效
    if (frame_size.width == 0 || frame_size.height == 0) { // 检查帧尺寸的宽度和高度
        std::cerr << "Error: Could not get frame size from camera. Cannot start recording." << std::endl; // std::cerr 用于标准错误输出，来自 <iostream>
        return false; // 返回 false 表示无法开始录制
    }

    // Try common codecs. XVID is widely available on Windows. MJPG is also common.
    // 尝试常用的编解码器。XVID 在 Windows 上广泛可用。MJPG 也很常见。
    // On Linux, you might need to install appropriate codecs (e.g., libxvidcore-dev, libavcodec-dev).
    // 在 Linux 上，您可能需要安装适当的编解码器 (例如，libxvidcore-dev, libavcodec-dev)。
    // 定义视频编解码器 FOURCC 码，这里使用 XVID
    int fourcc = cv::VideoWriter::fourcc('X', 'V', 'I', 'D'); // cv::VideoWriter::fourcc() 方法，来自 OpenCV
    // int fourcc = cv::VideoWriter::fourcc('M', 'J', 'P', 'G'); // MJPG codec
    // int fourcc = cv::VideoWriter::fourcc('H', '2', '6', '4'); // H.264, might require GStreamer or FFmpeg backend

    // 初始化视频写入对象
    video_writer_.open(output_video_path_, fourcc, fps, frame_size, true); // cv::VideoWriter::open() 方法，来自 OpenCV

    // 检查视频写入对象是否成功打开
    if (!video_writer_.isOpened()) { // cv::VideoWriter::isOpened() 方法，来自 OpenCV
        std::cerr << "Error: Could not open video writer for path: " << output_video_path_ << std::endl; // std::cerr 用于标准错误输出，来自 <iostream>
        std::cerr << "Please ensure you have the necessary codecs installed (e.g., XVID for .avi)." << std::endl; // std::cerr 用于标准错误输出，来自 <iostream>
        is_recording_ = false; // 设置录制状态为 false
        return false; // 返回 false 表示开始录制失败
    }

    is_recording_ = true; // 设置录制状态为 true
    std::cout << "Started recording to: " << output_video_path_ << std::endl; // std::cout 用于标准输出，来自 <iostream>
    return true; // 返回 true 表示开始录制成功
}

// Stop video recording
// 停止视频录制
void FaceDetector::stop_recording() { // 函数定义在 face_detector.hpp 中，实现依赖 OpenCV (cv::VideoWriter)
    // 检查是否正在录制
    if (!is_recording_) { // 检查布尔变量
        // std::cout << "Not recording, no action taken." << std::endl; // std::cout 用于标准输出，来自 <iostream>
        return; // 如果没有录制，直接返回
    }
    // 如果视频写入对象已打开
    if (video_writer_.isOpened()) { // cv::VideoWriter::isOpened() 方法，来自 OpenCV
        video_writer_.release(); // 释放视频写入对象资源，完成视频文件写入
        std::cout << "Stopped recording. Video saved to: " << output_video_path_ << std::endl; // std::cout 用于标准输出，来自 <iostream>
    }
    is_recording_ = false; // 设置录制状态为 false
    output_video_path_.clear(); // 清空输出视频路径字符串
}

// Returns true if the camera is opened
// 返回摄像头是否已打开的状态
bool FaceDetector::is_camera_opened() const { // 函数定义在 face_detector.hpp 中，实现依赖 OpenCV (cv::VideoCapture)
    // 返回摄像头是否已初始化且视频捕获对象已打开的状态
    return camera_initialized_ && video_capture_.isOpened(); // 检查布尔变量和 cv::VideoCapture::isOpened()
}

// Example main for testing (compile separately or wrap in #ifdef for testing)
/*
int main(int argc, char** argv) {
    std::string cascade_path = "haarcascade_frontalface_default.xml"; // Default path, ensure this file exists
    if (argc > 1) {
        cascade_path = argv[1]; // Allow specifying cascade path via command line
    }

    FaceDetector detector(cascade_path);
    if (!detector.init_camera(0)) { // Try to open the default camera
        return -1;
    }

    cv::namedWindow("Face Detection", cv::WINDOW_AUTOSIZE);
    std::vector<DetectionResult> detected_faces;
    cv::Mat frame_with_detections;

    while (true) {
        if (!detector.detect_faces(detected_faces, frame_with_detections)) {
            std::cerr << "Failed to detect faces or capture frame." << std::endl;
            break;
        }

        // Draw rectangles around detected faces
        for (const auto& detection : detected_faces) {
            cv::rectangle(frame_with_detections,
                          detection.bounding_box,
                          cv::Scalar(0, 255, 0), // Green color
                          2);                     // Thickness
        }

        cv::imshow("Face Detection", frame_with_detections);

        if (cv::waitKey(30) >= 0) { // Exit on any key press (wait 30ms)
            break;
        }
    }

    detector.release_camera();
    cv::destroyAllWindows();
    return 0;
}
*/

// FaceDetector 类的构造函数
FaceDetector::FaceDetector() : camera_index_(0), is_recording_(false) { // 初始化摄像头索引为0，录制状态为false
    // 加载 Haar 级联分类器模型文件
    // cv::CascadeClassifier::load() 函数用于从指定文件加载分类器模型
    if (!face_cascade_.load("haarcascade_frontalface_alt.xml")) { // 尝试加载人脸检测模型文件
        std::cerr << "Error loading face cascade classifier!" << std::endl; // 如果加载失败，输出错误信息到标准错误流
    }
}

// FaceDetector 类的析构函数
FaceDetector::~FaceDetector() { // 析构函数，在对象销毁时自动调用
    release_camera(); // 释放摄像头资源，确保摄像头在使用完毕后被正确关闭
}

// 初始化摄像头
bool FaceDetector::init_camera(int camera_index) { // 初始化摄像头，接受摄像头索引作为参数
    camera_index_ = camera_index; // 设置摄像头索引
    // cv::VideoCapture::open() 函数用于打开指定的摄像头设备
    if (!cap_.open(camera_index_)) { // 尝试打开摄像头
        std::cerr << "Error: Could not open camera " << camera_index_ << std::endl; // 如果打开失败，输出错误信息
        return false; // 返回 false 表示初始化失败
    }
    return true; // 返回 true 表示初始化成功
}

// 释放摄像头资源
void FaceDetector::release_camera() { // 释放摄像头资源
    if (cap_.isOpened()) { // 检查摄像头是否已经打开
        cap_.release(); // cv::VideoCapture::release() 函数用于关闭摄像头并释放资源
    }
}

// 开始视频录制
bool FaceDetector::start_recording(const std::string& output_dir, int fourcc_code, double fps) { // 开始录制视频，接受输出目录、编解码器和帧率作为参数
    if (!cap_.isOpened()) { // 检查摄像头是否已经打开
        std::cerr << "Error: Camera not initialized." << std::endl; // 如果摄像头未初始化，输出错误信息
        return false; // 返回 false 表示录制失败
    }

    // 使用 mkdir 函数创建目录（Linux）
    // mkdir() 函数用于创建新的目录
    // S_IRWXU | S_IRGRP | S_IXGRP | S_IROTH | S_IXOTH 设置目录权限为 0755 (rwxr-xr-x)
    if (mkdir(output_dir.c_str(), S_IRWXU | S_IRGRP | S_IXGRP | S_IROTH | S_IXOTH) != 0) { // 尝试创建输出目录
        // 检查目录是否已经存在
        std::ifstream dir_check(output_dir); // 创建文件流对象检查目录是否存在
        if (!dir_check.good()) { // 如果目录不存在且创建失败
            std::cerr << "Error creating output directory: " << output_dir << std::endl; // 输出错误信息
            return false; // 返回 false 表示录制失败
        }
    }

    // 生成带时间戳的视频文件名
    std::string video_filename = output_dir + "/" + generate_video_filename(); // 生成完整的视频文件路径和名称

    // 获取视频帧的宽度和高度
    int frame_width = static_cast<int>(cap_.get(cv::CAP_PROP_FRAME_WIDTH)); // cv::VideoCapture::get() 函数用于获取视频属性，这里获取帧宽度
    int frame_height = static_cast<int>(cap_.get(cv::CAP_PROP_FRAME_HEIGHT)); // 获取帧高度

    // 初始化 cv::VideoWriter 对象用于视频写入
    // cv::VideoWriter::open() 函数用于初始化视频写入器
    if (!video_writer_.open(video_filename, fourcc_code, fps, cv::Size(frame_width, frame_height))) { // 尝试打开视频写入器
        std::cerr << "Error: Could not open the output video file for write." << std::endl; // 如果打开失败，输出错误信息
        return false; // 返回 false 表示录制失败
    }

    is_recording_ = true; // 设置录制状态为 true
    std::cout << "Recording started: " << video_filename << std::endl; // 输出录制开始信息和文件名
    return true; // 返回 true 表示录制成功
}

// 停止视频录制
void FaceDetector::stop_recording() { // 停止视频录制
    if (is_recording_) { // 检查是否正在录制
        video_writer_.release(); // cv::VideoWriter::release() 函数用于关闭视频写入器并释放资源
        is_recording_ = false; // 设置录制状态为 false
        std::cout << "Recording stopped." << std::endl; // 输出录制停止信息
    }
}

// 生成带时间戳的视频文件名
std::string FaceDetector::generate_video_filename() { // 生成视频文件名
    // 获取当前时间
    auto now = std::chrono::system_clock::now(); // 获取当前系统时间点
    auto in_time_t = std::chrono::system_clock::to_time_t(now); // 将时间点转换为 time_t 类型

    // 使用线程安全的 localtime_r 获取本地时间（Linux）
    struct tm tm_buf; // 定义 tm 结构体用于存储时间信息
    localtime_r(&in_time_t, &tm_buf); // 将 time_t 转换为本地时间结构体，线程安全版本

    // 格式化时间为字符串
    std::stringstream ss; // 创建字符串流对象
    // std::put_time() 函数用于格式化时间结构体为字符串
    ss << std::put_time(&tm_buf, "%Y%m%d_%H%M%S"); // 将时间格式化为 YYYYMMDD_HHMMSS 格式并写入字符串流

    return "video_" + ss.str() + ".avi"; // 返回生成的视频文件名，格式为 video_YYYYMMDD_HHMMSS.avi
}

// 检测人脸并处理帧
bool FaceDetector::process_frame() { // 处理视频帧
    cv::Mat frame; // 定义 Mat 对象用于存储视频帧
    // cv::VideoCapture::read() 函数用于读取下一帧视频
    if (!cap_.read(frame)) { // 从摄像头读取一帧
        std::cerr << "Error: Could not read frame." << std::endl; // 如果读取失败，输出错误信息
        return false; // 返回 false 表示处理失败
    }

    if (frame.empty()) { // 检查读取的帧是否为空
        std::cerr << "Error: Blank frame grabbed." << std::endl; // 如果帧为空，输出错误信息
        return false; // 返回 false 表示处理失败
    }

    cv::Mat frame_gray; // 定义 Mat 对象用于存储灰度图像
    // cv::cvtColor() 函数用于颜色空间转换，这里将彩色帧转换为灰度图
    cv::cvtColor(frame, frame_gray, cv::COLOR_BGR2GRAY); // 将彩色帧转换为灰度图
    // cv::equalizeHist() 函数用于直方图均衡化，增强图像对比度
    cv::equalizeHist(frame_gray, frame_gray); // 对灰度图进行直方图均衡化

    std::vector<cv::Rect> faces; // 定义 Rect 向量用于存储检测到的人脸区域
    // cv::CascadeClassifier::detectMultiScale() 函数用于在图像中检测不同大小的对象（人脸）
    face_cascade_.detectMultiScale(frame_gray, faces, 1.1, 2, 0 | cv::CASCADE_SCALE_IMAGE, cv::Size(30, 30)); // 在灰度图上检测人脸

    // 在检测到的人脸周围绘制矩形框
    for (const auto& face : faces) { // 遍历检测到的每个人脸区域
        // cv::Point() 构造函数用于创建点对象
        // cv::Scalar() 构造函数用于创建颜色对象
        // cv::rectangle() 函数用于在图像上绘制矩形
        cv::rectangle(frame, cv::Point(face.x, face.y), cv::Point(face.x + face.width, face.y + face.height), cv::Scalar(0, 255, 0), 2); // 在原始彩色帧上绘制绿色矩形框标记人脸
    }

    // 如果正在录制，将当前帧写入视频文件
    if (is_recording_ && video_writer_.isOpened()) { // 检查是否正在录制且视频写入器已打开
        video_writer_.write(frame); // cv::VideoWriter::write() 函数用于将帧写入视频文件
    }

    // 显示处理后的帧
    // cv::imshow() 函数用于在窗口中显示图像
    cv::imshow("Face Detection", frame); // 在名为 "Face Detection" 的窗口中显示处理后的帧

    // 处理键盘输入
    // cv::waitKey() 函数用于等待按键事件，参数为等待时间（毫秒），0 表示无限等待
    char key = static_cast<char>(cv::waitKey(1)); // 等待 1 毫秒获取键盘输入
    if (key == 'q' || key == 27) { // 如果按下 'q' 键或 ESC 键 (ASCII 27)
        return false; // 返回 false 表示退出处理循环
    }

    return true; // 返回 true 表示继续处理下一帧
}

// 获取录制状态
bool FaceDetector::is_recording() const { // 获取当前录制状态
    return is_recording_; // 返回 is_recording_ 成员变量的值
}

// 获取摄像头是否打开的状态
bool FaceDetector::is_camera_open() const { // 获取摄像头是否打开的状态
    return cap_.isOpened(); // 返回 cap_.isOpened() 的结果
}

// 获取视频写入器是否打开的状态
bool FaceDetector::is_video_writer_open() const { // 获取视频写入器是否打开的状态
    return video_writer_.isOpened(); // 返回 video_writer_.isOpened() 的结果
}

// 获取摄像头捕获对象
cv::VideoCapture& FaceDetector::get_camera_capture() { // 获取摄像头捕获对象引用
    return cap_; // 返回 cap_ 成员变量的引用
}

// 获取视频写入对象
cv::VideoWriter& FaceDetector::get_video_writer() { // 获取视频写入对象引用
    return video_writer_; // 返回 video_writer_ 成员变量的引用
}

// 获取人脸级联分类器对象
cv::CascadeClassifier& FaceDetector::get_face_cascade() { // 获取人脸级联分类器对象引用
    return face_cascade_; // 返回 face_cascade_ 成员变量的引用
}

// 获取摄像头索引
int FaceDetector::get_camera_index() const { // 获取摄像头索引
    return camera_index_; // 返回 camera_index_ 成员变量的值
}

// 获取视频录制状态的互斥锁
std::mutex& FaceDetector::get_recording_mutex() { // 获取录制状态的互斥锁引用
    return recording_mutex_; // 返回 recording_mutex_ 成员变量的引用
}