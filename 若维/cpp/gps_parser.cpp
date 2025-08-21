/**
 * GPS解析器实现文件
 * 功能：解析来自GPS模块的NMEA数据，支持以下数据格式：
 * 1. GPRMC (推荐定位信息)：
 *    $GPRMC,123519,A,4807.038,N,01131.000,E,022.4,084.4,230394,003.1,W*6A
 *    - 123519：UTC时间 12:35:19
 *    - A：定位有效
 *    - 4807.038,N：纬度 48°07.038' N
 *    - 01131.000,E：经度 11°31.000' E
 *    - 022.4：速度（节）
 *    - 084.4：航向（度）
 *    - 230394：日期 23/03/94
 * 
 * 2. GPGGA (全球定位系统定位数据)：
 *    $GPGGA,123519,4807.038,N,01131.000,E,1,08,0.9,545.4,M,46.9,M,,*47
 *    - 1：定位质量（0=无效，1=GPS，2=DGPS）
 *    - 08：使用卫星数量
 *    - 0.9：水平精度因子
 *    - 545.4,M：海拔高度（米）
 */

#include "gps_parser.hpp"
#include <iostream>  // 用于标准输入输出
#include <sstream>  // 用于字符串流处理
#include <vector>   // 用于存储解析后的数据字段
#include <iomanip>  // 用于格式化输出

// Linux系统所需的头文件
#include <fcntl.h>   // 包含文件控制定义，如O_RDWR
#include <termios.h> // 包含POSIX终端控制定义
#include <unistd.h>  // 提供write()、read()、close()
#include <errno.h>   // 用于错误处理
#include <string.h>  // 用于strerror

/**
 * GPS解析器构造函数
 * 功能：初始化GPS解析器对象
 * 示例：
 * ```cpp
 * GpsParser parser;  // 创建GPS解析器实例
 * ```
 */
GpsParser::GpsParser() {
    // 初始化成员变量
    serial_fd_ = -1;         // 初始化文件描述符为无效值
    reading_active_ = false;  // 初始化读取状态为非活动
}

/**
 * GPS解析器析构函数
 * 功能：清理资源，确保正确关闭串口和停止数据读取
 * 执行顺序：
 * 1. 停止GPS数据读取
 * 2. 关闭串口连接
 */
GpsParser::~GpsParser() {
    stop_reading();      // 停止GPS数据读取
    close_serial_port(); // 关闭串口连接
}

/**
 * 打开并配置GPS模块的串口通信
 * 
 * @param port_name 串口设备名称，例如："/dev/ttyUSB0"或"/dev/ttyACM0"
 * @param baud_rate 波特率，常用值：4800、9600、38400、115200
 * 
 * 示例：
 * ```cpp
 * GpsParser parser;
 * if (parser.open_serial_port("/dev/ttyUSB0", 9600)) {
 *     std::cout << "GPS串口打开成功" << std::endl;
 * }
 * ```
 * 
 * 串口配置说明：
 * - 数据位：8位
 * - 停止位：1位
 * - 校验位：无
 * - 流控制：无
 */
bool GpsParser::open_serial_port(const std::string& port_name, int baud_rate) {
    // 以读写方式打开串口设备
    // O_RDWR: 读写模式
    // O_NOCTTY: 不将设备分配为控制终端
    // O_SYNC: 同步I/O
    serial_fd_ = open(port_name.c_str(), O_RDWR | O_NOCTTY | O_SYNC);
    if (serial_fd_ < 0) {
        std::cerr << "打开串口" << port_name << "失败: " << strerror(errno) << std::endl;
        return false;
    }

    // 获取并配置串口参数
    struct termios tty;
    if (tcgetattr(serial_fd_, &tty) != 0) {
        std::cerr << "获取串口属性失败: " << strerror(errno) << std::endl;
        close(serial_fd_);
        serial_fd_ = -1;
        return false;
    }

    // 设置输入和输出波特率
    cfsetospeed(&tty, baud_rate); // 设置输出波特率
    cfsetispeed(&tty, baud_rate); // 设置输入波特率

    // 配置串口参数
    tty.c_cflag = (tty.c_cflag & ~CSIZE) | CS8;     // 8位数据位
    tty.c_iflag &= ~IGNBRK;                         // 禁用中断处理
    tty.c_lflag = 0;                                // 禁用规范模式（原始模式）
    tty.c_oflag = 0;                                // 禁用输出处理
    
    // 配置读取参数
    tty.c_cc[VMIN]  = 0;    // 非阻塞读取
    tty.c_cc[VTIME] = 5;    // 0.5秒读取超时

    // 禁用软件流控
    tty.c_iflag &= ~(IXON | IXOFF | IXANY);

    // 配置控制标志
    tty.c_cflag |= (CLOCAL | CREAD);    // 启用接收器并忽略调制解调器状态线
    tty.c_cflag &= ~(PARENB | PARODD);  // 禁用奇偶校验
    tty.c_cflag &= ~CSTOPB;             // 1个停止位
    tty.c_cflag &= ~CRTSCTS;            // 禁用硬件流控

    // 应用新的串口配置
    if (tcsetattr(serial_fd_, TCSANOW, &tty) != 0) {
        std::cerr << "设置串口属性失败: " << strerror(errno) << std::endl;
        close(serial_fd_);
        serial_fd_ = -1;
        return false;
    }

    std::cout << "串口" << port_name << "已成功打开，波特率：" << baud_rate << std::endl;
    return true;
}

/**
 * 关闭串口连接
 * 功能：安全地关闭串口设备，释放系统资源
 * 
 * 示例：
 * ```cpp
 * GpsParser parser;
 * parser.open_serial_port("/dev/ttyUSB0", 9600);
 * // ... 使用串口 ...
 * parser.close_serial_port(); // 完成后关闭串口
 * ```
 */
void GpsParser::close_serial_port() {
    if (serial_fd_ != -1) {
        close(serial_fd_);        // 关闭文件描述符
        serial_fd_ = -1;          // 重置文件描述符
        std::cout << "串口已关闭" << std::endl;
    }
}

/**
 * 启动GPS数据读取
 * 功能：开始从串口读取NMEA数据并进行解析
 * 
 * 示例执行流程：
 * 1. 初始化缓冲区
 * 2. 启动读取循环
 * 3. 处理接收到的数据
 * 
 * 示例数据：
 * ```
 * $GPRMC,123519,A,4807.038,N,01131.000,E,022.4,084.4,230394,003.1,W*6A
 * $GPGGA,123519,4807.038,N,01131.000,E,1,08,0.9,545.4,M,46.9,M,,*47
 * ```
 */
void GpsParser::start_reading() {
    reading_active_ = true;
    std::cout << "开始读取GPS数据..." << std::endl;

    // 实际实现应该在单独的线程中运行以下代码：
    /*
    char buffer[256];                // 读取缓冲区
    std::string line_buffer;         // 行缓冲区，用于累积数据直到收到完整的NMEA语句
    
    while (reading_active_) {
        if (serial_fd_ != -1) {
            // 从串口读取数据
            ssize_t length = read(serial_fd_, buffer, sizeof(buffer) - 1);
            
            if (length > 0) {
                // 处理接收到的数据
                buffer[length] = '\0';
                line_buffer += buffer;
                
                // 查找完整的NMEA语句（以\r\n结尾）
                size_t pos;
                while ((pos = line_buffer.find("\r\n")) != std::string::npos) {
                    // 提取一条完整的NMEA语句
                    std::string nmea_sentence = line_buffer.substr(0, pos);
                    // 解析NMEA语句
                    parse_nmea_sentence(nmea_sentence);
                    // 从缓冲区中移除已处理的语句
                    line_buffer.erase(0, pos + 2);
                }
            } else if (length < 0 && errno != EAGAIN && errno != EWOULDBLOCK) {
                // 处理读取错误
                std::cerr << "读取GPS数据错误: " << strerror(errno) << std::endl;
                reading_active_ = false;
                break;
            }
        }
        // 添加小延时以避免CPU占用过高
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    */
}

/**
 * 停止GPS数据读取
 * 功能：安全地停止数据读取线程
 * 
 * 执行步骤：
 * 1. 设置停止标志
 * 2. 等待读取线程结束
 * 3. 清理资源
 */
void GpsParser::stop_reading() {
    reading_active_ = false;    // 设置停止标志
    
    // 等待读取线程结束（实际实现时取消注释）
    // if (read_thread_.joinable()) {
    //     read_thread_.join();
    // }
    
    std::cout << "GPS数据读取已停止" << std::endl;
}

/**
 * 解析单条NMEA语句
 * 功能：解析GPS模块输出的NMEA格式数据
 * 
 * 示例执行流程：
 * 1. 验证语句格式：
 *    输入："$GPRMC,123519,A,4807.038,N,01131.000,E,022.4,084.4,230394,003.1,W*6A"
 *    检查：以'$'开头，包含校验和'*6A'
 * 
 * 2. 提取数据部分：
 *    结果："GPRMC,123519,A,4807.038,N,01131.000,E,022.4,084.4,230394,003.1,W"
 * 
 * 3. 分割字段：
 *    ["GPRMC", "123519", "A", "4807.038", "N", "01131.000", "E", ...]
 * 
 * 4. 根据语句类型调用相应的解析函数
 * 
 * @param sentence NMEA格式的GPS数据语句
 * @return 解析是否成功
 */
bool GpsParser::parse_nmea_sentence(const std::string& sentence) {
    // 检查语句是否为空或不是以'$'开头
    if (sentence.empty() || sentence[0] != '$') {
        return false;
    }

    // 验证校验和
    if (!validate_checksum(sentence)) {
        std::cerr << "NMEA语句校验和无效: " << sentence << std::endl;
        return false;
    }

    // 提取数据部分（去除'$'和校验和）
    std::string data_part = sentence.substr(1, sentence.find_last_of('*') - 1);
    
    // 分割字段
    std::stringstream ss(data_part);
    std::string segment;
    std::vector<std::string> fields;
    while(std::getline(ss, segment, ',')) {
       fields.push_back(segment);
    }

    if (fields.empty()) {
        return false;
    }

    // 多线程安全处理（实际实现时取消注释）
    // std::lock_guard<std::mutex> lock(data_mutex_); 

    // 根据语句类型选择解析方法
    bool parsed_successfully = false;
    if (fields[0] == "GPRMC" || fields[0] == "GNRMC") {
        // RMC：推荐定位信息
        parsed_successfully = parse_gprmc(fields);
    } else if (fields[0] == "GPGGA" || fields[0] == "GNGGA") {
        // GGA：全球定位系统定位数据
        parsed_successfully = parse_gpgga(fields);
    }
    
    // 更新时间戳
    if (parsed_successfully) {
        latest_gps_data_.timestamp = std::chrono::system_clock::now();
    }
    return parsed_successfully;
}

/**
 * 获取最新的GPS数据
 * 功能：返回最近一次成功解析的GPS数据
 * 
 * 示例：
 * ```cpp
 * GpsParser parser;
 * // ... 初始化和数据读取 ...
 * GpsData data = parser.get_latest_data();
 * std::cout << "纬度: " << data.latitude << "°" 
 *           << (data.ns_indicator == 'N' ? "北" : "南") << std::endl;
 * ```
 */
GpsData GpsParser::get_latest_data() const {
    // 多线程安全处理（实际实现时取消注释）
    // std::lock_guard<std::mutex> lock(data_mutex_); 
    return latest_gps_data_;
}

/**
 * 验证NMEA语句的校验和
 * 功能：计算并验证NMEA语句的校验和是否正确
 * 
 * 校验和计算过程：
 * 1. 提取'$'和'*'之间的所有字符
 * 2. 对所有字符进行异或运算
 * 3. 将结果与语句中的校验和比较
 * 
 * 示例：
 * 语句："$GPRMC,123519,A,4807.038,N,01131.000,E,022.4,084.4,230394,003.1,W*6A"
 * 校验和计算：
 * 1. 提取："GPRMC,123519,A,4807.038,N,01131.000,E,022.4,084.4,230394,003.1,W"
 * 2. 异或运算：0x6A
 * 3. 比较：0x6A == 0x6A（有效）
 */
bool GpsParser::validate_checksum(const std::string& sentence) const {
    // 查找校验和分隔符'*'
    size_t star_pos = sentence.find_last_of('*');
    if (star_pos == std::string::npos || star_pos >= sentence.length() - 2) {
        return false;  // 没有校验和或校验和不完整
    }

    // 计算校验和
    std::string data_to_checksum = sentence.substr(1, star_pos - 1);
    unsigned char calculated_checksum = 0;
    for (char c : data_to_checksum) {
        calculated_checksum ^= c;  // 异或运算
    }

    // 验证校验和
    std::string checksum_str = sentence.substr(star_pos + 1);
    try {
        // 将十六进制字符串转换为整数
        unsigned int received_checksum = std::stoul(checksum_str, nullptr, 16);
        return calculated_checksum == static_cast<unsigned char>(received_checksum);
    } catch (const std::invalid_argument& ia) {
        std::cerr << "校验和格式无效: " << checksum_str << std::endl;
        return false;
    } catch (const std::out_of_range& oor) {
        std::cerr << "校验和超出范围: " << checksum_str << std::endl;
        return false;
    }
}

/**
 * 解析GPRMC（推荐定位信息）语句
 * 功能：解析GPS推荐定位信息，包含时间、位置、速度等数据
 * 
 * GPRMC语句格式：
 * $GPRMC,<1>,<2>,<3>,<4>,<5>,<6>,<7>,<8>,<9>,<10>,<11>*CS
 * 
 * 字段说明：
 * 1. UTC时间（HHMMSS.sss）
 * 2. 定位状态（A=有效，V=无效）
 * 3. 纬度（DDMM.MMMM）
 * 4. 纬度方向（N=北，S=南）
 * 5. 经度（DDDMM.MMMM）
 * 6. 经度方向（E=东，W=西）
 * 7. 地面速率（节）
 * 8. 地面航向（度）
 * 9. 日期（DDMMYY）
 * 10. 磁偏角
 * 11. 磁偏角方向
 * 
 * 示例：
 * 输入："$GPRMC,123519,A,4807.038,N,01131.000,E,022.4,084.4,230394,003.1,W*6A"
 * 解析结果：
 * - 时间：12:35:19
 * - 位置：48°07.038'N, 11°31.000'E
 * - 速度：22.4节
 * - 航向：84.4度
 * - 日期：1994年3月23日
 */
bool GpsParser::parse_gprmc(const std::vector<std::string>& fields) {
    // 检查字段数量
    if (fields.size() < 12) return false;

    // 解析UTC时间
    latest_gps_data_.utc_time = fields[1];

    // 检查定位状态
    if (fields[2] != "A") { 
        latest_gps_data_.fix_quality = 0;  // 标记为无效定位
    }

    // 解析纬度（格式：DDMM.MMMM）
    if (!fields[3].empty()) {
        // 将DDMM.MMMM格式转换为十进制度数
        latest_gps_data_.latitude = std::stod(fields[3].substr(0,2)) +  // 度
                                   std::stod(fields[3].substr(2))/60.0; // 分转度
    }
    // 处理纬度方向
    if (!fields[4].empty()) {
        latest_gps_data_.ns_indicator = fields[4][0];
        if (latest_gps_data_.ns_indicator == 'S') {
            latest_gps_data_.latitude *= -1;  // 南纬为负
        }
    }

    // 解析经度（格式：DDDMM.MMMM）
    if (!fields[5].empty()) {
        // 将DDDMM.MMMM格式转换为十进制度数
        latest_gps_data_.longitude = std::stod(fields[5].substr(0,3)) +  // 度
                                    std::stod(fields[5].substr(3))/60.0; // 分转度
    }
    // 处理经度方向
    if (!fields[6].empty()) {
        latest_gps_data_.ew_indicator = fields[6][0];
        if (latest_gps_data_.ew_indicator == 'W') {
            latest_gps_data_.longitude *= -1;  // 西经为负
        }
    }

    // 解析地面速率（节）
    if (!fields[7].empty()) {
        latest_gps_data_.speed_knots = std::stod(fields[7]);
    }

    // 解析地面航向（度）
    if (!fields[8].empty()) {
        latest_gps_data_.course_degrees = std::stod(fields[8]);
    }

    // 解析日期
    latest_gps_data_.date = fields[9];

    // 如果定位有效，设置基本定位质量
    if (fields[2] == "A" && latest_gps_data_.fix_quality == 0) {
        latest_gps_data_.fix_quality = 1;
    }

    return true;
}

/**
 * 解析GPGGA（全球定位系统定位数据）语句
 * 功能：解析GPS定位数据，包含位置、海拔、卫星数等信息
 * 
 * GPGGA语句格式：
 * $GPGGA,<1>,<2>,<3>,<4>,<5>,<6>,<7>,<8>,<9>,<10>,<11>,<12>,<13>,<14>*CS
 * 
 * 字段说明：
 * 1. UTC时间
 * 2. 纬度
 * 3. 纬度方向
 * 4. 经度
 * 5. 经度方向
 * 6. 定位质量（0=无效，1=GPS，2=DGPS）
 * 7. 使用卫星数
 * 8. 水平精度因子
 * 9. 海拔高度
 * 10. 高度单位（M=米）
 * 11. 大地水准面分离
 * 12. 分离单位
 * 13. 差分GPS数据年龄
 * 14. 差分参考站ID
 * 
 * 示例：
 * 输入："$GPGGA,123519,4807.038,N,01131.000,E,1,08,0.9,545.4,M,46.9,M,,*47"
 * 解析结果：
 * - 时间：12:35:19
 * - 位置：48°07.038'N, 11°31.000'E
 * - 定位质量：GPS定位
 * - 卫星数：8颗
 * - 海拔：545.4米
 */
bool GpsParser::parse_gpgga(const std::vector<std::string>& fields) {
    // 检查基本字段数量
    if (fields.size() < 10) return false;

    // 解析UTC时间
    if (!fields[1].empty()) {
        latest_gps_data_.utc_time = fields[1];
    }

    // 解析纬度和方向
    if (!fields[2].empty()) {
        latest_gps_data_.latitude = std::stod(fields[2].substr(0,2)) +
                                   std::stod(fields[2].substr(2))/60.0;
    }
    if (!fields[3].empty()) {
        latest_gps_data_.ns_indicator = fields[3][0];
        if (latest_gps_data_.ns_indicator == 'S') {
            latest_gps_data_.latitude *= -1;
        }
    }

    // 解析经度和方向
    if (!fields[4].empty()) {
        latest_gps_data_.longitude = std::stod(fields[4].substr(0,3)) +
                                    std::stod(fields[4].substr(3))/60.0;
    }
    if (!fields[5].empty()) {
        latest_gps_data_.ew_indicator = fields[5][0];
        if (latest_gps_data_.ew_indicator == 'W') {
            latest_gps_data_.longitude *= -1;
        }
    }

    // 解析定位质量
    if (!fields[6].empty()) {
        latest_gps_data_.fix_quality = std::stoi(fields[6]);
    }

    // 解析使用的卫星数量
    if (!fields[7].empty()) {
        latest_gps_data_.satellites_tracked = std::stoi(fields[7]);
    }

    // 解析水平精度因子（HDOP）
    if (!fields[8].empty()) {
        latest_gps_data_.hdop = std::stod(fields[8]);
    }

    // 解析海拔高度和单位
    if (!fields[9].empty()) {
        latest_gps_data_.altitude = std::stod(fields[9]);
    }
    if (fields.size() > 10 && !fields[10].empty()) {
        latest_gps_data_.altitude_units = fields[10][0];
    }

    // 解析大地水准面分离和单位
    if (fields.size() > 11 && !fields[11].empty()) {
        latest_gps_data_.geoid_separation = std::stod(fields[11]);
    }
    if (fields.size() > 12 && !fields[12].empty()) {
        latest_gps_data_.geoid_units = fields[12][0];
    }

    return true;
}

/**
 * GPS解析器测试程序
 * 功能：演示GPS解析器的基本使用方法和数据解析过程
 * 
 * 测试内容：
 * 1. NMEA语句解析测试
 *    - GPRMC语句解析
 *    - GPGGA语句解析
 *    - 无效语句处理
 * 
 * 2. 串口通信测试（需要GPS模块）
 *    - 串口配置和打开
 *    - 数据读取和解析
 *    - 资源清理
 */

#ifdef GPS_PARSER_TEST
int main() {
    // 创建GPS解析器实例
    GpsParser parser;
    std::cout << "=== GPS解析器测试程序 ===\n" << std::endl;

    // 1. NMEA语句解析测试
    std::cout << "1. NMEA语句解析测试" << std::endl;

    // 1.1 测试GPRMC语句
    std::string gprmc_sentence = "$GPRMC,123519,A,4807.038,N,01131.000,E,022.4,084.4,230394,003.1,W*6A";
    std::cout << "\n测试GPRMC语句：\n" << gprmc_sentence << std::endl;

    if (parser.parse_nmea_sentence(gprmc_sentence)) {
        GpsData data = parser.get_latest_data();
        std::cout << "解析结果：\n"
                  << "- 时间：" << data.utc_time.substr(0,2) << ":"
                               << data.utc_time.substr(2,2) << ":"
                               << data.utc_time.substr(4,2) << "\n"
                  << "- 位置：" << std::fixed << std::setprecision(6)
                               << data.latitude << "°" << data.ns_indicator << ", "
                               << data.longitude << "°" << data.ew_indicator << "\n"
                  << "- 速度：" << data.speed_knots << "节\n"
                  << "- 航向：" << data.course_degrees << "度" << std::endl;
    } else {
        std::cout << "GPRMC语句解析失败" << std::endl;
    }

    // 1.2 测试GPGGA语句
    std::string gpgga_sentence = "$GPGGA,123519,4807.038,N,01131.000,E,1,08,0.9,545.4,M,46.9,M,,*47";
    std::cout << "\n测试GPGGA语句：\n" << gpgga_sentence << std::endl;

    if (parser.parse_nmea_sentence(gpgga_sentence)) {
        GpsData data = parser.get_latest_data();
        std::cout << "解析结果：\n"
                  << "- 位置：" << std::fixed << std::setprecision(6)
                               << data.latitude << "°" << data.ns_indicator << ", "
                               << data.longitude << "°" << data.ew_indicator << "\n"
                  << "- 定位质量：" << data.fix_quality << "（1=GPS定位）\n"
                  << "- 卫星数量：" << data.satellites_tracked << "颗\n"
                  << "- 水平精度：" << data.hdop << "\n"
                  << "- 海拔高度：" << data.altitude << data.altitude_units << std::endl;
    } else {
        std::cout << "GPGGA语句解析失败" << std::endl;
    }

    // 1.3 测试无效语句
    std::string invalid_sentence = "$GPRMC,blahblah*FF";
    std::cout << "\n测试无效语句：\n" << invalid_sentence << std::endl;
    if (!parser.parse_nmea_sentence(invalid_sentence)) {
        std::cout << "成功检测到无效语句" << std::endl;
    }

    // 2. 串口通信测试（需要GPS模块）
    std::cout << "\n2. 串口通信测试" << std::endl;
    std::cout << "注意：此测试需要连接GPS模块" << std::endl;

    /*
    if (parser.open_serial_port("/dev/ttyUSB0", 9600)) {
        std::cout << "串口打开成功，开始读取数据..." << std::endl;
        parser.start_reading();  // 启动数据读取线程

        // 等待10秒钟以接收数据
        std::cout << "等待接收数据（10秒）..." << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(10));

        // 停止读取并关闭串口
        parser.stop_reading();
        parser.close_serial_port();
        std::cout << "串口通信测试完成" << std::endl;
    } else {
        std::cout << "无法打开串口，请检查连接" << std::endl;
    }
    */

    std::cout << "\n=== 测试程序结束 ===" << std::endl;
    return 0;
}
#endif