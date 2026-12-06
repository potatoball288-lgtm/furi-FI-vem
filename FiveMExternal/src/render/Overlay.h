#pragma once
#include <windows.h>
#include <d3d11.h>
#include <string>

// Seffaf, topmost, tiklama gecirgen bir pencere acar ve hedef pencerenin
// client alanina oturtur. D3D11 kaynaklarini resize ve cihaz kaybinda yeniden kurar.
class Overlay {
public:
    ~Overlay();

    bool Create(std::string& err);
    void Destroy();

    // Hedef pencereyi bulur (process id'ye gore), overlay'i onun uzerine oturtur.
    // Bulunamazsa false doner, cagiran taraf tekrar dener.
    bool FitToProcess(DWORD pid);

    // Her frame: BeginFrame -> ImGui cizimleri -> EndFrame
    bool BeginFrame();
    void EndFrame();

    int Width() const { return width_; }
    int Height() const { return height_; }
    HWND TargetWindow() const { return targetHwnd_; }
    HWND OverlayWindow() const { return hwnd_; }
    ID3D11Device* Device() const { return device_; }
    ID3D11DeviceContext* Context() const { return context_; }

    // true ise OBS/Discord ekran yakalamalarindan gizlenmeye calisir (WDA_EXCLUDEFROMCAPTURE).
    // Windows surumune ve yakalama yontemine gore davranis degisebilir, bunu test et.
    bool SetStreamproof(bool enabled);

private:
    bool CreateDeviceResources(std::string& err);
    void ReleaseDeviceResources();
    bool ResizeIfNeeded(int w, int h);

    HWND hwnd_ = nullptr;
    HWND targetHwnd_ = nullptr;
    int width_ = 0, height_ = 0;

    IDXGISwapChain* swapChain_ = nullptr;
    ID3D11Device* device_ = nullptr;
    ID3D11DeviceContext* context_ = nullptr;
    ID3D11RenderTargetView* rtv_ = nullptr;

    bool imguiInit_ = false;
};
