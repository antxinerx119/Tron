#include "GameApp.hpp"
#include <Windows.h>

int WINAPI wWinMain(HINSTANCE, HINSTANCE, PWSTR, int)
{
    TronGame::GameApp app;
    if (!app.Initialize()) return 1;
    return app.Run();
}
