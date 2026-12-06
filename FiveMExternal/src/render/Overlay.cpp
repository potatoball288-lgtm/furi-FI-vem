#include "Overlay.h"
#include "../core/Log.h"
#include <dwmapi.h>

#include "imgui.h"
#include "imgui_impl_win32.h"
#include "imgui_impl_dx11.h"

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND, UINT, WPARAM, LPARAM);

namespace {
    LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
        if (ImGui_ImplWin32_WndProcHandler(hwnd, msg, wp, lp)) return true;
        if (msg == WM_DESTROY) { PostQuitMessage(0); return 0; }
        return DefWindowProcW(hwnd, msg, wp, lp);
    }

    struct FindCtx { DWORD pid; HWND result = nullptr; };
    BOOL CALLBACK EnumCb(HWND h, LPARAM lp) {
        auto* ctx = reinterpret_cast<FindCtx*>(lp);
        DWORD pid = 0;
        GetWindowThreadProcessId(h, &pid);
        if (pid == ctx->pid && IsWindowVisible(h) && GetWindow(h, GW_OWNER) == nullptr) {
            RECT r;
            if (GetClientRect(h, &r) && (r.right - r.left) > 200) {
                ctx->result = h;
                return FALSE;
            }
        }
        return TRUE;
    }
}

Overlay::~Overlay() { Destroy(); }

bool Overlay::Create(std::string& err) {
    WNDCLASSW wc{};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = L"FuriOverlayWnd";
    RegisterClassW(&wc);

    hwnd_ = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
        wc.lpszClassName, L"Furi Overlay", WS_POPUP,
        0, 0, 100, 100, nullptr, nullptr, wc.hInstance, nullptr);

    if (!hwnd_) { err = "overlay penceresi olusturulamadi"; return false; }

    // Renk anahtari: siyah tamamen seffaf sayilir (ImGui arka planini siyah birakiyoruz).
    SetLayeredWindowAttributes(hwnd_, RGB(0, 0, 0), 0, LWA_COLORKEY);
    ShowWindow(hwnd_, SW_SHOWNA);

    if (!CreateDeviceResources(err)) return false;

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsDark();
    if (!ImGui_ImplWin32_Init(hwnd_)) { err = "ImGui Win32 init basarisiz"; return false; }
    if (!ImGui_ImplDX11_Init(device_, context_)) { err = "ImGui DX11 init basarisiz"; return false; }
    imguiInit_ = true;

    return true;
}

void Overlay::Destroy() {
    if (imguiInit_) {
        ImGui_ImplDX11_Shutdown();
        ImGui_ImplWin32_Shutdown();
        ImGui::DestroyContext();
        imguiInit_ = false;
    }
    ReleaseDeviceResources();
    if (hwnd_) { DestroyWindow(hwnd_); hwnd_ = nullptr; }
}

bool Overlay::CreateDeviceResources(std::string& err) {
    DXGI_SWAP_CHAIN_DESC desc{};
    desc.BufferCount = 2;
    desc.BufferDesc.Width = 100;
    desc.BufferDesc.Height = 100;
    desc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    desc.BufferDesc.RefreshRate.Numerator = 60;
    desc.BufferDesc.RefreshRate.Denominator = 1;
    desc.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;
    desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    desc.OutputWindow = hwnd_;
    desc.SampleDesc.Count = 1;
    desc.Windowed = TRUE;
    desc.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

    D3D_FEATURE_LEVEL level;
    UINT flags = 0;
#ifdef _DEBUG
    flags |= D3D11_CREATE_DEVICE_DEBUG;
#endif
    HRESULT hr = D3D11CreateDeviceAndSwapChain(
        nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, flags, nullptr, 0,
        D3D11_SDK_VERSION, &desc, &swapChain_, &device_, &level, &context_);

    if (FAILED(hr)) { err = "D3D11CreateDeviceAndSwapChain basarisiz (hr=" + std::to_string(hr) + ")"; return false; }

    ID3D11Texture2D* backBuffer = nullptr;
    swapChain_->GetBuffer(0, IID_PPV_ARGS(&backBuffer));
    if (!backBuffer) { err = "back buffer alinamadi"; return false; }
    device_->CreateRenderTargetView(backBuffer, nullptr, &rtv_);
    backBuffer->Release();

    width_ = 100; height_ = 100;
    return true;
}

void Overlay::ReleaseDeviceResources() {
    if (rtv_) { rtv_->Release(); rtv_ = nullptr; }
    if (swapChain_) { swapChain_->Release(); swapChain_ = nullptr; }
    if (context_) { context_->Release(); context_ = nullptr; }
    if (device_) { device_->Release(); device_ = nullptr; }
}

bool Overlay::ResizeIfNeeded(int w, int h) {
    if (w == width_ && h == height_) return true;
    if (!swapChain_) return false;

    // Cihaz kaybinda ImGui ve RTV yeniden kurulur; burada sadece boyut degisimini ele aliyoruz.
    if (rtv_) { rtv_->Release(); rtv_ = nullptr; }

    HRESULT hr = swapChain_->ResizeBuffers(0, w, h, DXGI_FORMAT_UNKNOWN, 0);
    if (FAILED(hr)) {
        Log::Write("ResizeBuffers basarisiz, hr=" + std::to_string(hr));
        return false;
    }

    ID3D11Texture2D* backBuffer = nullptr;
    swapChain_->GetBuffer(0, IID_PPV_ARGS(&backBuffer));
    if (!backBuffer) return false;
    device_->CreateRenderTargetView(backBuffer, nullptr, &rtv_);
    backBuffer->Release();

    width_ = w; height_ = h;
    return true;
}

bool Overlay::FitToProcess(DWORD pid) {
    FindCtx ctx{ pid };
    EnumWindows(EnumCb, reinterpret_cast<LPARAM>(&ctx));
    if (!ctx.result) return false;
    targetHwnd_ = ctx.result;

    RECT cr;
    POINT tl{ 0, 0 };
    if (!GetClientRect(targetHwnd_, &cr) || !ClientToScreen(targetHwnd_, &tl)) return false;
    int w = cr.right - cr.left, h = cr.bottom - cr.top;
    if (w <= 0 || h <= 0) return false;

    SetWindowPos(hwnd_, HWND_TOPMOST, tl.x, tl.y, w, h, SWP_NOACTIVATE | SWP_SHOWWINDOW);
    return ResizeIfNeeded(w, h);
}

bool Overlay::SetStreamproof(bool enabled) {
    if (!hwnd_) return false;
    // WDA_EXCLUDEFROMCAPTURE Windows 10 2004+ gerektirir. Eski surumde WDA_MONITOR'a duser (daha az gizli).
    DWORD affinity = enabled ? WDA_EXCLUDEFROMCAPTURE : WDA_NONE;
    return SetWindowDisplayAffinity(hwnd_, affinity) != 0;
}

bool Overlay::BeginFrame() {
    if (!rtv_) return false;
    float clear[4] = { 0, 0, 0, 0 }; // tam seffaf siyah, renk anahtariyla gorunmez
    context_->OMSetRenderTargets(1, &rtv_, nullptr);
    context_->ClearRenderTargetView(rtv_, clear);

    ImGui_ImplDX11_NewFrame();
    ImGui_ImplWin32_NewFrame();
    ImGui::NewFrame();
    return true;
}

void Overlay::EndFrame() {
    ImGui::Render();
    ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
    swapChain_->Present(1, 0);
}
