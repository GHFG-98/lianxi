// 包含 face.h 和 lte.h 头文件
#include "face.h"
#include "lte.h"

// 函数声明 (在 face.h 中已有声明，这里可以省略)
// void detectAndDisplay(Mat frame);

//--------------------------------【全局变量声明】----------------------------------------------
//		描述：声明全局变量
//-------------------------------------------------------------------------------------------------
//注意，需要把"haarcascade_frontalface_alt.xml"和"haarcascade_eye_tree_eyeglasses.xml"这两个文件复制到工程路径下
// 人脸检测级联分类器文件名
String face_cascade_name = "haarcascade_frontalface_alt.xml";
// 眼睛检测级联分类器文件名
String eyes_cascade_name = "haarcascade_eye_tree_eyeglasses.xml";
// 人脸检测级联分类器对象
CascadeClassifier face_cascade;
// 眼睛检测级联分类器对象
CascadeClassifier eyes_cascade;
// 显示窗口名称 (未使用?)
string window_name = "Capture - Face detection";
// 随机数生成器 (未使用?)
RNG rng(12345);
// 视频捕获对象
VideoCapture capture;
// 存储当前帧的 Mat 对象
Mat frame;
// 检测计数器 (未使用?)
int counts = 0;
// 人脸计数器 (未使用?)
int face_count = 0;
// 眼睛计数器 (未使用?)
int eyes_count = 0;
// 人脸识别功能开关 (由 main.cpp 控制，通过 extern 引用)
extern int video_lock;	//面部识别开关

// 摄像头初始化函数
// 加载人脸和眼睛检测的级联分类器，并打开摄像头设备 (设备号 1)
// 返回值: 成功返回 1, 失败返回 -1 (加载分类器失败) 或 0 (打开摄像头失败)
int Camera_Init(void)
{
    //加载级联（cascades）
    printf("\ncascades loading...\n");
    // 加载人脸检测分类器
    if (!face_cascade.load(face_cascade_name)) { printf("--(!)Error loading\n"); return -1; };
    // 加载眼睛检测分类器
    if (!eyes_cascade.load(eyes_cascade_name)) { printf("--(!)Error loading\n"); return -1; };
    //-- 2. 读取视频 (打开摄像头)
    capture.open(1); // 打开设备号为 1 的摄像头
    if (capture.isOpened()) // 检查摄像头是否成功打开
    {
        printf("\nCamera opened!\n");
        return 1; // 成功返回 1
    }
    else
    {
        return 0; // 失败返回 0
    }
}

// 人脸检测线程函数
// 循环捕获摄像头帧，如果 video_lock 开启，则调用 detectAndDisplay 进行人脸检测，并将检测结果帧保存为 catch.jpg
// param: 线程参数 (运行控制标志指针)
void *face_dectect(void* param)
{
    int *run=(int*)param;       //线程启动，退出控制标志指针

    {
        while((*run)&0x0f) // 循环直到退出标志被设置
        {
            capture >> frame; // 从摄像头捕获一帧图像
            //-- 3. 对当前帧使用分类器（Apply the classifier to the frame）
            if (!frame.empty()) // 检查帧是否为空
            {
                if(video_lock) // 检查人脸识别开关是否打开
                {
                    printf("\ndetecting...\n"); // 打印检测中信息
                    detectAndDisplay(frame); // 调用人脸检测函数
                    imwrite("catch.jpg",frame); // 将当前帧 (可能包含检测框) 保存为图片
                }
            }
            else
            {
                printf(" --(!) No captured frame -- Break!"); break; // 如果帧为空，打印错误信息并退出循环
            }
        }
        pthread_exit(0); // 线程退出
    }
}

// 检测并显示人脸函数
// 将输入帧转换为灰度图，进行直方图均衡化，然后使用人脸检测分类器检测人脸
// 根据是否检测到人脸，格式化消息并通过 LTE_VIDEO_List 发送到服务器
// frame: 输入的图像帧 (Mat 对象)
void detectAndDisplay(Mat frame)
{
    std::vector<Rect> faces; // 存储检测到的人脸矩形框
    std::vector<Rect> eyes; // 存储检测到的眼睛矩形框 (未使用)
    Mat frame_gray; // 存储灰度图像
    char Video_send[256]; // LTE 发送缓冲区
    memset(Video_send,0,256);

    // 将彩色帧转换为灰度图
    cvtColor(frame, frame_gray, COLOR_BGR2GRAY);
    // 对灰度图进行直方图均衡化，增强对比度
    equalizeHist(frame_gray, frame_gray);

    //-- 人脸检测
    // 使用 face_cascade 检测人脸
    // 参数: 输入图像, 输出矩形框向量, 缩放因子, 最小邻近矩形数, 标志, 最小检测尺寸
    face_cascade.detectMultiScale(frame_gray, faces, 1.1, 2, 0 | CASCADE_SCALE_IMAGE, Size(30, 30));

//    // (注释掉的代码段：检测眼睛)
//    for (size_t i = 0; i < faces.size(); i++)
//    {
//        Mat faceROI = frame_gray(faces[i]); // 获取人脸区域
//        //-- 在脸中检测眼睛
//        eyes_cascade.detectMultiScale(faceROI, eyes, 1.1, 2, 0 | CASCADE_SCALE_IMAGE, Size(30, 30));
//    }

    //--判断是否检测到
//    // (注释掉的代码段：基于连续帧的检测逻辑)
//    if (counts < 10)
//    {
//        printf("\ncount:%d",counts);
//        if (faces.size() != 0)
//        {
//            face_count++;
//        }
//        if (eyes.size() != 0)
//        {
//            eyes_count++;
//        }
//        counts++;
//    }
//    else
//    {
//        if (face_count >= 3 && eyes_count >=5)
//        {
//            sprintf(Video_send,"\nFace detected:%d/10", face_count);
//        }
//        else
//        {
//            sprintf(Video_send,"\nFace not detected:%d/10", face_count);
//        }
//        LTE_VIDEO_List(Video_send);
//        counts = 0;
//        face_count = 0;
//    }

    // 根据是否检测到人脸，格式化发送消息
    if (faces.size() != 0) // 如果检测到人脸
    {
        sprintf(Video_send,"\nFace detected");
    }
    else // 如果未检测到人脸
    {
        sprintf(Video_send,"\nFace not detected");
    }
    LTE_VIDEO_List(Video_send); // 将消息添加到 LTE 视频数据队列
}
