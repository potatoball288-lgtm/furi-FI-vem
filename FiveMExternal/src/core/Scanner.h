#pragma once
#include "Memory.h"
#include <string>
#include <vector>
#include <optional>

// IDA tarzi pattern: "48 8B 05 ? ? ? ? 48 85 C0" - '?' veya '??' wildcard.
// Bellekten parca parca okuyup tarar, bulunan adresi modul araligina gore dogrular.
class Scanner {
public:
    explicit Scanner(const Memory& mem) : mem_(mem) {}

    // Modul icinde ilk eslesmeyi arar. Bulamazsa nullopt.
    // chunkSize: bir seferde okunacak bayt sayisi (varsayilan 64 KB, buyuk modullerde parcali tarar).
    std::optional<uintptr_t> FindPattern(const std::string& pattern, size_t chunkSize = 64 * 1024) const;

    // instrAddr: mov/lea gibi komutun basladigi adres. instrLen: komutun toplam uzunlugu (disp32 dahil).
    // RIP-relative hedefi cozer: hedef = instrAddr + instrLen + disp32. Sonucu modul araligina gore DOGRULAMAZ,
    // cagiran taraf hedefin hangi aralikta olmasi gerektigini bilir (modul-ici veya heap olabilir).
    std::optional<uintptr_t> ResolveRipRelative(uintptr_t instrAddr, size_t instrLen, size_t dispOffsetInInstr) const;

private:
    const Memory& mem_;
    struct ParsedPattern { std::vector<uint8_t> bytes; std::vector<bool> mask; };
    static ParsedPattern Parse(const std::string& pattern);
};
