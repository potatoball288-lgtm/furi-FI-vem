#include "Log.h"
#include <fstream>
#include <mutex>
#include <ctime>

namespace {
    std::mutex g_mutex;
}

void Log::Write(const std::string& line) {
    std::lock_guard<std::mutex> lock(g_mutex);
    std::ofstream f("furi_log.txt", std::ios::app);
    if (!f.is_open()) return;
    std::time_t t = std::time(nullptr);
    char buf[32];
    std::tm tmBuf{};
    localtime_s(&tmBuf, &t);
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &tmBuf);
    f << "[" << buf << "] " << line << "\n";
}
