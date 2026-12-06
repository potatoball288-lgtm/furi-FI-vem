#pragma once
#include <string>
#include <unordered_map>

// Kullanim: Lang::T("aimbot.fov") -> aktif dile gore metin.
namespace Lang {
    void SetLanguage(const std::string& code); // "tr" | "en"
    const std::string& T(const std::string& key);
}
