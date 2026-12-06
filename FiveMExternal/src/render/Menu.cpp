#include "Menu.h"
#include "../config/Lang.h"
#include "imgui.h"
#include <cstring>

namespace {
    const char* kTabKeys[] = { "tab.aimbot", "tab.visuals", "tab.players", "tab.vehicles", "tab.misc", "tab.configs", "tab.settings" };
    constexpr int kTabCount = 7;

    bool MatchesSearch(const char* label, const char* query) {
        if (query[0] == '\0') return true;
        std::string l = label, q = query;
        for (auto& c : l) c = static_cast<char>(tolower(c));
        for (auto& c : q) c = static_cast<char>(tolower(c));
        return l.find(q) != std::string::npos;
    }
}

void Menu::Draw(const Offsets& off) {
    if (!visible) return;

    ImGui::SetNextWindowSize(ImVec2(820, 520), ImGuiCond_FirstUseEver);
    ImGui::Begin("Furi", &visible, ImGuiWindowFlags_NoCollapse);

    ImGui::InputTextWithHint("##search", "Ara / Search", searchBuf_, sizeof(searchBuf_));
    ImGui::Separator();

    ImGui::BeginChild("sidebar", ImVec2(160, 0), true);
    DrawSidebar();
    ImGui::EndChild();

    ImGui::SameLine();
    ImGui::BeginChild("content", ImVec2(0, 0), true);
    switch (activeTab_) {
        case 0: DrawAimbotTab(off); break;
        case 1: DrawVisualsTab(off); break;
        case 2: DrawPlayersTab(); break;
        case 3: DrawVehiclesTab(); break;
        case 4: DrawMiscTab(); break;
        case 5: DrawConfigsTab(); break;
        case 6: DrawSettingsTab(); break;
    }
    ImGui::EndChild();

    ImGui::End();
}

void Menu::DrawSidebar() {
    for (int i = 0; i < kTabCount; ++i) {
        const std::string& label = Lang::T(kTabKeys[i]);
        if (!MatchesSearch(label.c_str(), searchBuf_)) continue;
        if (ImGui::Selectable(label.c_str(), activeTab_ == i)) activeTab_ = i;
    }
}

void Menu::DrawAimbotTab(const Offsets& off) {
    ImGui::TextDisabled("%s", Lang::T("warn.silentaim").c_str());
    ImGui::Separator();

    ImGui::Checkbox(Lang::T("aimbot.enabled").c_str(), &cfg_.aimEnabled);
    ImGui::Checkbox("Toggle mode (kapaliysa: basili tut)", &cfg_.aimToggleMode);
    ImGui::SliderFloat(Lang::T("aimbot.fov").c_str(), &cfg_.aimFovDeg, 1.f, 30.f);
    ImGui::SliderFloat(Lang::T("aimbot.smoothx").c_str(), &cfg_.smoothingX, 1.f, 20.f);
    ImGui::SliderFloat(Lang::T("aimbot.smoothy").c_str(), &cfg_.smoothingY, 1.f, 20.f);
    ImGui::SliderFloat("Max Distance", &cfg_.maxDistance, 10.f, 500.f);

    const char* hitboxes[] = { "Head", "Neck", "Chest", "Pelvis" };
    ImGui::Combo(Lang::T("aimbot.hitbox").c_str(), &cfg_.hitbox, hitboxes, 4);

    const char* priorities[] = { "En yakin", "En dusuk can", "FOV merkezi" };
    ImGui::Combo(Lang::T("aimbot.priority").c_str(), &cfg_.priority, priorities, 3);

    ImGui::Checkbox(Lang::T("aimbot.visible").c_str(), &cfg_.visibleCheck);
    ImGui::Checkbox(Lang::T("aimbot.team").c_str(), &cfg_.teamCheck);
    ImGui::Checkbox("Prediction", &cfg_.predictionEnabled);

    ImGui::Separator();
    if (!off.PedPosition || !off.ViewMatrixOff) {
        ImGui::TextColored(ImVec4(1, 0.4f, 0.4f, 1), "%s: PedPosition / ViewMatrixOff", Lang::T("missing.offset").c_str());
    }
}

void Menu::DrawVisualsTab(const Offsets& off) {
    ImGui::Checkbox("ESP Enabled", &cfg_.espEnabled);
    ImGui::Checkbox(Lang::T("esp.box").c_str(), &cfg_.boxEsp);
    ImGui::SameLine(); ImGui::Checkbox("Full Box", &cfg_.fullBox);
    ImGui::Checkbox(Lang::T("esp.skeleton").c_str(), &cfg_.skeletonEsp);
    ImGui::Checkbox(Lang::T("esp.health").c_str(), &cfg_.healthBar);
    ImGui::SameLine(); ImGui::Checkbox("Armor Bar", &cfg_.armorBar);
    ImGui::Checkbox("Name", &cfg_.showName);
    ImGui::SameLine(); ImGui::Checkbox("ID", &cfg_.showId);
    ImGui::SameLine(); ImGui::Checkbox("Distance", &cfg_.showDistance);
    ImGui::Checkbox("Weapon Name", &cfg_.showWeapon);
    ImGui::Checkbox("Offscreen Arrows", &cfg_.offscreenArrows);
    ImGui::SameLine(); ImGui::Checkbox("Snaplines", &cfg_.snaplines);
    ImGui::Checkbox("Vehicle ESP", &cfg_.vehicleEsp);
    ImGui::SameLine(); ImGui::Checkbox("NPC ESP", &cfg_.npcEsp);
    ImGui::Checkbox("Radar", &cfg_.radar);

    ImGui::Separator();
    ImGui::ColorEdit4("Dusman Rengi", reinterpret_cast<float*>(&cfg_.colorEnemyBox), ImGuiColorEditFlags_NoInputs);
    ImGui::ColorEdit4("Takim Rengi", reinterpret_cast<float*>(&cfg_.colorTeamBox), ImGuiColorEditFlags_NoInputs);
    ImGui::ColorEdit4("FOV Daire Rengi", reinterpret_cast<float*>(&cfg_.colorFovCircle), ImGuiColorEditFlags_NoInputs);

    ImGui::Separator();
    if (!off.PedListOff || !off.ViewMatrixOff) {
        ImGui::TextColored(ImVec4(1, 0.4f, 0.4f, 1), "%s: PedListOff / ViewMatrixOff - ESP veri okuyamiyor", Lang::T("missing.offset").c_str());
    }
}

void Menu::DrawPlayersTab() {
    ImGui::Text("Oyuncu listesi, offsetler gelince dolacak.");
    ImGui::BeginTable("players", 5, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg);
    ImGui::TableSetupColumn("ID"); ImGui::TableSetupColumn("Isim");
    ImGui::TableSetupColumn("Mesafe"); ImGui::TableSetupColumn("Can"); ImGui::TableSetupColumn("Islem");
    ImGui::TableHeadersRow();
    ImGui::EndTable();
}

void Menu::DrawVehiclesTab() {
    ImGui::Text("Arac listesi ve islemleri, offsetler gelince dolacak.");
    ImGui::BeginDisabled();
    ImGui::Button("Unlock"); ImGui::SameLine();
    ImGui::Button("Repair"); ImGui::SameLine();
    ImGui::Button("Flip"); ImGui::SameLine();
    ImGui::Button("Color");
    ImGui::SliderFloat("Speed Multiplier (dikkatli kullan)", &cfg_.maxDistance, 1.f, 1.f); // placeholder deger baglanacak
    ImGui::EndDisabled();
}

void Menu::DrawMiscTab() {
    ImGui::TextColored(ImVec4(1, 0.8f, 0.2f, 1), "%s", Lang::T("warn.godmode").c_str());
    ImGui::BeginDisabled(); // offsetler gelene kadar gercek yazim yapilmaz
    ImGui::Checkbox("NoClip", &cfg_.aimToggleMode); // gercek alanlar offset gelince ayri config alanlarina baglanacak
    ImGui::Checkbox("GodMode", &cfg_.visibleCheck);
    ImGui::Checkbox("Infinite Stamina", &cfg_.teamCheck);
    ImGui::Checkbox("Super Jump", &cfg_.predictionEnabled);
    ImGui::Checkbox("Freecam", &cfg_.fullBox);
    ImGui::Button("Teleport to Waypoint");
    ImGui::InputText("Spoof Name", searchBuf_, sizeof(searchBuf_));
    ImGui::EndDisabled();
}

void Menu::DrawConfigsTab() {
    static char nameBuf[64] = "default";
    ImGui::InputText("Config adi", nameBuf, sizeof(nameBuf));
    if (ImGui::Button("Kaydet")) { /* main.cpp Config::Save cagirir */ }
    ImGui::SameLine();
    if (ImGui::Button("Yukle")) { /* main.cpp Config::Load cagirir */ }
}

void Menu::DrawSettingsTab() {
    static const char* langs[] = { "tr", "en" };
    static int langIdx = 0;
    if (ImGui::Combo("Dil / Language", &langIdx, langs, 2)) {
        cfg_.language = langs[langIdx];
        Lang::SetLanguage(cfg_.language);
    }
    ImGui::Checkbox("Streamproof", &cfg_.streamproof);
    ImGui::Text("Menu tusu: VK code = 0x%X (kod icinde GetAsyncKeyState ile degistir)", cfg_.menuKey);
}
