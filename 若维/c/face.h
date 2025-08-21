#ifndef FACE_H
#define FACE_H

// 包含 OpenCV 对象检测、图形用户界面和图像处理模块的头文件
#include "opencv2/objdetect/objdetect.hpp"
#include "opencv2/highgui/highgui.hpp"
#include "opencv2/imgproc/imgproc.hpp"
// 包含标准输入输出头文件
#include <stdio.h>

// 使用 std 和 cv 命名空间
using namespace std;
using namespace cv;

// 函数声明

// 初始化摄像头函数
// 返回值: 成功返回 1, 失败返回 0 或 -1 (根据实现)
int Camera_Init(void);

// 人脸检测线程函数
// param: 线程参数 (通常是运行控制标志)
void *face_dectect(void* param);

// 检测并显示人脸函数 (在给定帧中)
// frame: 输入的图像帧 (Mat 对象)
void detectAndDisplay(Mat frame);

#endif // FACE_H
