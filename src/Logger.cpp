#include "Logger.hpp"
#include <chrono>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

static std::string currentTimestamp() {
    auto now = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(now);
    std::tm tm_buf{};
    localtime_r(&t, &tm_buf);
    std::ostringstream oss;
    oss << std::put_time(&tm_buf, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

void Logger::log(LogLevel level, const std::string& message) {
    std::string tag = "INFO";
    if (level == LogLevel::WARN) tag = "WARN";
    else if (level == LogLevel::ERROR) tag = "ERROR";

    std::string line = "[" + currentTimestamp() + "] [" + tag + "] " + message;

    std::ofstream file("/tmp/sis.log", std::ios::app);
    if (file.is_open()) {
        file << line << '\n';
    }

    if (level == LogLevel::ERROR) {
        std::cerr << line << '\n';
    }
}
