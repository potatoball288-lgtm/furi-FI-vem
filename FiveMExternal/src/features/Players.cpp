#include "Players.h"

bool Players::TeleportTo(const PlayerEntry&, std::string& err) const {
    if (!off_.PedPosition) { err = "OFFSET EKSIK: PedPosition - local ped pozisyonuna yazilamaz"; return false; }
    // Offset gelince: local ped adresi + PedPosition ofsetine hedefin Vec3'unu yaz (Memory::Write).
    err = "henuz uygulanmadi (offset bekleniyor)";
    return false;
}

bool Players::CopyOutfit(const PlayerEntry&, std::string& err) const {
    err = "OFFSET EKSIK: giysi/outfit struct'i dump'ta yok - FiveM'de bu genelde sunucu kaynakli (ESX/QBCore gibi) olabilir, native cagrisi gerekebilir";
    return false;
}

bool Players::Spectate(const PlayerEntry&, std::string& err) const {
    err = "OFFSET EKSIK: spectate durumu/kamera baglama alani dump'ta yok";
    return false;
}
