#pragma once
#include <cstdint>
#include <optional>
#include <string>

// =====================================================================
// TUM DEGERLER BUILD'E BAGLI. HICBIRI UYDURULMADI - HEPSI UNSET (nullopt).
// Doldururken: Build alanina FiveM build numarasini, her alanin yorumuna
// hangi turde oldugunu (RVA / runtime VA / alan ofseti) yaz.
// nullopt = ayarlanmamis. 0 gercek bir deger olabilir, bu yuzden optional.
// =====================================================================

struct Offsets {
    std::string Build = "UNSET";               // ornek: "b2944" gibi FiveM/GTA build etiketi
    std::string ProcessName = "FiveM_GTAProcess.exe"; // gercek ad build'e gore degisebilir, dogrula
    std::optional<uint32_t> ExpectedImageSize;  // ana modul SizeOfImage (kimlik dogrulama icin)

    // --- Dunya / kamera -------------------------------------------------
    std::optional<uint64_t> WorldPtrRva;        // modul tabanindan dunya/replay interface pointer'ina RVA
    std::optional<uint32_t> ViewMatrixOff;      // kamera yapisi icinde float[16] view matrix ofseti
    std::optional<uint32_t> PedListOff;         // dunya -> ped/entity listesi
    std::optional<uint32_t> PedListCountOff;    // liste eleman sayisi
    std::optional<uint32_t> PedListStride;      // listede eleman boyutu

    // --- Ped / oyuncu alanlari -------------------------------------------
    std::optional<uint32_t> PedPosition;        // Vec3 float, dunya konumu
    std::optional<uint32_t> PedHealth;          // float veya int, dogrulanmali
    std::optional<uint32_t> PedArmor;
    std::optional<uint32_t> PedBoneMatrixArray; // iskelet icin kemik matrisi dizisi baslangici
    std::optional<uint32_t> PedTeamOff;         // FiveM genelde sunucu tarafli takim kavramini kullanir, kaynak dogrulanmali
    std::optional<uint32_t> PedWeaponHash;

    // --- Arac alanlari ----------------------------------------------------
    std::optional<uint32_t> VehiclePosition;
    std::optional<uint32_t> VehicleLockState;
    std::optional<uint32_t> VehicleEngineHealth;
    std::optional<uint32_t> VehicleModelHash;

    // Eksik olanlarin listesi (bos ise hepsi hazir)
    std::string Missing() const {
        std::string m;
        auto chk = [&](bool ok, const char* n) { if (!ok) { m += n; m += ' '; } };
        chk(ExpectedImageSize.has_value(),  "ExpectedImageSize");
        chk(WorldPtrRva.has_value(),        "WorldPtrRva");
        chk(ViewMatrixOff.has_value(),       "ViewMatrixOff");
        chk(PedListOff.has_value(),          "PedListOff");
        chk(PedListCountOff.has_value(),     "PedListCountOff");
        chk(PedListStride.has_value(),       "PedListStride");
        chk(PedPosition.has_value(),         "PedPosition");
        chk(PedHealth.has_value(),           "PedHealth");
        chk(PedArmor.has_value(),            "PedArmor");
        chk(PedBoneMatrixArray.has_value(),  "PedBoneMatrixArray");
        chk(PedTeamOff.has_value(),          "PedTeamOff");
        chk(PedWeaponHash.has_value(),       "PedWeaponHash");
        chk(VehiclePosition.has_value(),     "VehiclePosition");
        chk(VehicleLockState.has_value(),    "VehicleLockState");
        chk(VehicleEngineHealth.has_value(), "VehicleEngineHealth");
        chk(VehicleModelHash.has_value(),    "VehicleModelHash");
        return m;
    }
};

inline Offsets g_off{}; // <-- dump geldiginde burayi ya da patterns.json'u doldur
