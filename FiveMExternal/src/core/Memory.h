#pragma once
#include <windows.h>
#include <cstdint>
#include <optional>
#include <string>

// Process'e disaridan baglanip dogrulanmis, sinirli boyutlu okuma/yazma yapar.
// Her cagri basarisizligi acikca bildirir, sessiz varsayilan deger uretmez.
class Memory {
public:
    ~Memory();

    // Process'i bulur, PROCESS_VM_READ|WRITE acar, ana modulu dogrular.
    // err basarisizlik nedenini insan okunur sekilde doldurur.
    bool Attach(const std::wstring& processName, std::optional<uint32_t> expectedImageSize, std::string& err);

    bool Alive() const;
    uintptr_t Base() const { return base_; }
    uint32_t  ImageSize() const { return imageSize_; }
    DWORD     Pid() const { return pid_; }
    HANDLE    Handle() const { return handle_; }

    static bool PlausiblePtr(uintptr_t p) {
        return p > 0x10000 && p < 0x00007FFFFFFFFFFFull && (p & 0x7) == 0;
    }
    // Adresin dogrulanan ana modul araliginda olup olmadigi (yalnizca modul-ici veri icin kullan;
    // heap/ped listesi gibi modul disi adresler icin bu kontrolu uygulama).
    bool InModuleRange(uintptr_t addr) const {
        return addr >= base_ && addr < base_ + imageSize_;
    }

    // Kismi okuma HATA sayilir (got != n ise false doner).
    bool ReadBytes(uintptr_t addr, void* out, size_t n) const;
    bool WriteBytes(uintptr_t addr, const void* data, size_t n) const;

    template <class T>
    bool Read(uintptr_t addr, T& out) const { return ReadBytes(addr, &out, sizeof(T)); }

    template <class T>
    bool Write(uintptr_t addr, const T& value) const { return WriteBytes(addr, &value, sizeof(T)); }

    std::optional<uintptr_t> ReadPtr(uintptr_t addr) const {
        uintptr_t p = 0;
        if (!Read(addr, p) || !PlausiblePtr(p)) return std::nullopt;
        return p;
    }

private:
    HANDLE    handle_    = nullptr;
    DWORD     pid_       = 0;
    uintptr_t base_      = 0;
    uint32_t  imageSize_ = 0;
};
