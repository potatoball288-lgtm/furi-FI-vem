#pragma once
#include "../core/Snapshot.h"
#include "../config/Config.h"
#include <vector>
#include <optional>

struct EspBoxDraw {
    float x, y, w, h;         // ekran koordinatlari (sol-ust kose, genislik, yukseklik)
    bool isTeam;
    std::string name;
    float distance;
    float health, armor;      // 0 ise bar cizilmez
};

// Snapshot'tan ekran koordinatlarina cevrilmis, cizime hazir kutu listesi uretir.
// Gercek ImGui cizimi Menu/Overlay tarafinda yapilir, bu sinif sadece geometriyi hesaplar
// (boylece GameMath::WorldToScreen gibi oyunsuz test edilebilir).
class ESP {
public:
    explicit ESP(const Config& cfg) : cfg_(cfg) {}

    std::vector<EspBoxDraw> BuildBoxes(const Snapshot& snap, float screenW, float screenH) const;

private:
    const Config& cfg_;
};
