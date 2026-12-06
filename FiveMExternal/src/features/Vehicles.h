#pragma once
#include "../core/Memory.h"
#include "../core/Offsets.h"
#include "../core/Snapshot.h"
#include <string>

class Vehicles {
public:
    Vehicles(Memory& mem, const Offsets& off) : mem_(mem), off_(off) {}

    bool Unlock(const VehicleEntry& v, std::string& err) const;
    bool Repair(const VehicleEntry& v, std::string& err) const;
    bool Flip(const VehicleEntry& v, std::string& err) const;
    bool SetSpeedMultiplier(const VehicleEntry& v, float mult, std::string& err) const;
    bool SetColor(const VehicleEntry& v, uint32_t rgb, std::string& err) const;

private:
    Memory& mem_;
    const Offsets& off_;
};
