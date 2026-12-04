#pragma once
#include <string>
#include <iostream>
#include <sstream>
#include <fstream>
#include <ctime>
#include <iomanip>

enum LogLevel {
    Info = 0,
    Warning = 1,
    Error = 2,
};

std::string currentTimeHMS() {
    std::time_t t = std::time(nullptr);
    std::tm tm{};
    #ifdef _WIN32 // realiztion differs from OS used
        localtime_s(&tm, &t);
    #else
        localtime_r(&t, &tm);
    #endif
    std::ostringstream oss;
    oss << "[" << std::put_time(&tm, "%Y-%m-%d %H:%M:%S") << "]"; //put_time is working only with stream
    return oss.str();
}

class Logger {
public:
    static bool log(LogLevel msg_type, const std::string& msg) {
        std::string result;
        result = currentTimeHMS();

        const std::string filePath = "log.txt";
        std::ofstream out(filePath, std::ios::app);
        if (!out.is_open()) {
            std::cerr << "Cannot open file: " << filePath << std::endl;
            return 1;
        }
        switch (msg_type) {
            case Info:
                result += "{INFO}";
                break;
            case Warning:
                result += "{WARNING}";
                break;
            case Error:
                result += "{ERROR}";
                break;
            default:
                result += "{UNKNOWN_INFO_TYPE}";
        }
        result += "(" + msg + ")";
        out << result << "\n";
        return 0;
    }
};