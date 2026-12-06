#include "Vehicles.h"

bool Vehicles::Unlock(const VehicleEntry&, std::string& err) const {
    if (!off_.VehicleLockState) { err = "OFFSET EKSIK: VehicleLockState"; return false; }
    err = "henuz uygulanmadi (offset bekleniyor); not: kilit durumu sunucu tarafli olabilir, yazim etkisiz kalabilir";
    return false;
}

bool Vehicles::Repair(const VehicleEntry&, std::string& err) const {
    if (!off_.VehicleEngineHealth) { err = "OFFSET EKSIK: VehicleEngineHealth"; return false; }
    err = "henuz uygulanmadi (offset bekleniyor)";
    return false;
}

bool Vehicles::Flip(const VehicleEntry&, std::string& err) const {
    if (!off_.VehiclePosition) { err = "OFFSET EKSIK: VehiclePosition (ve rotation/matrix alani dump'ta yok)"; return false; }
    err = "henuz uygulanmadi (rotation/orientation offseti de gerekli, su an dump'ta yok)";
    return false;
}

bool Vehicles::SetSpeedMultiplier(const VehicleEntry&, float, std::string& err) const {
    err = "OFFSET EKSIK: hiz carpani alani dump'ta yok (genelde velocity vektorune yazim gerekir)";
    return false;
}

bool Vehicles::SetColor(const VehicleEntry&, uint32_t, std::string& err) const {
    err = "OFFSET EKSIK: arac renk/mod struct'i dump'ta yok";
    return false;
}
