#pragma once
#include "../core/Snapshot.h"
#include "../config/Config.h"
#include <optional>
#include <utility>

// Ayri thread'de calisir, sadece son Snapshot'i okur, Memory'ye dogrudan dokunmaz.
// Hedef secimi ve aci hesabi Math.h'deki saf fonksiyonlarla yapilir (test edilebilir).
class Aimbot {
public:
    explicit Aimbot(const Config& cfg) : cfg_(cfg) {}

    // localYawPitch: oyuncunun mevcut bakis acisi (derece). Degisecek yeni degeri doner.
    // Hicbir gecerli hedef yoksa nullopt doner (mouse hareketi uretilmez).
    // NOT: Hedef/local veri Snapshot'tan geldiginden, Offsets.PedPosition vb. UNSET oldugu surece
    // snapshot.valid=false olur ve bu fonksiyon hep nullopt doner - bu kasitli, uydurma veri uretilmez.
    std::optional<std::pair<float, float>> ComputeAimDelta(const Snapshot& snap, std::pair<float, float> localYawPitch, float dt) const;

private:
    const Config& cfg_;
};
