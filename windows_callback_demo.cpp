#include <iostream>
#include <functional>
#include <windows.h>

// 定义回调函数类型
using TimerCallback = std::function<void()>;

// 定时器封装类
class WinTimer {
public:
    void start(UINT interval, TimerCallback cb) {
        callback_ = cb;
        SetTimer(NULL, 0, interval, timerProc);
    }

private:
    static TimerCallback callback_;

    static VOID CALLBACK timerProc(
        HWND hwnd, UINT msg, UINT_PTR id, DWORD time
    ) {
        if(callback_) {
            callback_();
        }
    }
};

TimerCallback WinTimer::callback_;

int main() {
    WinTimer timer;

    // 注册回调函数
    timer.start(1000, []() {
        SYSTEMTIME st;
        GetLocalTime(&st);
        std::cout << "定时回调: " 
                  << st.wHour << ":" << st.wMinute << ":" << st.wSecond 
                  << std::endl;
    });

    // 消息循环
    MSG msg;
    while(GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return 0;
}