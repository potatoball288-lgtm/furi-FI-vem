#include "Scanner.h"
#include <sstream>
#include <cstring>

Scanner::ParsedPattern Scanner::Parse(const std::string& pattern) {
    ParsedPattern p;
    std::istringstream iss(pattern);
    std::string tok;
    while (iss >> tok) {
        if (tok == "?" || tok == "??") {
            p.bytes.push_back(0);
            p.mask.push_back(false);
        } else {
            p.bytes.push_back(static_cast<uint8_t>(std::stoul(tok, nullptr, 16)));
            p.mask.push_back(true);
        }
    }
    return p;
}

std::optional<uintptr_t> Scanner::FindPattern(const std::string& pattern, size_t chunkSize) const {
    if (!mem_.Alive() || mem_.Base() == 0 || mem_.ImageSize() == 0) return std::nullopt;
    ParsedPattern pp = Parse(pattern);
    if (pp.bytes.empty()) return std::nullopt;

    std::vector<uint8_t> buf(chunkSize + pp.bytes.size());
    uintptr_t base = mem_.Base();
    uint32_t total = mem_.ImageSize();

    for (uint32_t off = 0; off < total; off += static_cast<uint32_t>(chunkSize)) {
        size_t want = std::min(chunkSize + pp.bytes.size(), static_cast<size_t>(total - off));
        if (!mem_.ReadBytes(base + off, buf.data(), want)) continue; // bu bolge okunamadi, atla

        for (size_t i = 0; i + pp.bytes.size() <= want; ++i) {
            bool ok = true;
            for (size_t j = 0; j < pp.bytes.size(); ++j) {
                if (pp.mask[j] && buf[i + j] != pp.bytes[j]) { ok = false; break; }
            }
            if (ok) return base + off + i;
        }
    }
    return std::nullopt;
}

std::optional<uintptr_t> Scanner::ResolveRipRelative(uintptr_t instrAddr, size_t instrLen, size_t dispOffsetInInstr) const {
    int32_t disp = 0;
    if (!mem_.Read(instrAddr + dispOffsetInInstr, disp)) return std::nullopt;
    return instrAddr + instrLen + static_cast<intptr_t>(disp);
}
