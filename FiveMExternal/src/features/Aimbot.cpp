#include "Aimbot.h"
#include "../game/Math.h"
#include <limits>

std::optional<std::pair<float, float>> Aimbot::ComputeAimDelta(
    const Snapshot& snap, std::pair<float, float> localYawPitch, float dt) const {

    if (!snap.valid || !cfg_.aimEnabled) return std::nullopt;

    const PlayerEntry* best = nullptr;
    float bestScore = std::numeric_limits<float>::max();

    for (const auto& p : snap.players) {
        if (p.isLocal) continue;
        if (cfg_.teamCheck /* takim bilgisi kaynagi UNSET, bu kontrol su an etkisiz */) {}
        if (!GameMath::PlausiblePosition(p.position)) continue;

        float dist = GameMath::Distance(snap.localPos, p.position);
        if (dist > cfg_.maxDistance) continue;
        if (dist <= 0.001f) continue;

        // Yaw/pitch hesabi icin duz bir yontem: dx/dy/dz'den aci cikarimi.
        float dx = p.position.x - snap.localPos.x;
        float dy = p.position.y - snap.localPos.y;
        float dz = p.position.z - snap.localPos.z;
        float yaw = std::atan2(dx, dy) * 180.f / 3.14159265f;
        float pitch = std::atan2(dz, std::sqrt(dx * dx + dy * dy)) * 180.f / 3.14159265f;

        float yawDiff = std::fabs(GameMath::NormalizeAngleDeg(yaw - localYawPitch.first));
        float pitchDiff = std::fabs(GameMath::NormalizeAngleDeg(pitch - localYawPitch.second));
        float angleDist = std::sqrt(yawDiff * yawDiff + pitchDiff * pitchDiff);

        if (angleDist > cfg_.aimFovDeg) continue;

        float score = 0.f;
        switch (cfg_.priority) {
            case 1:  score = -p.health; break;         // en dusuk can once
            case 2:  score = angleDist; break;         // FOV merkezine en yakin
            default: score = dist; break;              // en yakin
        }

        if (score < bestScore) { bestScore = score; best = &p; }
    }

    if (!best) return std::nullopt;

    Vec3 targetPos = best->position;
    // Prediction: hedefin hiz vektoru Snapshot'ta yok (UNSET), bu yuzden sifir hizla hesaplanir,
    // yani su an prediction fiilen devre disi. Hiz alani eklenince burada kullanilacak.
    if (cfg_.predictionEnabled) {
        targetPos = GameMath::PredictPosition(targetPos, { 0, 0, 0 }, dt);
    }

    float dx = targetPos.x - snap.localPos.x;
    float dy = targetPos.y - snap.localPos.y;
    float dz = targetPos.z - snap.localPos.z;
    float targetYaw = std::atan2(dx, dy) * 180.f / 3.14159265f;
    float targetPitch = GameMath::ClampPitch(std::atan2(dz, std::sqrt(dx * dx + dy * dy)) * 180.f / 3.14159265f);

    float newYaw = GameMath::ApplySmoothing(localYawPitch.first, targetYaw, cfg_.smoothingX);
    float newPitch = GameMath::ApplySmoothing(localYawPitch.second, targetPitch, cfg_.smoothingY);

    return std::make_pair(newYaw, newPitch);
}
