#pragma once
#include <string>
#include <cstdint>

struct Config {
    int version = 1;

    // Genel
    int menuKey = 0x2D; // VK_INSERT
    bool streamproof = true;
    std::wstring processName = L"FiveM_GTAProcess.exe";
    std::string language = "tr"; // "tr" | "en"

    // Aimbot
    bool aimEnabled = false;
    bool aimToggleMode = false; // false=hold, true=toggle
    int  aimKey = 0x02;         // VK_RBUTTON
    float aimFovDeg = 8.0f;
    float smoothingX = 4.0f;
    float smoothingY = 4.0f;
    float maxDistance = 150.0f;
    bool visibleCheck = true;
    bool teamCheck = true;
    int  hitbox = 0; // 0=Head 1=Neck 2=Chest 3=Pelvis
    int  priority = 0; // 0=en yakin 1=en dusuk can 2=FOV merkezi
    bool predictionEnabled = false;

    // ESP
    bool espEnabled = true;
    bool boxEsp = true;
    bool fullBox = false;
    bool skeletonEsp = false;
    bool healthBar = true;
    bool armorBar = true;
    bool showName = true;
    bool showId = true;
    bool showDistance = true;
    bool showWeapon = false;
    bool offscreenArrows = true;
    bool snaplines = false;
    bool vehicleEsp = true;
    bool npcEsp = false;
    bool radar = false;

    // Renkler (ABGR, ImGui ile uyumlu)
    uint32_t colorEnemyBox = 0xFF0000FF;
    uint32_t colorTeamBox  = 0xFF00FF00;
    uint32_t colorFovCircle = 0x80FFFFFF;

    // Kaydet/yukle. Basarisiz olursa false doner ve 'out' varsayilan degerde kalir.
    static bool Save(const Config& cfg, const std::string& path, std::string& err);
    static bool Load(Config& out, const std::string& path, std::string& err);
};
