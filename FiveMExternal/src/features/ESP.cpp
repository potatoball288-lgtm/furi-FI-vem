#include "ESP.h"
#include "../game/Math.h"

std::vector<EspBoxDraw> ESP::BuildBoxes(const Snapshot& snap, float screenW, float screenH) const {
    std::vector<EspBoxDraw> out;
    if (!snap.valid || !cfg_.espEnabled) return out;

    for (const auto& p : snap.players) {
        if (p.isLocal) continue;
        if (!GameMath::PlausiblePosition(p.position)) continue;

        float dist = GameMath::Distance(snap.localPos, p.position);
        if (dist <= 0.001f) continue;

        auto head = GameMath::WorldToScreen(snap.viewMatrix, { p.position.x, p.position.y, p.position.z + 1.0f }, screenW, screenH);
        auto feet = GameMath::WorldToScreen(snap.viewMatrix, p.position, screenW, screenH);
        if (!head || !feet) continue; // kamera arkasinda veya cozulemedi

        float h = feet->y - head->y;
        if (h <= 1.f || h > screenH * 2.f) continue; // mantiksiz boyut, cizme
        float w = h * 0.45f;

        EspBoxDraw box{};
        box.x = head->x - w * 0.5f;
        box.y = head->y;
        box.w = w;
        box.h = h;
        box.isTeam = false; // takim bilgisi kaynagi UNSET, dogru deger gelene kadar hep "dusman" sayilir
        box.name = p.name;
        box.distance = dist;
        box.health = cfg_.healthBar ? p.health : 0.f;
        box.armor = cfg_.armorBar ? p.armor : 0.f;
        out.push_back(box);
    }

    return out;
}
