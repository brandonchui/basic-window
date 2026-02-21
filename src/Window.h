#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#include <Windows.h>
#include <dwmapi.h>

#include <cstdint>
#include <functional>
#include <string>

struct WindowConfig {
  std::wstring title = L"Basic Window";
  int32_t width = 1280;
  int32_t height = 720;
  int32_t minWidth = 320;
  int32_t minHeight = 240;
  bool resizable = true;
  bool darkMode = true;
  bool centered = true;
};

class Window {
public:
  Window() = default;
  ~Window();

  Window(const Window &) = delete;
  Window &operator=(const Window &) = delete;

  bool Create(const WindowConfig &config = {});
  void Destroy();

  bool ProcessMessages();

  HWND GetHandle() const { return m_hwnd; }
  int32_t GetWidth() const { return m_clientWidth; }
  int32_t GetHeight() const { return m_clientHeight; }
  float GetAspectRatio() const;
  bool IsMinimized() const { return m_minimized; }
  bool IsMaximized() const { return m_maximized; }
  bool IsFullscreen() const { return m_fullscreen; }
  bool IsResizing() const { return m_resizing; }
  bool IsClosed() const { return m_closed; }

  void SetTitle(const std::wstring &title);
  void ToggleFullscreen();

  using ResizeCallback = std::function<void(int32_t width, int32_t height)>;
  void OnResize(ResizeCallback cb) { m_resizeCallback = std::move(cb); }

private:
  static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp);
  LRESULT HandleMsg(UINT msg, WPARAM wp, LPARAM lp);

  void ApplyDarkMode();
  void CenterOnScreen();

  HWND m_hwnd = nullptr;
  HINSTANCE m_hInstance = nullptr;
  std::wstring m_title;
  std::wstring m_className;

  int32_t m_clientWidth = 0;
  int32_t m_clientHeight = 0;
  int32_t m_minWidth = 320;
  int32_t m_minHeight = 240;

  bool m_resizable = true;
  bool m_darkMode = true;
  bool m_fullscreen = false;
  bool m_minimized = false;
  bool m_maximized = false;
  bool m_resizing = false;
  bool m_closed = false;

  WINDOWPLACEMENT m_savedPlacement = {sizeof(WINDOWPLACEMENT)};

  ResizeCallback m_resizeCallback;
};
