#include "Engine/Graphics/HPP/Direct3DRenderer.hpp"
#include "Game/Gameplay/HPP/TronGame.hpp"

#include <windows.h>

#pragma comment(lib, "user32.lib")

namespace
{
    bool mouseCaptured = false;

    void CaptureMouse(HWND window)
    {
        if (mouseCaptured)
            return;

        RECT clientArea;
        GetClientRect(window, &clientArea);
        POINT topLeft = {clientArea.left, clientArea.top};
        POINT bottomRight = {clientArea.right, clientArea.bottom};
        ClientToScreen(window, &topLeft);
        ClientToScreen(window, &bottomRight);

        RECT screenArea = {
            topLeft.x,
            topLeft.y,
            bottomRight.x,
            bottomRight.y
        };
        ClipCursor(&screenArea);
        while (ShowCursor(FALSE) >= 0)
        {
        }

        SetCursorPos(
            (screenArea.left + screenArea.right) / 2,
            (screenArea.top + screenArea.bottom) / 2
        );
        mouseCaptured = true;
    }

    void ReleaseMouse()
    {
        if (!mouseCaptured)
            return;

        ClipCursor(nullptr);
        while (ShowCursor(TRUE) < 0)
        {
        }
        mouseCaptured = false;
    }

    struct MouseDelta
    {
        float x {0.0F};
        float y {0.0F};
    };

    MouseDelta ReadMouseDelta(HWND window)
    {
        if (!mouseCaptured)
            return {};

        RECT clientArea;
        GetClientRect(window, &clientArea);
        POINT center = {
            (clientArea.left + clientArea.right) / 2,
            (clientArea.top + clientArea.bottom) / 2
        };
        ClientToScreen(window, &center);

        POINT mousePosition;
        GetCursorPos(&mousePosition);
        const MouseDelta delta {
            static_cast<float>(mousePosition.x - center.x),
            static_cast<float>(mousePosition.y - center.y)
        };
        SetCursorPos(center.x, center.y);
        return delta;
    }

    LRESULT CALLBACK WindowProcedure(
        HWND window,
        const UINT message,
        const WPARAM wParam,
        const LPARAM lParam
    )
    {
        if (message == WM_DESTROY)
        {
            ReleaseMouse();
            PostQuitMessage(0);
        }
        else if (message == WM_KEYDOWN && wParam == VK_ESCAPE)
            DestroyWindow(window);
        else
            return DefWindowProc(window, message, wParam, lParam);

        return 0;
    }
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int)
{
    WNDCLASS windowClass = {};
    windowClass.lpfnWndProc = WindowProcedure;
    windowClass.hInstance = instance;
    windowClass.lpszClassName = L"TronWindow";
    windowClass.hCursor = LoadCursor(nullptr, IDC_ARROW);
    RegisterClass(&windowClass);

    const DWORD style =
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    RECT rectangle = {
        0,
        0,
        static_cast<LONG>(Tron::ScreenWidth),
        static_cast<LONG>(Tron::ScreenHeight)
    };
    AdjustWindowRect(&rectangle, style, FALSE);

    HWND window = CreateWindow(
        windowClass.lpszClassName,
        L"TRON - Demo minimale",
        style,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        rectangle.right - rectangle.left,
        rectangle.bottom - rectangle.top,
        nullptr,
        nullptr,
        instance,
        nullptr
    );

    Tron::Direct3DRenderer renderer;
    if (!window || !renderer.Initialize(window))
        return 1;

    ShowWindow(window, SW_SHOW);

    Tron::TronGame game;
    game.Initialize();
    bool previousLeftButtonDown = false;

    LARGE_INTEGER frequency;
    LARGE_INTEGER previousTime;
    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&previousTime);

    MSG message = {};
    while (message.message != WM_QUIT)
    {
        if (PeekMessage(&message, nullptr, 0, 0, PM_REMOVE))
        {
            TranslateMessage(&message);
            DispatchMessage(&message);
            continue;
        }

        LARGE_INTEGER currentTime;
        QueryPerformanceCounter(&currentTime);
        const float deltaTime = static_cast<float>(
            currentTime.QuadPart - previousTime.QuadPart
        ) / static_cast<float>(frequency.QuadPart);
        previousTime = currentTime;

        const bool windowActive = GetForegroundWindow() == window;
        const bool wasPlaying =
            game.GetCurrentStateType() == Tron::GameStateType::Playing;
        if (wasPlaying && windowActive)
            CaptureMouse(window);
        else
            ReleaseMouse();

        const MouseDelta mouseDelta = ReadMouseDelta(window);
        POINT mousePosition;
        GetCursorPos(&mousePosition);
        ScreenToClient(window, &mousePosition);
        const bool insideWindow =
            mousePosition.x >= 0 && mousePosition.x <
                static_cast<LONG>(Tron::ScreenWidth) &&
            mousePosition.y >= 0 && mousePosition.y <
                static_cast<LONG>(Tron::ScreenHeight);
        const bool leftButtonDown =
            windowActive && insideWindow &&
            (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
        const bool leftButtonPressed =
            leftButtonDown && !previousLeftButtonDown;
        previousLeftButtonDown = leftButtonDown;

        const Tron::GameInput input {
            static_cast<float>(mousePosition.x) * Tron::UIWidth /
                Tron::ScreenWidth,
            static_cast<float>(mousePosition.y) * Tron::UIHeight /
                Tron::ScreenHeight,
            mouseDelta.x,
            mouseDelta.y,
            windowActive,
            leftButtonDown,
            leftButtonPressed,
            windowActive && (GetAsyncKeyState('R') & 1) != 0,
            (GetAsyncKeyState('Z') & 0x8000) != 0,
            (GetAsyncKeyState('S') & 0x8000) != 0,
            (GetAsyncKeyState('Q') & 0x8000) != 0,
            (GetAsyncKeyState('D') & 0x8000) != 0
        };

        game.Update(deltaTime, input);

        if (game.GetCurrentStateType() == Tron::GameStateType::Playing &&
            windowActive)
            CaptureMouse(window);
        else
            ReleaseMouse();

        if (!game.IsRunning())
        {
            DestroyWindow(window);
            continue;
        }

        renderer.Render(game);
    }

    return 0;
}
