#pragma once
#include <cstdint>
#include <string>
#include <vector>

struct Vec3 { float x = 0, y = 0, z = 0; };

struct PlayerEntry {
    uint64_t pedAddr = 0;
    std::string name;             // kaynak: sunucu oyuncu listesi, FiveM native'lerine veya bellekten - dogrulanmali
    int serverId = -1;
    Vec3 position{};
    float health = 0;
    float armor = 0;
    bool isLocal = false;
    bool isOnline = true;         // UNSET kaynak: online/offline ayrimi icin hangi flag kullanilacagi dump'ta yok
    float distanceToLocal = 0;
};

struct VehicleEntry {
    uint64_t vehAddr = 0;
    std::string modelName;        // hash -> isim cozumlemesi icin tablo gerekir (UNSET)
    Vec3 position{};
    bool locked = false;
    float engineHealth = 0;
};

struct Snapshot {
    bool valid = false;           // false ise bu frame kullanilmamali (okuma basarisiz oldu)
    float viewMatrix[16]{};       // row/column-major duzeni Offsets ile birlikte dogrulanmali
    Vec3 localPos{};
    std::vector<PlayerEntry> players;
    std::vector<VehicleEntry> vehicles;
};
