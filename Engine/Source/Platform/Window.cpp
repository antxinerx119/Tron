#include "Platform/Window.hpp"
#include "Core/Input.hpp"
#include <windowsx.h>

namespace Tron
{
    Window::~Window()
    {
        if (m_hwnd) DestroyWindow(m_hwnd);
    }

    bool Window::Create(const wchar_t* title, int width, int height, Input* input)
    {
        m_instance = GetModuleHandle(nullptr);
        m_input = input;
        m_width = width;
        m_height = height;

        WNDCLASSEX wc {};
        wc.cbSize = sizeof(wc);
        wc.style = CS_HREDRAW | CS_VREDRAW;
        wc.lpfnWndProc = WindowProc;
        wc.hInstance = m_instance;
        wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
        wc.lpszClassName = L"TronWindowClass";
        RegisterClassEx(&wc);

        RECT rect {0, 0, width, height};
        AdjustWindowRect(&rect, WS_OVERLAPPEDWINDOW, FALSE);

        m_hwnd = CreateWindowEx(
            0, wc.lpszClassName, title, WS_OVERLAPPEDWINDOW,
            CW_USEDEFAULT, CW_USEDEFAULT,
            rect.right - rect.left, rect.bottom - rect.top,
            nullptr, nullptr, m_instance, this
        );

        if (!m_hwnd) return false;
        ShowWindow(m_hwnd, SW_SHOW);
        UpdateWindow(m_hwnd);
        return true;
    }

    bool Window::PumpMessages()
    {
        MSG msg {};
        while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
        {
            if (msg.message == WM_QUIT) return false;
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
        return true;
    }

    HWND Window::Handle() const noexcept { return m_hwnd; }
    int Window::Width() const noexcept { return m_width; }
    int Window::Height() const noexcept { return m_height; }

    LRESULT CALLBACK Window::WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
    {
        Window* self = nullptr;
        if (msg == WM_NCCREATE)
        {
            auto* cs = reinterpret_cast<CREATESTRUCT*>(lParam);
            self = static_cast<Window*>(cs->lpCreateParams);
            SetWindowLongPtr(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
            self->m_hwnd = hwnd;
        }
        else
        {
            self = reinterpret_cast<Window*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
        }

        return self ? self->HandleMessage(msg, wParam, lParam)
                    : DefWindowProc(hwnd, msg, wParam, lParam);
    }

    LRESULT Window::HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam)
    {
        switch (msg)
        {
            case WM_DESTROY:
                PostQuitMessage(0);
                return 0;

            case WM_KEYDOWN:
            case WM_SYSKEYDOWN:
                if (m_input) m_input->SetKey(static_cast<std::uint32_t>(wParam), true);
                return 0;

            case WM_KEYUP:
            case WM_SYSKEYUP:
                if (m_input) m_input->SetKey(static_cast<std::uint32_t>(wParam), false);
                return 0;

            case WM_LBUTTONDOWN:
                if (m_input) m_input->SetMouseButton(0, true);
                SetCapture(m_hwnd);
                return 0;

            case WM_LBUTTONUP:
                if (m_input) m_input->SetMouseButton(0, false);
                ReleaseCapture();
                return 0;

            case WM_MOUSEMOVE:
            {
                POINT p {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                if (m_hasMousePosition && m_input)
                    m_input->AddMouseDelta(float(p.x - m_lastMouse.x), float(p.y - m_lastMouse.y));
                m_lastMouse = p;
                m_hasMousePosition = true;
                return 0;
            }

            case WM_SIZE:
                m_width = LOWORD(lParam);
                m_height = HIWORD(lParam);
                return 0;
        }
        return DefWindowProc(m_hwnd, msg, wParam, lParam);
    }
}
