#pragma once
#include "../core/Memory.h"
#include "../core/Offsets.h"
#include "../core/Snapshot.h"
#include <string>

// Tum islemler bellek yazimi gerektirir ve Offsets dolana kadar reddedilir (false + err).
class Players {
public:
    Players(Memory& mem, const Offsets& off) : mem_(mem), off_(off) {}

    bool TeleportTo(const PlayerEntry& target, std::string& err) const;
    bool CopyOutfit(const PlayerEntry& target, std::string& err) const;
    bool Spectate(const PlayerEntry& target, std::string& err) const;

private:
    Memory& mem_;
    const Offsets& off_;
};
