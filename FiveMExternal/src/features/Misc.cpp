#include "Misc.h"

bool Misc::SetNoClip(bool, std::string& err) const {
    err = "OFFSET EKSIK: ped collision/physics flag alani dump'ta yok - noclip external'da titrek calisabilir, uyar";
    return false;
}
bool Misc::SetGodMode(bool, std::string& err) const {
    if (!off_.PedHealth) { err = "OFFSET EKSIK: PedHealth"; return false; }
    err = "henuz uygulanmadi (offset bekleniyor); sadece local, sunucu can senkronu varsa etkisiz olabilir";
    return false;
}
bool Misc::SetInfiniteStamina(bool, std::string& err) const {
    err = "OFFSET EKSIK: stamina alani dump'ta yok";
    return false;
}
bool Misc::SetSuperJump(bool, std::string& err) const {
    err = "OFFSET EKSIK: ziplama kuvveti/gravity alani dump'ta yok";
    return false;
}
bool Misc::SetFreecam(bool, std::string& err) const {
    if (!off_.ViewMatrixOff) { err = "OFFSET EKSIK: ViewMatrixOff / kamera pozisyon-rotasyon alani"; return false; }
    err = "henuz uygulanmadi (offset bekleniyor)";
    return false;
}
bool Misc::TeleportToWaypoint(std::string& err) const {
    err = "OFFSET EKSIK: waypoint/blip koordinat alani dump'ta yok";
    return false;
}
bool Misc::SpoofName(const std::string&, std::string& err) const {
    err = "OFFSET EKSIK: yerel oyuncu adi struct'i dump'ta yok - bu sadece client gorunumunu degistirir, digerleri gormez";
    return false;
}
