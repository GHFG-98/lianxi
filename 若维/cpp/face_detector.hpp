#ifndef FACE_DETECTOR_HPP
#define FACE_DETECTOR_HPP

/**
 * @file face_detector.hpp
 * @brief 人脸检测器头文件
 * 
 * 本文件定义了一个基于OpenCV的人脸检测器类FaceDetector，提供了人脸检测、摄像头初始化、
 * 视频录制等功能。使用Haar级联分类器进行人脸检测。
 */

#include <string>  // 字符串操作
#include <vector>  // 向量容器
#include <opencv2/opencv.hpp> // OpenCV主头文件
#include <opencv2/objdetect.hpp> // 用于级联分类器

/**
 * @struct DetectionResult
 * @brief 存储检测结果的结构体
 */
struct DetectionResult {
    cv::Rect bounding_box;    // 检测到的人脸边界框
    double confidence;        // 检测置信度分数(如果检测器提供)
    // 可添加其他相关信息，如特征点、跟踪ID等
};

/**
 * @class FaceDetector
 * @brief 人脸检测器类
 * 
 * 提供人脸检测、摄像头操作和视频录制功能
 */
class FaceDetector {
public:
    /**
     * @brief 构造函数，加载级联分类器
     * @param cascade_file_path 级联分类器模型文件路径
     */
    FaceDetector(const std::string& cascade_file_path);
    
    /**
     * @brief 析构函数
     */
    ~FaceDetector();

    /**
     * @brief 初始化摄像头
     * @param camera_id 摄像头设备ID，默认为0
     * @return 初始化成功返回true，否则返回false
     */
    bool init_camera(int camera_id = 0);

    /**
     * @brief 释放摄像头资源
     */
    void release_camera();

    /**
     * @brief 捕获帧并检测人脸
     * @param detections 存储检测结果的向量
     * @param out_frame 输出帧图像
     * @return 检测成功返回true，否则返回false
     */
    bool detect_faces(std::vector<DetectionResult>& detections, cv::Mat& out_frame);

    /**
     * @brief 检查摄像头是否已打开
     * @return 摄像头已打开返回true，否则返回false
     */
    bool is_camera_opened() const;

private:
    cv::CascadeClassifier face_cascade_;  // 人脸检测级联分类器
    cv::VideoCapture video_capture_;      // 视频捕获对象
    
    // 配置参数(可扩展)
    double scale_factor_ = 1.1;        // 图像缩放比例因子
    int min_neighbors_ = 3;            // 候选矩形保留所需的最小邻居数
    cv::Size min_face_size_ = cv::Size(30, 30); // 最小人脸尺寸，小于此尺寸的对象将被忽略
    // cv::Size max_face_size_; // Maximum possible object size. Objects larger than that are ignored.

    bool camera_initialized_ = false;  // 摄像头初始化标志

    // 视频录制相关成员
    cv::VideoWriter video_writer_;      // 视频写入对象
    std::string output_video_path_;     // 输出视频文件路径
    bool is_recording_ = false;         // 录制状态标志

    /**
     * @brief 生成视频文件名(私有辅助函数)
     * @return 生成的视频文件名
     */
    std::string generate_video_filename() const;

public:
    /**
     * @brief 开始录制视频
     * @param output_dir 输出目录，默认为当前目录
     * @return 录制启动成功返回true，否则返回false
     */
    bool start_recording(const std::string& output_dir = ".");
    
    /**
     * @brief 停止录制视频
     */
    void stop_recording();
    
    /**
     * @brief 检查是否正在录制
     * @return 正在录制返回true，否则返回false
     */
    bool is_recording() const { return is_recording_; }
};

#endif // FACE_DETECTOR_HPP