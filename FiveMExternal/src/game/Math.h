#pragma once
#include "../core/Snapshot.h"
#include <cmath>
#include <optional>
#include <algorithm>

namespace GameMath {

inline bool Finite(float v) { return std::isfinite(v); }

inline bool PlausiblePosition(const Vec3& v) {
    return Finite(v.x) && Finite(v.y) && Finite(v.z) &&
           std::fabs(v.x) < 20000.f && std::fabs(v.y) < 20000.f && std::fabs(v.z) < 20000.f;
}

struct ScreenPos { float x, y; };

// m: row-major 4x4 view-projection matrisi varsayilir (clip = M * [x y z 1]).
// GTA/FiveM'de gercek duzen dump ile dogrulanmadan bu varsayima GUVENME; sadece bayrak degistir.
inline std::optional<ScreenPos> WorldToScreen(const float m[16], const Vec3& p, float screenW, float screenH, bool rowMajor = true) {
    float cx, cy, cw;
    if (rowMajor) {
        cx = m[0] * p.x + m[1] * p.y + m[2] * p.z + m[3];
        cy = m[4] * p.x + m[5] * p.y + m[6] * p.z + m[7];
        cw = m[12] * p.x + m[13] * p.y + m[14] * p.z + m[15];
    } else {
        cx = m[0] * p.x + m[4] * p.y + m[8] * p.z + m[12];
        cy = m[1] * p.x + m[5] * p.y + m[9] * p.z + m[13];
        cw = m[3] * p.x + m[7] * p.y + m[11] * p.z + m[15];
    }
    if (!Finite(cw) || cw < 0.001f) return std::nullopt; // kameranin arkasinda
    float nx = cx / cw, ny = cy / cw;
    if (!Finite(nx) || !Finite(ny)) return std::nullopt;
    return ScreenPos{ (nx * 0.5f + 0.5f) * screenW, (1.f - (ny * 0.5f + 0.5f)) * screenH };
}

inline float Distance(const Vec3& a, const Vec3& b) {
    float dx = a.x - b.x, dy = a.y - b.y, dz = a.z - b.z;
    return std::sqrt(dx * dx + dy * dy + dz * dz);
}

// Aci farkini -180..180 araligina normalize eder.
inline float NormalizeAngleDeg(float deg) {
    while (deg > 180.f) deg -= 360.f;
    while (deg < -180.f) deg += 360.f;
    return deg;
}

inline float ClampPitch(float pitchDeg) {
    return std::clamp(pitchDeg, -89.f, 89.f);
}

// Basit lineer hiz tahmini: gelecekteki pozisyon = pos + vel * dt.
inline Vec3 PredictPosition(const Vec3& pos, const Vec3& velocity, float dt) {
    return { pos.x + velocity.x * dt, pos.y + velocity.y * dt, pos.z + velocity.z * dt };
}

// Hedef aciya dogru X/Y icin ayri smoothing uygular. smoothing >= 1 (1 = aninda, buyuk = yavas).
inline float ApplySmoothing(float currentDeg, float targetDeg, float smoothing) {
    if (smoothing < 1.f) smoothing = 1.f;
    float diff = NormalizeAngleDeg(targetDeg - currentDeg);
    return currentDeg + diff / smoothing;
}

} // namespace GameMath
