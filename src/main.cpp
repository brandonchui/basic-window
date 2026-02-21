#include "App.h"
#include <DirectXMath.h>
#include <directx/d3d12.h>
#include <directx/d3dx12.h>
#include <dxcapi.h>
#include <dxgi1_5.h>
#include <filesystem>
#include <fstream>
#include <wrl/client.h>

// Basic Window
class Basic : public App {
public:
  using App::App;

protected:
  // Runs once at startup.
  void Init() override {
    // TODO
  }

  // Runs once after Init(), guaranteed core systems are ready.
  void Load() override {
    // TODO
  }

  // Per frame loop
  void Update() override {
    // TODO
  }

  // Cleanup
  void Shutdown() override {
    // TODO
  }
};

// Main Function
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {
  AppConfig cfg;
  cfg.window.title = L"Basic Window";
  cfg.window.width = 1280;
  cfg.window.height = 720;
  cfg.window.darkMode = true;
  cfg.window.resizable = true;

  Basic app(cfg);
  return app.Run();
}
