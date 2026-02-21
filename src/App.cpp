#include "App.h"
#include <format>

App::App(const AppConfig &config) : m_config(config) {}

int App::Run() {
  if (!m_window.Create(m_config.window))
    return -1;

  Init();
  Load();

  auto lastTime = Clock::now();
  auto fpsTime = lastTime;
  uint64_t fpsFrames = 0;

  while (m_window.ProcessMessages()) {
    auto now = Clock::now();
    m_deltaTime = std::chrono::duration<float>(now - lastTime).count();
    lastTime = now;
    m_elapsedTime += m_deltaTime;
    m_frameCount++;
    fpsFrames++;

    float fpsDelta = std::chrono::duration<float>(now - fpsTime).count();
    if (fpsDelta >= 1.0f) {
      float fps = static_cast<float>(fpsFrames) / fpsDelta;
      auto title =
          std::format(L"{} | FPS: {:.0f} | {}x{}", m_config.window.title, fps,
                      m_window.GetWidth(), m_window.GetHeight());
      m_window.SetTitle(title);
      fpsFrames = 0;
      fpsTime = now;
    }

    if (!m_window.IsMinimized())
      Update();
  }

  Shutdown();
  m_window.Destroy();
  return 0;
}
