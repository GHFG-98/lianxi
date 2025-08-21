// 这是一个简单的汇编指令模拟器，支持基本的算术运算和寄存器操作
// 支持的指令集包括：MOV(赋值)、ADD(加法)、SUB(减法)、MUL(乘法)、DIV(除法)、PRINT(打印)
#include <iostream>
#include <cstring>
#include <cmath>

using namespace std;

// 获取寄存器或立即数的ID
// 参数dstSrc: 字符串形式的寄存器编号或立即数，例如"a1"表示寄存器1，"123"表示立即数123
// 返回值: 整数形式的寄存器编号或立即数
int getIds(string dstSrc) {
    // 从字符串的第二个字符开始转换为整数（跳过寄存器标识符'a'）
    return stoi(dstSrc.substr(1));
}

// 从源操作数获取实际值
// 参数src: 源操作数字符串，可以是寄存器(如"a1")或立即数(如"123")
// 参数dst[]: 寄存器数组，存储所有寄存器的当前值
// 返回值: 源操作数的实际值
int getValueFromSrcStr(string src, int dst[]) {
    // 如果源操作数是寄存器（以'a'开头）
    if (src[0] == 'a') {
        // 返回对应寄存器中存储的值
        return dst[getIds(src)];
    }
    // 如果源操作数是立即数，直接将字符串转换为整数返回
    return stoi(src);
}

// 寄存器数组，用于存储所有寄存器的值
// 支持最多32个寄存器，编号从0到31
int dst[32];

int main() {
    string op; // 用于存储当前指令的操作码
    // 初始化所有寄存器的值为0
    memset(dst, 0, sizeof(dst));

    // 循环读取并执行指令，直到输入结束
    while (cin >> op) {
        if (op == "MOV") {
            // MOV指令：将值复制到目标寄存器
            // 格式：MOV 目标寄存器 源操作数
            string dstStr, src;
            cin >> dstStr >> src;
            // 将源操作数的值存储到目标寄存器
            dst[getIds(dstStr)] = getValueFromSrcStr(src, dst);
        } else if (op == "ADD") {
            // ADD指令：将两个操作数相加，结果存入目标寄存器
            // 格式：ADD 目标寄存器 源操作数1 源操作数2
            string dstStr, src0, src1;
            cin >> dstStr >> src0 >> src1;
            // 计算两个源操作数的和，存入目标寄存器
            dst[getIds(dstStr)] = getValueFromSrcStr(src0, dst) + getValueFromSrcStr(src1, dst);
        } else if (op == "SUB") {
            // SUB指令：将两个操作数相减，结果存入目标寄存器
            // 格式：SUB 目标寄存器 源操作数1 源操作数2
            string dstStr, src0, src1;
            cin >> dstStr >> src0 >> src1;
            // 计算源操作数1减去源操作数2的差，存入目标寄存器
            dst[getIds(dstStr)] = getValueFromSrcStr(src0, dst) - getValueFromSrcStr(src1, dst);
        } else if (op == "MUL") {
            // MUL指令：将两个操作数相乘，结果存入目标寄存器
            // 格式：MUL 目标寄存器 源操作数1 源操作数2
            string dstStr, src0, src1;
            cin >> dstStr >> src0 >> src1;
            // 计算两个源操作数的积，存入目标寄存器
            dst[getIds(dstStr)] = getValueFromSrcStr(src0, dst) * getValueFromSrcStr(src1, dst);
        } else if (op == "DIV") {
            // DIV指令：将两个操作数相除（向下取整），结果存入目标寄存器
            // 格式：DIV 目标寄存器 源操作数1 源操作数2
            string dstStr, src0, src1;
            cin >> dstStr >> src0 >> src1;
            // 计算源操作数1除以源操作数2的商（向下取整），存入目标寄存器
            dst[getIds(dstStr)] = (int)floor((double)getValueFromSrcStr(src0, dst) / getValueFromSrcStr(src1, dst));
        } else {
            // PRINT指令：打印指定寄存器的值
            // 格式：PRINT 目标寄存器
            string dstStr;
            cin >> dstStr;
            // 输出目标寄存器中存储的值
            cout << dst[getIds(dstStr)] << endl;
        }
    }

    return 0;
}

