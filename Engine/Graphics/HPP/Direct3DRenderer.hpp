#pragma once

#define NOMINMAX
#include <windows.h>
#undef DrawText

namespace Tron
{
    constexpr unsigned int ScreenWidth = 1280U;
    constexpr unsigned int ScreenHeight = 720U;
    constexpr float UIWidth = 1920.0F;
    constexpr float UIHeight = 1080.0F;

    class TronGame;

    class Direct3DRenderer final
    {
    public:
        bool Initialize(HWND window);
        void Render(const TronGame& game);
    };
}
