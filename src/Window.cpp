#include "Window.h"

#ifndef DWMWA_USE_IMMERSIVE_DARK_MODE
#define DWMWA_USE_IMMERSIVE_DARK_MODE 20
#endif

// ────────────────────────────────────────────────────────────────
// Lifetime
// ────────────────────────────────────────────────────────────────

Window::~Window() { Destroy(); }

bool Window::Create(const WindowConfig &config) {
  m_hInstance = GetModuleHandle(nullptr);
  m_title = config.title;
  m_minWidth = config.minWidth;
  m_minHeight = config.minHeight;
  m_resizable = config.resizable;
  m_darkMode = config.darkMode;
  m_className = m_title + L"_WndClass";

  static bool dpiSet = false;
  if (!dpiSet) {
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    dpiSet = true;
  }

  WNDCLASSEXW wc{};
  wc.cbSize = sizeof(wc);
  wc.style = CS_HREDRAW | CS_VREDRAW;
  wc.lpfnWndProc = WndProc;
  wc.hInstance = m_hInstance;
  wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
  wc.hbrBackground = CreateSolidBrush(RGB(30, 30, 30));
  wc.lpszClassName = m_className.c_str();
  wc.hIcon = LoadIcon(nullptr, IDI_APPLICATION);
  wc.hIconSm = LoadIcon(nullptr, IDI_APPLICATION);

  if (!RegisterClassExW(&wc))
    return false;

  DWORD style = WS_OVERLAPPEDWINDOW;
  if (!m_resizable)
    style &= ~(WS_THICKFRAME | WS_MAXIMIZEBOX);

  RECT rc = {0, 0, config.width, config.height};
  AdjustWindowRect(&rc, style, FALSE);

  m_hwnd =
      CreateWindowExW(0, m_className.c_str(), m_title.c_str(), style,
                      CW_USEDEFAULT, CW_USEDEFAULT, rc.right - rc.left,
                      rc.bottom - rc.top, nullptr, nullptr, m_hInstance, this);

  if (!m_hwnd)
    return false;

  RECT client;
  GetClientRect(m_hwnd, &client);
  m_clientWidth = client.right;
  m_clientHeight = client.bottom;

  if (m_darkMode)
    ApplyDarkMode();
  if (config.centered)
    CenterOnScreen();

  ShowWindow(m_hwnd, SW_SHOW);
  UpdateWindow(m_hwnd);
  return true;
}

void Window::Destroy() {
  if (m_hwnd) {
    DestroyWindow(m_hwnd);
    m_hwnd = nullptr;
  }
  if (m_hInstance && !m_className.empty()) {
    UnregisterClassW(m_className.c_str(), m_hInstance);
    m_className.clear();
  }
}

// Msg pump
bool Window::ProcessMessages() {
  if (m_closed)
    return false;

  MSG msg{};
  while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
    if (msg.message == WM_QUIT) {
      m_closed = true;
      return false;
    }
    TranslateMessage(&msg);
    DispatchMessageW(&msg);
  }
  return !m_closed;
}

float Window::GetAspectRatio() const {
  if (m_clientHeight == 0)
    return 1.0f;
  return static_cast<float>(m_clientWidth) / static_cast<float>(m_clientHeight);
}

void Window::SetTitle(const std::wstring &title) {
  if (m_hwnd)
    SetWindowTextW(m_hwnd, title.c_str());
}

void Window::ToggleFullscreen() {
  if (!m_hwnd)
    return;

  DWORD style = static_cast<DWORD>(GetWindowLongW(m_hwnd, GWL_STYLE));

  if (!m_fullscreen) {
    GetWindowPlacement(m_hwnd, &m_savedPlacement);

    MONITORINFO mi = {sizeof(mi)};
    GetMonitorInfo(MonitorFromWindow(m_hwnd, MONITOR_DEFAULTTOPRIMARY), &mi);

    SetWindowLongW(m_hwnd, GWL_STYLE, style & ~WS_OVERLAPPEDWINDOW);
    SetWindowPos(m_hwnd, HWND_TOP, mi.rcMonitor.left, mi.rcMonitor.top,
                 mi.rcMonitor.right - mi.rcMonitor.left,
                 mi.rcMonitor.bottom - mi.rcMonitor.top,
                 SWP_NOOWNERZORDER | SWP_FRAMECHANGED);

    m_fullscreen = true;
  } else {
    SetWindowLongW(m_hwnd, GWL_STYLE, style | WS_OVERLAPPEDWINDOW);
    SetWindowPlacement(m_hwnd, &m_savedPlacement);
    SetWindowPos(m_hwnd, nullptr, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOOWNERZORDER |
                     SWP_FRAMECHANGED);

    m_fullscreen = false;
  }
}

// WndProc
LRESULT CALLBACK Window::WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
  Window *self = nullptr;

  if (msg == WM_NCCREATE) {
    auto cs = reinterpret_cast<CREATESTRUCTW *>(lp);
    self = static_cast<Window *>(cs->lpCreateParams);
    SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
    self->m_hwnd = hwnd;
  } else {
    self = reinterpret_cast<Window *>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
  }

  if (self)
    return self->HandleMsg(msg, wp, lp);
  return DefWindowProcW(hwnd, msg, wp, lp);
}

LRESULT Window::HandleMsg(UINT msg, WPARAM wp, LPARAM lp) {
  switch (msg) {

  case WM_CLOSE:
    m_closed = true;
    PostQuitMessage(0);
    return 0;

  case WM_SIZE: {
    m_clientWidth = LOWORD(lp);
    m_clientHeight = HIWORD(lp);
    m_minimized = (wp == SIZE_MINIMIZED);
    m_maximized = (wp == SIZE_MAXIMIZED);

    if (!m_resizing && m_resizeCallback && !m_minimized)
      m_resizeCallback(m_clientWidth, m_clientHeight);
    return 0;
  }

  case WM_ENTERSIZEMOVE:
    m_resizing = true;
    return 0;

  case WM_EXITSIZEMOVE:
    m_resizing = false;
    if (m_resizeCallback && !m_minimized)
      m_resizeCallback(m_clientWidth, m_clientHeight);
    return 0;

  case WM_GETMINMAXINFO: {
    auto *mmi = reinterpret_cast<MINMAXINFO *>(lp);
    mmi->ptMinTrackSize.x = m_minWidth;
    mmi->ptMinTrackSize.y = m_minHeight;
    return 0;
  }

  case WM_DPICHANGED: {
    auto *rect = reinterpret_cast<RECT *>(lp);
    SetWindowPos(m_hwnd, nullptr, rect->left, rect->top,
                 rect->right - rect->left, rect->bottom - rect->top,
                 SWP_NOZORDER | SWP_NOACTIVATE);
    return 0;
  }

  case WM_KEYDOWN:
    if (wp == VK_F11)
      ToggleFullscreen();
    if (wp == VK_ESCAPE && m_fullscreen)
      ToggleFullscreen();
    return 0;

  case WM_SYSCHAR:
    return 0;

  case WM_SYSKEYDOWN:
    if (wp == VK_RETURN)
      ToggleFullscreen();
    return DefWindowProcW(m_hwnd, msg, wp, lp);

  case WM_ERASEBKGND:
    return 1;

  default:
    break;
  }

  return DefWindowProcW(m_hwnd, msg, wp, lp);
}

void Window::ApplyDarkMode() {
  BOOL value = TRUE;
  DwmSetWindowAttribute(m_hwnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &value,
                        sizeof(value));
}

void Window::CenterOnScreen() {
  MONITORINFO mi = {sizeof(mi)};
  GetMonitorInfo(MonitorFromWindow(m_hwnd, MONITOR_DEFAULTTOPRIMARY), &mi);

  RECT rc;
  GetWindowRect(m_hwnd, &rc);

  int32_t winW = rc.right - rc.left;
  int32_t winH = rc.bottom - rc.top;
  int32_t monW = mi.rcWork.right - mi.rcWork.left;
  int32_t monH = mi.rcWork.bottom - mi.rcWork.top;

  SetWindowPos(m_hwnd, nullptr, mi.rcWork.left + (monW - winW) / 2,
               mi.rcWork.top + (monH - winH) / 2, 0, 0,
               SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
}
