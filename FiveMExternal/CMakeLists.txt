cmake_minimum_required(VERSION 3.20)
project(FiveMExternal LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- Bagimliliklar -----------------------------------------------------
# Bu depoda yok, elle ekle:
#   third_party/imgui/            (imgui.h/.cpp, backends/imgui_impl_dx11.*, imgui_impl_win32.*)
#   third_party/nlohmann/json.hpp
set(IMGUI_DIR ${CMAKE_SOURCE_DIR}/third_party/imgui)
set(JSON_DIR  ${CMAKE_SOURCE_DIR}/third_party/nlohmann)

if(NOT EXISTS ${IMGUI_DIR}/imgui.h)
    message(WARNING "ImGui bulunamadi: ${IMGUI_DIR} - third_party/imgui altina ekle")
endif()
if(NOT EXISTS ${JSON_DIR}/json.hpp)
    message(WARNING "nlohmann/json bulunamadi: ${JSON_DIR} - third_party/nlohmann altina ekle")
endif()

file(GLOB IMGUI_SOURCES
    ${IMGUI_DIR}/*.cpp
    ${IMGUI_DIR}/backends/imgui_impl_dx11.cpp
    ${IMGUI_DIR}/backends/imgui_impl_win32.cpp
)

# --- Ana calisabilir dosya ----------------------------------------------
add_executable(furi
    src/main.cpp
    src/core/Memory.cpp
    src/core/Scanner.cpp
    src/core/Log.cpp
    src/game/World.cpp
    src/features/Aimbot.cpp
    src/features/ESP.cpp
    src/features/Players.cpp
    src/features/Vehicles.cpp
    src/features/Misc.cpp
    src/render/Overlay.cpp
    src/render/Menu.cpp
    src/config/Config.cpp
    src/config/Lang.cpp
    ${IMGUI_SOURCES}
)

target_include_directories(furi PRIVATE
    src
    ${IMGUI_DIR}
    ${IMGUI_DIR}/backends
    ${JSON_DIR}/..
)

target_compile_definitions(furi PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN UNICODE _UNICODE)
target_link_libraries(furi PRIVATE d3d11 dxgi d3dcompiler user32 gdi32 dwmapi)

if(MSVC)
    target_compile_options(furi PRIVATE /W4 /permissive-)
endif()

# --- Birim testleri (oyunsuz, saf fonksiyonlar) -------------------------
add_executable(furi_tests
    src/tests/test_math.cpp
)
target_include_directories(furi_tests PRIVATE src)
if(MSVC)
    target_compile_options(furi_tests PRIVATE /W4 /permissive-)
endif()
