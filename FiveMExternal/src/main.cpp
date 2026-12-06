// Furi - FiveM External
// Mimari: Reader thread (Memory -> World -> Snapshot), Aim thread (Snapshot -> SendInput),
// Render thread (Overlay + Menu, ana thread'de calisir cunku Win32 mesaj donguyu burada).
// Tek temizlik yolu: hangi noktada basarisiz olursa olsun ayni "Shutdown" fonksiyonuna duser.

#include <windows.h>
#include <atomic>
#include <thread>
#include <chrono>
#include <mutex>

#include "core/Memory.h"
#include "core/Offsets.h"
#include "core/Snapshot.h"
#include "core/Log.h"
#include "game/World.h"
#include "features/Aimbot.h"
#include "features/ESP.h"
#include "config/Config.h"
#include "config/Lang.h"
#include "render/Overlay.h"
#include "render/Menu.h"

namespace {
    std::atomic<bool> g_running{ true };

    // Reader ve aim/render thread'leri arasinda cift tamponlu, kilitli paylasim.
    // Kucuk veri (birkac yuz oyuncu) icin mutex yeterli, lock-free'ye gerek yok.
    std::mutex g_snapMutex;
    Snapshot g_latestSnapshot;

    void ReaderThread(Memory& mem, const Offsets& off) {
        World world(mem, off);
        while (g_running.load()) {
            if (!mem.Alive()) {
                Log::Write("hedef process kapandi, reader thread duruyor");
                g_running.store(false);
                break;
            }
            Snapshot snap = world.Capture();
            {
                std::lock_guard<std::mutex> lock(g_snapMutex);
                g_latestSnapshot = std::move(snap);
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(8)); // ~120 Hz okuma
        }
    }

    Snapshot GetSnapshotCopy() {
        std::lock_guard<std::mutex> lock(g_snapMutex);
        return g_latestSnapshot;
    }
}

int main() {
    Config cfg;
    {
        std::string err;
        if (!Config::Load(cfg, "furi_config.json", err)) {
            Log::Write("config yuklenemedi, varsayilan kullaniliyor: " + err);
        }
    }
    Lang::SetLanguage(cfg.language);

    Memory mem;
    {
        std::string err;
        if (!mem.Attach(cfg.processName, g_off.ExpectedImageSize, err)) {
            Log::Write("Memory::Attach basarisiz: " + err);
            MessageBoxA(nullptr, err.c_str(), "Furi - baglanilamadi", MB_ICONERROR);
            return 1;
        }
    }

    Overlay overlay;
    {
        std::string err;
        if (!overlay.Create(err)) {
            Log::Write("Overlay::Create basarisiz: " + err);
            MessageBoxA(nullptr, err.c_str(), "Furi - overlay hatasi", MB_ICONERROR);
            return 1;
        }
    }
    overlay.SetStreamproof(cfg.streamproof);

    Aimbot aimbot(cfg);
    ESP esp(cfg);
    Menu menu(cfg);

    std::thread reader(ReaderThread, std::ref(mem), std::cref(g_off));

    // Ana thread: Win32 mesaj donguyu + ImGui render + aim mantigi (giris uretimi tek yerden, cakisma olmasin diye).
    bool menuKeyWasDown = false;
    while (g_running.load()) {
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
            if (msg.message == WM_QUIT) g_running.store(false);
        }
        if (!g_running.load()) break;

        if (!mem.Alive()) { Log::Write("process kapandi, cikiliyor"); break; }

        bool menuKeyDown = (GetAsyncKeyState(cfg.menuKey) & 0x8000) != 0;
        if (menuKeyDown && !menuKeyWasDown) menu.visible = !menu.visible;
        menuKeyWasDown = menuKeyDown;

        if (!overlay.FitToProcess(mem.Pid())) {
            std::this_thread::sleep_for(std::chrono::milliseconds(200));
            continue; // hedef pencere henuz yok veya minimize, tekrar dene
        }

        Snapshot snap = GetSnapshotCopy();

        // Aimbot: menu acikken aim tetiklenmez (kaza ile yon degismesin).
        if (!menu.visible) {
            bool aimKeyDown = (GetAsyncKeyState(cfg.aimKey) & 0x8000) != 0;
            static bool aimToggled = false;
            if (cfg.aimToggleMode) {
                static bool prevDown = false;
                if (aimKeyDown && !prevDown) aimToggled = !aimToggled;
                prevDown = aimKeyDown;
            }
            bool shouldAim = cfg.aimToggleMode ? aimToggled : aimKeyDown;

            if (shouldAim && GetForegroundWindow() == overlay.TargetWindow()) {
                // localYawPitch kaynagi UNSET oldugundan (kamera/ped rotasyon offseti yok),
                // su an icin (0,0) kullanilir - bu demektir ki Offsets dolana kadar
                // ComputeAimDelta zaten snap.valid=false sebebiyle nullopt doner.
                auto delta = aimbot.ComputeAimDelta(snap, { 0.f, 0.f }, 1.f / 120.f);
                if (delta) {
                    // Offset gelince: delta'yi gercek yaw/pitch'e cevirip SendInput ile fare hareketi uret.
                }
            }
        }

        if (!overlay.BeginFrame()) { std::this_thread::sleep_for(std::chrono::milliseconds(16)); continue; }

        menu.Draw(g_off);

        if (cfg.espEnabled) {
            auto boxes = esp.BuildBoxes(snap, static_cast<float>(overlay.Width()), static_cast<float>(overlay.Height()));
            // Gercek ImGui::GetBackgroundDrawList() cizimleri burada yapilir (kutu, isim, bar).
            // Su an snap.valid daima false oldugundan (Offsets UNSET), boxes hep bos donuyor.
            (void)boxes;
        }

        overlay.EndFrame();
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }

    // --- Tek temizlik yolu: basarili cikis da, hata ile cikis da buraya duser ---
    g_running.store(false);
    if (reader.joinable()) reader.join();
    overlay.Destroy();

    std::string err;
    if (!Config::Save(cfg, "furi_config.json", err)) {
        Log::Write("config kaydedilemedi: " + err);
    }

    return 0;
}
