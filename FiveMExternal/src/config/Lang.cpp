#include "Lang.h"

namespace {
    std::string g_lang = "tr";

    const std::unordered_map<std::string, std::string> kTr = {
        {"tab.aimbot", "Aimbot"}, {"tab.visuals", "Gorsel"}, {"tab.players", "Oyuncular"},
        {"tab.vehicles", "Araclar"}, {"tab.misc", "Diger"}, {"tab.configs", "Ayar Dosyalari"}, {"tab.settings", "Ayarlar"},
        {"aimbot.enabled", "Aimbot Acik"}, {"aimbot.fov", "FOV (derece)"},
        {"aimbot.smoothx", "Yumusatma X"}, {"aimbot.smoothy", "Yumusatma Y"},
        {"aimbot.hitbox", "Hedef Bolge"}, {"aimbot.priority", "Oncelik"},
        {"aimbot.visible", "Gorunurluk Kontrolu"}, {"aimbot.team", "Takim Kontrolu"},
        {"esp.box", "Kutu ESP"}, {"esp.skeleton", "Iskelet ESP"}, {"esp.health", "Can Barı"},
        {"missing.offset", "OFFSET EKSIK"},
        {"warn.silentaim", "External'da gercek silent aim yapilamaz, bu kamera/ped yon yazimidir"},
        {"warn.godmode", "GodMode sadece local, sunucu dogrulamasi varsa etkisiz olabilir"},
    };

    const std::unordered_map<std::string, std::string> kEn = {
        {"tab.aimbot", "Aimbot"}, {"tab.visuals", "Visuals"}, {"tab.players", "Players"},
        {"tab.vehicles", "Vehicles"}, {"tab.misc", "Misc"}, {"tab.configs", "Configs"}, {"tab.settings", "Settings"},
        {"aimbot.enabled", "Aimbot Enabled"}, {"aimbot.fov", "FOV (degrees)"},
        {"aimbot.smoothx", "Smoothing X"}, {"aimbot.smoothy", "Smoothing Y"},
        {"aimbot.hitbox", "Hitbox"}, {"aimbot.priority", "Priority"},
        {"aimbot.visible", "Visible Check"}, {"aimbot.team", "Team Check"},
        {"esp.box", "Box ESP"}, {"esp.skeleton", "Skeleton ESP"}, {"esp.health", "Health Bar"},
        {"missing.offset", "OFFSET MISSING"},
        {"warn.silentaim", "True silent aim is not possible externally, this is camera/ped yaw writing"},
        {"warn.godmode", "GodMode is local only, may be ineffective with server validation"},
    };

    const std::string kFallback = "???";
}

void Lang::SetLanguage(const std::string& code) { g_lang = code; }

const std::string& Lang::T(const std::string& key) {
    const auto& table = (g_lang == "en") ? kEn : kTr;
    auto it = table.find(key);
    if (it != table.end()) return it->second;
    return kFallback;
}
