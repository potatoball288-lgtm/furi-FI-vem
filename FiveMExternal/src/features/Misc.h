#pragma once
#include "../core/Memory.h"
#include "../core/Offsets.h"
#include <string>

// Hepsi bellek yazimi gerektirir. GodMode local'dir ve sunucu dogrulamasi varsa gorunur etkisi olmayabilir,
// bu menude ayrica belirtilir (Lang "warn.godmode").
class Misc {
public:
    Misc(Memory& mem, const Offsets& off) : mem_(mem), off_(off) {}

    bool SetNoClip(bool enabled, std::string& err) const;
    bool SetGodMode(bool enabled, std::string& err) const;
    bool SetInfiniteStamina(bool enabled, std::string& err) const;
    bool SetSuperJump(bool enabled, std::string& err) const;
    bool SetFreecam(bool enabled, std::string& err) const;
    bool TeleportToWaypoint(std::string& err) const;
    bool SpoofName(const std::string& name, std::string& err) const;

private:
    Memory& mem_;
    const Offsets& off_;
};
