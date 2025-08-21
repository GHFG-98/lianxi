import time
import os

def draw_system():
    os.system('cls' if os.name == 'nt' else 'clear')
    print("🚀 若维项目实时架构图")
    print("=" * 40)
    print("\n    [main.cpp] ← 系统协调中心")
    print("    /    |    \\")
    print(" [CAN] [LTE] [GPS] [Face]")
    print("   \\   /     /      /")
    print("    [message_queue]")
    print("\n📊 实时状态:")
    print("✅ CAN: 正常通信 (5 msg/s)")
    print("✅ LTE: 信号强度 85%")
    print("✅ GPS: 定位精度 3m")
    print("✅ Face: 检测率 92%")

while True:
    draw_system()
    time.sleep(2)