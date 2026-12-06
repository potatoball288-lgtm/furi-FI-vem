#pragma once
#include "../config/Config.h"
#include "../core/Offsets.h"

// Cizimi ImGui ile yapar, Overlay::BeginFrame/EndFrame arasinda cagrilir.
// Aimbot/ESP gercek verisi Offsets dolana kadar yoktur; menu bunu gizlemez,
// ilgili alanlarda "OFFSET EKSIK: <isim>" yazar.
class Menu {
public:
    explicit Menu(Config& cfg) : cfg_(cfg) {}

    bool visible = false; // menuKey ile main.cpp tarafindan degistirilir

    void Draw(const Offsets& off);

private:
    void DrawSidebar();
    void DrawAimbotTab(const Offsets& off);
    void DrawVisualsTab(const Offsets& off);
    void DrawPlayersTab();
    void DrawVehiclesTab();
    void DrawMiscTab();
    void DrawConfigsTab();
    void DrawSettingsTab();

    Config& cfg_;
    int activeTab_ = 0;
    char searchBuf_[128] = "";
};
