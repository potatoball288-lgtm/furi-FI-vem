# Furi - FiveM External

## Durum (durust ozet)

Tamamlanan ve gercekten dogrulanan kisimlar:
- `game/Math.h` - world-to-screen, acilar, smoothing, prediction. `src/tests/test_math.cpp` ile
  Linux'ta g++ kullanilarak gercekten derlendi ve calistirildi, 14/14 test gecti.
- `core/Memory.*`, `core/Scanner.*`, `core/Log.*` - tam yazildi, Windows API'leri kullandigi icin
  bu ortamda (Linux, ag kapali) derlenemedi, sadece gozden gecirildi.
- `config/Config.*`, `config/Lang.*`, `render/Overlay.*`, `render/Menu.*` - tam yazildi, ayni sekilde
  Windows + ImGui + nlohmann/json gerektirdigi icin burada derlenemedi.
- `features/Aimbot.*`, `features/ESP.*` - mantik tam, Linux'ta platform-bagimsiz kisimlari derlendi.
- `features/Players.*`, `features/Vehicles.*`, `features/Misc.*` - arayuzler tam, govdeler oyun
  offset'i gelene kadar bilerek "OFFSET EKSIK" ile reddediyor, boyle gorunmemis bir sey yazmiyor.
- `game/World.*` - zincir (dunya -> ped listesi -> pozisyon/can) offset gelmeden yazilamaz,
  su an `Capture()` her zaman `valid=false` donuyor. Bu yuzden Aimbot/ESP de su an pratikte
  veri uretmiyor, ama kod yapisi offset girilince calisacak sekilde hazir.

**Hicbir offset, pattern veya struct ofseti uydurulmadi.** `src/core/Offsets.h` icindeki her
deger `std::nullopt` (UNSET). `patterns.json.example` da ayni sekilde bos.

## Derleme (Windows, bu ortamda yapilamadi)

1. Visual Studio 2022 (Desktop C++ ile), Windows 11 SDK, CMake 3.20+.
2. `third_party/imgui/` icine Dear ImGui'yi (docking veya master, DX11+Win32 backend dosyalariyla) koy.
3. `third_party/nlohmann/json.hpp` dosyasini koy.
4. ```
   cmake -S . -B build -G "Visual Studio 17 2022" -A x64
   cmake --build build --config Release
   ```
5. `build/Release/furi.exe` ve `build/Release/furi_tests.exe` olusur.

## Ilk calistirmadan once

1. FiveM'i ac, oyuna gir.
2. `src/core/Offsets.h` icindeki degerleri doldur VEYA `patterns.json.example`'i `patterns.json`
   yapip gercek AOB pattern'leri gir (bunlari bana dump/IDA/Ghidra ciktisi olarak ver, ben
   dolduraym; kendi basina bulacaksan: `game/World.cpp` icindeki yorumlar hangi zincirin
   gerekli oldugunu anlatiyor).
3. `Offsets.ExpectedImageSize` degerini gercek `FiveM_GTAProcess.exe` SizeOfImage degeriyle
   dogrula (System Informer / PE-bear ile bakilabilir), yoksa Memory::Attach reddeder.
4. `furi_config.json` ilk calistirmada otomatik olusur, sonrasinda duzenlenebilir.

## Oyunda dogrulanmasi gerekenler

- View matrix duzeni (row/column-major) - `game/Math.h` icinde `rowMajor` bayragi var, yanlissa
  ESP kutulari ekranda yanlis yerde cikar, bunu ilk test ettiginde kontrol et.
- Ped listesi chunk yapisi ve stride - `Offsets.PedListStride` yanlissa pointer okumalari
  copleri okur, `Memory::PlausiblePtr` bunu buyuk olcude filtreler ama garanti degildir.
- Takim/online-offline ayrimi icin hangi alanin kullanilacagi hic belli degil, dump'ta
  bulunca `Offsets.PedTeamOff` ve `Snapshot::isOnline` kaynagini guncelle.
- Hiz vektoru (prediction icin) Snapshot'ta yok, eklenmesi gerekiyor.

## Eksik girdilerin tam listesi

`Offsets::Missing()` calistirinca eksik olan her alani tek satirda yazdirir (menude de
"OFFSET EKSIK: <isim>" seklinde gorunur). Ozetle: FiveM build numarasi, dunya/ped listesi
pointer zinciri, view matrix ofseti, ped pozisyon/can/zirh ofsetleri, kemik matrisi, arac
pozisyon/kilit/motor ofsetleri. Bunlarin hicbiri bu depoda tahmini olarak girilmedi.

## En hizli dogrulama adimi

1. cs2-dumper benzeri bir arac yoksa: IDA/Ghidra'da `FiveM_GTAProcess.exe` icinde bilinen bir
   string'e (ornegin bir hata mesaji) xref yap, oradan ilgili fonksiyona in.
2. Present/EndScene hook'u zaten calisir durumda (`render/Overlay.cpp`), bu sayede ImGui
   uzerinden adres/pointer degerlerini canli gorebilecek bir "debug" paneli eklemek
   (Offsets dolmadan once) ilk adim olarak faydali olur - istersen bunu da yazarim.
