#pragma once
#include <string>

namespace Log {
    // "furi_log.txt" dosyasina zaman damgali satir ekler. Thread-safe (ic kilit).
    void Write(const std::string& line);
}
