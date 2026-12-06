#include "Memory.h"
#include <tlhelp32.h>

Memory::~Memory() {
    if (handle_) CloseHandle(handle_);
}

bool Memory::Attach(const std::wstring& processName, std::optional<uint32_t> expectedImageSize, std::string& err) {
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) { err = "process snapshot alinamadi (GetLastError=" + std::to_string(GetLastError()) + ")"; return false; }

    PROCESSENTRY32W pe{ sizeof(pe) };
    DWORD foundPid = 0;
    for (BOOL ok = Process32FirstW(snap, &pe); ok; ok = Process32NextW(snap, &pe)) {
        if (_wcsicmp(pe.szExeFile, processName.c_str()) == 0) { foundPid = pe.th32ProcessID; break; }
    }
    CloseHandle(snap);

    if (!foundPid) { err = "hedef process bulunamadi: process adini ve calisir durumda olup olmadigini kontrol et"; return false; }
    pid_ = foundPid;

    handle_ = OpenProcess(PROCESS_VM_READ | PROCESS_VM_WRITE | PROCESS_VM_OPERATION | PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid_);
    if (!handle_) { err = "OpenProcess basarisiz (GetLastError=" + std::to_string(GetLastError()) + ") - yonetici olarak calistirmayi dene"; return false; }

    MODULEENTRY32W me{ sizeof(me) };
    HANDLE msnap = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, pid_);
    if (msnap == INVALID_HANDLE_VALUE) { err = "module snapshot alinamadi"; return false; }

    bool foundMod = false;
    for (BOOL ok = Module32FirstW(msnap, &me); ok; ok = Module32NextW(msnap, &me)) {
        if (_wcsicmp(me.szModule, processName.c_str()) == 0) {
            base_ = reinterpret_cast<uintptr_t>(me.modBaseAddr);
            imageSize_ = me.modBaseSize;
            foundMod = true;
            break;
        }
    }
    CloseHandle(msnap);

    if (!foundMod) { err = "ana modul bulunamadi"; return false; }

    if (expectedImageSize && imageSize_ != *expectedImageSize) {
        err = "modul boyutu beklenenle uyusmuyor (" + std::to_string(imageSize_) +
              " != " + std::to_string(*expectedImageSize) + ") - yanlis build olabilir, Offsets.Build'i kontrol et";
        return false;
    }

    return true;
}

bool Memory::Alive() const {
    if (!handle_) return false;
    DWORD code = 0;
    return GetExitCodeProcess(handle_, &code) && code == STILL_ACTIVE;
}

bool Memory::ReadBytes(uintptr_t addr, void* out, size_t n) const {
    if (!handle_ || addr < 0x10000 || n == 0 || n > (1u << 20)) return false;
    SIZE_T got = 0;
    return ReadProcessMemory(handle_, reinterpret_cast<LPCVOID>(addr), out, n, &got) && got == n;
}

bool Memory::WriteBytes(uintptr_t addr, const void* data, size_t n) const {
    if (!handle_ || addr < 0x10000 || n == 0 || n > (1u << 20)) return false;
    SIZE_T wrote = 0;
    return WriteProcessMemory(handle_, reinterpret_cast<LPVOID>(addr), data, n, &wrote) && wrote == n;
}
