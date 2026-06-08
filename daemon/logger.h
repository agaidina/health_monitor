//
// Created by Boyarchuk, Oleg on 01.06.2026.
//

#pragma once
#include <ctime>
#include <iostream>
#include <ostream>
#include <string>

class Logger {
public:
    static void info(const std::string& msg);
    static void warn(const std::string& msg);
    static void error(const std::string& msg);
private:
    static std::string get_iso_timestamp();
};

inline void Logger::info(const std::string& msg) {
    std::cout << "[" << get_iso_timestamp() << "] "<< "[INFO] " << msg << std::endl;
}

inline void Logger::warn(const std::string& msg) {
    std::cout << "[" << get_iso_timestamp() << "] "<< "[WARN] " << msg << std::endl;
}

inline void Logger::error(const std::string& msg) {
    std::cout << "[" << get_iso_timestamp() << "] "<< "[ERROR] " << msg << std::endl;
}

inline std::string Logger::get_iso_timestamp() {
    const std::time_t now = std::time(nullptr);
    const std::tm* tm_info = std::localtime(&now);
    char buf[32];
    std::strftime(buf, sizeof(buf), "%Y-%m-%dT%H:%M:%S", tm_info);
    std::string timestamp = buf;
    return timestamp;
}