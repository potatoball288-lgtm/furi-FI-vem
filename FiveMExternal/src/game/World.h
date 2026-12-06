#pragma once
#include "../core/Memory.h"
#include "../core/Offsets.h"
#include "../core/Snapshot.h"

// Offsetler UNSET oldugu surece Capture() valid=false doner ve hicbir sey uydurmaz.
// Offsets doldurulunca buradaki govde, dump'taki gercek zincire gore yazilacak.
class World {
public:
    World(const Memory& mem, const Offsets& off) : mem_(mem), off_(off) {}

    // Eksik offsetleri (bu ozellik icin gerekli olanlari) liste olarak doner.
    std::string MissingForCapture() const;

    // Su an icin: gerekli offsetler UNSET oldugundan snapshot.valid=false doner.
    // Offsetler girilince: WorldPtrRva -> dunya -> ped listesi -> her ped icin pozisyon/can/zirh
    // ve view matrix okuma zinciri burada yazilacak, Memory::ReadBytes disinda dogrudan
    // ReadProcessMemory cagrisi YAPILMAYACAK (tum dogrulamalar Memory uzerinden gecer).
    Snapshot Capture() const;

private:
    const Memory& mem_;
    const Offsets& off_;
};
