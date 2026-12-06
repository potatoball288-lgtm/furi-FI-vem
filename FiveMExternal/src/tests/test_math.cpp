// Oyunsuz calisan birim testleri. Harici test framework kullanmaz, kendi mini-runner'i vardir.
#include "../game/Math.h"
#include <cstdio>
#include <cstdlib>

static int g_failures = 0;

#define CHECK(cond, msg) do { \
        if (!(cond)) { std::printf("[FAIL] %s (satir %d)\n", msg, __LINE__); ++g_failures; } \
        else { std::printf("[OK]   %s\n", msg); } \
    } while (0)

static bool NearlyEqual(float a, float b, float eps = 0.01f) { return std::fabs(a - b) < eps; }

int main() {
    // --- PlausiblePosition ---
    CHECK(GameMath::PlausiblePosition({ 100.f, 200.f, 30.f }), "makul koordinat kabul edilir");
    CHECK(!GameMath::PlausiblePosition({ NAN, 0.f, 0.f }), "NaN koordinat reddedilir");
    CHECK(!GameMath::PlausiblePosition({ 1e9f, 0.f, 0.f }), "absurd buyuk koordinat reddedilir");

    // --- NormalizeAngleDeg ---
    CHECK(NearlyEqual(GameMath::NormalizeAngleDeg(190.f), -170.f), "190 derece -170'e normalize edilir");
    CHECK(NearlyEqual(GameMath::NormalizeAngleDeg(-190.f), 170.f), "-190 derece 170'e normalize edilir");
    CHECK(NearlyEqual(GameMath::NormalizeAngleDeg(10.f), 10.f), "normal aci degismez");

    // --- ClampPitch ---
    CHECK(NearlyEqual(GameMath::ClampPitch(100.f), 89.f), "pitch +89'da sinirlanir");
    CHECK(NearlyEqual(GameMath::ClampPitch(-100.f), -89.f), "pitch -89'da sinirlanir");

    // --- WorldToScreen: kamera arkasi reddi ---
    // Basit bir perspektif matrisi: w bileseni z'ye esit olsun (m[14]=1), boylece z<=0 "kamera arkasi" sayilsin.
    float persp[16] = {
        1,0,0,0,
        0,1,0,0,
        0,0,1,0,
        0,0,1,0
    };
    auto behind = GameMath::WorldToScreen(persp, { 0,0,-1 }, 1920, 1080);
    CHECK(!behind.has_value(), "kameranin arkasindaki nokta reddedilir (w<0.001)");

    auto front = GameMath::WorldToScreen(persp, { 0,0,1 }, 1920, 1080);
    CHECK(front.has_value(), "kameranin onundeki nokta kabul edilir");

    // --- Distance ---
    CHECK(NearlyEqual(GameMath::Distance({ 0,0,0 }, { 3,4,0 }), 5.f), "3-4-5 ucgeni mesafe dogru");

    // --- PredictPosition ---
    auto pred = GameMath::PredictPosition({ 0,0,0 }, { 10,0,0 }, 0.5f);
    CHECK(NearlyEqual(pred.x, 5.f), "lineer prediction dogru hesaplanir");

    // --- ApplySmoothing ---
    float s1 = GameMath::ApplySmoothing(0.f, 90.f, 1.f);
    CHECK(NearlyEqual(s1, 90.f), "smoothing=1 aninda hedefe gider");
    float s2 = GameMath::ApplySmoothing(0.f, 90.f, 9.f);
    CHECK(NearlyEqual(s2, 10.f), "smoothing=9 farkin 1/9'u kadar ilerler");

    std::printf("\n%d test basarisiz.\n", g_failures);
    return g_failures == 0 ? 0 : 1;
}
