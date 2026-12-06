#include "Config.h"
#include <nlohmann/json.hpp>
#include <fstream>
#include <codecvt>
#include <locale>

using json = nlohmann::json;

namespace {
    std::string WToUtf8(const std::wstring& w) {
        std::wstring_convert<std::codecvt_utf8<wchar_t>> conv;
        return conv.to_bytes(w);
    }
    std::wstring Utf8ToW(const std::string& s) {
        std::wstring_convert<std::codecvt_utf8<wchar_t>> conv;
        return conv.from_bytes(s);
    }
}

bool Config::Save(const Config& cfg, const std::string& path, std::string& err) {
    try {
        json j;
        j["version"] = cfg.version;
        j["menuKey"] = cfg.menuKey;
        j["streamproof"] = cfg.streamproof;
        j["processName"] = WToUtf8(cfg.processName);
        j["language"] = cfg.language;

        j["aimEnabled"] = cfg.aimEnabled;
        j["aimToggleMode"] = cfg.aimToggleMode;
        j["aimKey"] = cfg.aimKey;
        j["aimFovDeg"] = cfg.aimFovDeg;
        j["smoothingX"] = cfg.smoothingX;
        j["smoothingY"] = cfg.smoothingY;
        j["maxDistance"] = cfg.maxDistance;
        j["visibleCheck"] = cfg.visibleCheck;
        j["teamCheck"] = cfg.teamCheck;
        j["hitbox"] = cfg.hitbox;
        j["priority"] = cfg.priority;
        j["predictionEnabled"] = cfg.predictionEnabled;

        j["espEnabled"] = cfg.espEnabled;
        j["boxEsp"] = cfg.boxEsp;
        j["fullBox"] = cfg.fullBox;
        j["skeletonEsp"] = cfg.skeletonEsp;
        j["healthBar"] = cfg.healthBar;
        j["armorBar"] = cfg.armorBar;
        j["showName"] = cfg.showName;
        j["showId"] = cfg.showId;
        j["showDistance"] = cfg.showDistance;
        j["showWeapon"] = cfg.showWeapon;
        j["offscreenArrows"] = cfg.offscreenArrows;
        j["snaplines"] = cfg.snaplines;
        j["vehicleEsp"] = cfg.vehicleEsp;
        j["npcEsp"] = cfg.npcEsp;
        j["radar"] = cfg.radar;

        j["colorEnemyBox"] = cfg.colorEnemyBox;
        j["colorTeamBox"] = cfg.colorTeamBox;
        j["colorFovCircle"] = cfg.colorFovCircle;

        std::ofstream f(path);
        if (!f.is_open()) { err = "dosya acilamadi: " + path; return false; }
        f << j.dump(4);
        return true;
    } catch (const std::exception& e) {
        err = std::string("config kaydetme hatasi: ") + e.what();
        return false;
    }
}

bool Config::Load(Config& out, const std::string& path, std::string& err) {
    try {
        std::ifstream f(path);
        if (!f.is_open()) { err = "dosya yok, varsayilan config kullanilacak: " + path; return false; }
        json j; f >> j;

        Config cfg; // varsayilanlardan baslar, eksik alan varsayilanda kalir
        if (j.contains("version")) cfg.version = j.at("version").get<int>();
        if (cfg.version != out.version) {
            // Surum uyumsuzlugu: gelecekte migrasyon buraya eklenir, simdilik varsayilana don.
            err = "config surumu uyumsuz (dosya=" + std::to_string(cfg.version) + "), varsayilana donuldu";
            return false;
        }

        if (j.contains("menuKey")) cfg.menuKey = j.at("menuKey").get<int>();
        if (j.contains("streamproof")) cfg.streamproof = j.at("streamproof").get<bool>();
        if (j.contains("processName")) cfg.processName = Utf8ToW(j.at("processName").get<std::string>());
        if (j.contains("language")) cfg.language = j.at("language").get<std::string>();

        if (j.contains("aimEnabled")) cfg.aimEnabled = j.at("aimEnabled").get<bool>();
        if (j.contains("aimToggleMode")) cfg.aimToggleMode = j.at("aimToggleMode").get<bool>();
        if (j.contains("aimKey")) cfg.aimKey = j.at("aimKey").get<int>();
        if (j.contains("aimFovDeg")) cfg.aimFovDeg = j.at("aimFovDeg").get<float>();
        if (j.contains("smoothingX")) cfg.smoothingX = j.at("smoothingX").get<float>();
        if (j.contains("smoothingY")) cfg.smoothingY = j.at("smoothingY").get<float>();
        if (j.contains("maxDistance")) cfg.maxDistance = j.at("maxDistance").get<float>();
        if (j.contains("visibleCheck")) cfg.visibleCheck = j.at("visibleCheck").get<bool>();
        if (j.contains("teamCheck")) cfg.teamCheck = j.at("teamCheck").get<bool>();
        if (j.contains("hitbox")) cfg.hitbox = j.at("hitbox").get<int>();
        if (j.contains("priority")) cfg.priority = j.at("priority").get<int>();
        if (j.contains("predictionEnabled")) cfg.predictionEnabled = j.at("predictionEnabled").get<bool>();

        if (j.contains("espEnabled")) cfg.espEnabled = j.at("espEnabled").get<bool>();
        if (j.contains("boxEsp")) cfg.boxEsp = j.at("boxEsp").get<bool>();
        if (j.contains("fullBox")) cfg.fullBox = j.at("fullBox").get<bool>();
        if (j.contains("skeletonEsp")) cfg.skeletonEsp = j.at("skeletonEsp").get<bool>();
        if (j.contains("healthBar")) cfg.healthBar = j.at("healthBar").get<bool>();
        if (j.contains("armorBar")) cfg.armorBar = j.at("armorBar").get<bool>();
        if (j.contains("showName")) cfg.showName = j.at("showName").get<bool>();
        if (j.contains("showId")) cfg.showId = j.at("showId").get<bool>();
        if (j.contains("showDistance")) cfg.showDistance = j.at("showDistance").get<bool>();
        if (j.contains("showWeapon")) cfg.showWeapon = j.at("showWeapon").get<bool>();
        if (j.contains("offscreenArrows")) cfg.offscreenArrows = j.at("offscreenArrows").get<bool>();
        if (j.contains("snaplines")) cfg.snaplines = j.at("snaplines").get<bool>();
        if (j.contains("vehicleEsp")) cfg.vehicleEsp = j.at("vehicleEsp").get<bool>();
        if (j.contains("npcEsp")) cfg.npcEsp = j.at("npcEsp").get<bool>();
        if (j.contains("radar")) cfg.radar = j.at("radar").get<bool>();

        if (j.contains("colorEnemyBox")) cfg.colorEnemyBox = j.at("colorEnemyBox").get<uint32_t>();
        if (j.contains("colorTeamBox")) cfg.colorTeamBox = j.at("colorTeamBox").get<uint32_t>();
        if (j.contains("colorFovCircle")) cfg.colorFovCircle = j.at("colorFovCircle").get<uint32_t>();

        out = cfg;
        return true;
    } catch (const std::exception& e) {
        err = std::string("config okuma hatasi, varsayilana donuldu: ") + e.what();
        return false;
    }
}
