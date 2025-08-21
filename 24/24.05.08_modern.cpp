// 这是一个使用现代C++特性实现的汇编指令模拟器
// 支持的指令集包括：MOV(赋值)、ADD(加法)、SUB(减法)、MUL(乘法)、DIV(除法)、PRINT(打印)
#include <iostream>
#include <string>
#include <vector>
#include <functional>
#include <unordered_map>
#include <stdexcept>
#include <cmath>

// 使用enum class定义指令类型，提供类型安全
enum class InstructionType {
    MOV,    // 赋值指令
    ADD,    // 加法指令
    SUB,    // 减法指令
    MUL,    // 乘法指令
    DIV,    // 除法指令
    PRINT   // 打印指令
};

class AssemblySimulator {
private:
    // 使用vector存储寄存器值，可以动态调整大小
    std::vector<int> registers;
    
    // 使用unordered_map将字符串指令映射到枚举值
    const std::unordered_map<std::string, InstructionType> instructionMap = {
        {"MOV", InstructionType::MOV},
        {"ADD", InstructionType::ADD},
        {"SUB", InstructionType::SUB},
        {"MUL", InstructionType::MUL},
        {"DIV", InstructionType::DIV},
        {"PRINT", InstructionType::PRINT}
    };

    // 获取寄存器编号
    int getRegisterId(const std::string& reg) const {
        if (reg[0] != 'a') {
            throw std::invalid_argument("无效的寄存器名称：寄存器必须以'a'开头");
        }
        try {
            return std::stoi(reg.substr(1));
        } catch (const std::exception& e) {
            throw std::invalid_argument("无效的寄存器编号");
        }
    }

    // 获取操作数的值（可以是寄存器值或立即数）
    int getValue(const std::string& operand) const {
        if (operand[0] == 'a') {
            int id = getRegisterId(operand);
            if (id >= registers.size()) {
                throw std::out_of_range("寄存器编号超出范围");
            }
            return registers[id];
        }
        try {
            return std::stoi(operand);
        } catch (const std::exception& e) {
            throw std::invalid_argument("无效的立即数");
        }
    }

public:
    // 构造函数：初始化32个寄存器，初值为0
    AssemblySimulator() : registers(32, 0) {}

    // 执行单条指令
    void executeInstruction(const std::string& op) {
        try {
            auto it = instructionMap.find(op);
            if (it == instructionMap.end()) {
                throw std::invalid_argument("未知的指令：" + op);
            }

            std::string dstReg;
            std::string src1, src2;

            switch (it->second) {
                case InstructionType::MOV: {
                    std::cin >> dstReg >> src1;
                    int dstId = getRegisterId(dstReg);
                    registers[dstId] = getValue(src1);
                    break;
                }
                case InstructionType::ADD: {
                    std::cin >> dstReg >> src1 >> src2;
                    int dstId = getRegisterId(dstReg);
                    registers[dstId] = getValue(src1) + getValue(src2);
                    break;
                }
                case InstructionType::SUB: {
                    std::cin >> dstReg >> src1 >> src2;
                    int dstId = getRegisterId(dstReg);
                    registers[dstId] = getValue(src1) - getValue(src2);
                    break;
                }
                case InstructionType::MUL: {
                    std::cin >> dstReg >> src1 >> src2;
                    int dstId = getRegisterId(dstReg);
                    registers[dstId] = getValue(src1) * getValue(src2);
                    break;
                }
                case InstructionType::DIV: {
                    std::cin >> dstReg >> src1 >> src2;
                    int dstId = getRegisterId(dstReg);
                    int divisor = getValue(src2);
                    if (divisor == 0) {
                        throw std::runtime_error("除数不能为0");
                    }
                    registers[dstId] = static_cast<int>(std::floor(
                        static_cast<double>(getValue(src1)) / divisor
                    ));
                    break;
                }
                case InstructionType::PRINT: {
                    std::cin >> dstReg;
                    int dstId = getRegisterId(dstReg);
                    std::cout << registers[dstId] << std::endl;
                    break;
                }
            }
        } catch (const std::exception& e) {
            std::cerr << "错误：" << e.what() << std::endl;
        }
    }
};

int main() {
    AssemblySimulator simulator;
    std::string op;

    // 循环读取并执行指令
    while (std::cin >> op) {
        simulator.executeInstruction(op);
    }

    return 0;
}