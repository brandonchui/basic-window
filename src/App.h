#pragma once

#include "Window.h"
#include <chrono>
#include <cstdint>

struct AppConfig {
  WindowConfig window;
};

class App {
public:
  explicit App(const AppConfig &config = {});
  virtual ~App() = default;

  App(const App &) = delete;
  App &operator=(const App &) = delete;

  int Run();

protected:
  virtual void Init() = 0;
  virtual void Load() = 0;
  virtual void Update() = 0;
  virtual void Shutdown() = 0;

  HWND GetHwnd() const { return m_window.GetHandle(); }
  int32_t GetWidth() const { return m_window.GetWidth(); }
  int32_t GetHeight() const { return m_window.GetHeight(); }
  float GetAspectRatio() const { return m_window.GetAspectRatio(); }
  bool IsMinimized() const { return m_window.IsMinimized(); }

  float GetDeltaTime() const { return m_deltaTime; }
  float GetElapsedTime() const { return m_elapsedTime; }
  uint64_t GetFrameCount() const { return m_frameCount; }

private:
  Window m_window;
  AppConfig m_config;

  float m_deltaTime = 0.0f;
  float m_elapsedTime = 0.0f;
  uint64_t m_frameCount = 0;

  using Clock = std::chrono::high_resolution_clock;
  using TimePoint = Clock::time_point;
};
