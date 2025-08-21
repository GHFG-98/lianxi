#ifndef GPS_PARSER_HPP
#define GPS_PARSER_HPP

#include <string>
#include <vector>
#include <chrono> // For timestamp

// Structure to hold parsed GPS data
struct GpsData {
    double latitude = 0.0;          // 纬度
    char ns_indicator = ' ';        // 南北纬指示 ('N' or 'S')
    double longitude = 0.0;         // 经度
    char ew_indicator = ' ';        // 东西经指示 ('E' or 'W')
    int fix_quality = 0;            // GPS定位状态: 0=无效, 1=GPS, 2=DGPS
    int satellites_tracked = 0;     // 跟踪卫星数
    double hdop = 0.0;              // 水平精度因子
    double altitude = 0.0;          // 海拔高度 (米)
    char altitude_units = 'M';      // 海拔单位 (米)
    double geoid_separation = 0.0;  // 大地水准面差距
    char geoid_units = 'M';         // 大地水准面差距单位
    double speed_knots = 0.0;       // 地面速率 (节)
    double course_degrees = 0.0;    // 地面航向 (度)
    std::string utc_time;           // UTC 时间 (HHMMSS.sss)
    std::string date;               // 日期 (DDMMYY)
    std::chrono::system_clock::time_point timestamp; // 解析时间戳

    // Add more fields as needed, e.g., from GSA, GSV sentences
};

class GpsParser {
public:
    GpsParser();
    ~GpsParser();

    // Opens and configures the serial port for GPS communication
    bool open_serial_port(const std::string& port_name, int baud_rate);

    // Closes the serial port
    void close_serial_port();

    // Reads NMEA sentences from the serial port and parses them
    // This could run in a separate thread
    void start_reading();
    void stop_reading();

    // Parses a single NMEA sentence string
    bool parse_nmea_sentence(const std::string& sentence);

    // Retrieves the latest parsed GPS data
    // Consider thread-safety if start_reading runs in a background thread
    GpsData get_latest_data() const;

private:
    // Helper function to validate NMEA checksum
    bool validate_checksum(const std::string& sentence) const;

    // Helper functions to parse specific NMEA sentences
    bool parse_gprmc(const std::vector<std::string>& fields);
    bool parse_gpgga(const std::vector<std::string>& fields);
    // Add parsers for other sentences like GPGSA, GPGSV if needed

    // Serial port handle (platform-dependent)
#ifdef _WIN32
    void* serial_handle_ = nullptr; // Using void* for HANDLE on Windows
#else
    int serial_fd_ = -1;            // File descriptor for Linux/macOS
#endif

    bool reading_active_ = false;
    // std::thread read_thread_;

    // Store the latest parsed data
    // Mutex might be needed if accessed from multiple threads
    // mutable std::mutex data_mutex_;
    GpsData latest_gps_data_;
};

#endif // GPS_PARSER_HPP