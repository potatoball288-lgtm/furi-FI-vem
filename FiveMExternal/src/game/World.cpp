#include "World.h"
#include "../core/Log.h"

std::string World::MissingForCapture() const {
    std::string m;
    if (!off_.WorldPtrRva)     m += "WorldPtrRva ";
    if (!off_.ViewMatrixOff)   m += "ViewMatrixOff ";
    if (!off_.PedListOff)      m += "PedListOff ";
    if (!off_.PedListCountOff) m += "PedListCountOff ";
    if (!off_.PedListStride)   m += "PedListStride ";
    if (!off_.PedPosition)     m += "PedPosition ";
    if (!off_.PedHealth)       m += "PedHealth ";
    return m;
}

Snapshot World::Capture() const {
    Snapshot snap;

    if (!mem_.Alive()) return snap;

    std::string missing = MissingForCapture();
    if (!missing.empty()) {
        // Her frame loglamak log dosyasini sisirir, bu yuzden burada loglanmiyor;
        // menu tarafinda "OFFSET EKSIK: ..." olarak zaten gosteriliyor.
        snap.valid = false;
        return snap;
    }

    // Offsetler girildiginde buraya gercek zincir yazilacak:
    //   auto worldSlot = mem_.ReadPtr(mem_.Base() + *off_.WorldPtrRva);
    //   ... ped listesi, her ped icin pozisyon/can/zirh, view matrix okuma ...
    // Su an icin tum offsetler UNSET oldugundan bu satira ulasilmaz.
    snap.valid = false;
    return snap;
}
