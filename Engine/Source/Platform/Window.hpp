#pragma once
#include "Core/Export.hpp"
#include <Windows.h>
#include <string>

namespace Tron
{
    class Input;

    class TRON_API Window
    {
    public:
        Window() = default;
        ~Window();

        bool Create(const wchar_t* title, int width, int height, Input* input);
        bool PumpMessages();
        [[nodiscard]] HWND Handle() const noexcept;
        [[nodiscard]] int Width() const noexcept;
        [[nodiscard]] int Height() const noexcept;

    private:
        static LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
        LRESULT HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam);

        HWND m_hwnd {nullptr};
        HINSTANCE m_instance {nullptr};
        Input* m_input {nullptr};
        int m_width {1280};
        int m_height {720};
        POINT m_lastMouse {};
        bool m_hasMousePosition {false};
    };
}
