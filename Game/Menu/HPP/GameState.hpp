#pragma once

namespace Tron
{
    enum class GameStateType
    {
        Splash,
        MainMenu,
        Playing,
        Win,
        Lose,
        Exit
    };

    class GameState
    {
    public:
        virtual ~GameState() = default;

        virtual void OnEnter() = 0;
        virtual void OnExit() = 0;
        virtual void Update(float deltaTime) = 0;
        virtual void Render(class IUIRenderer& renderer) const = 0;

        [[nodiscard]]
        virtual GameStateType GetType() const noexcept = 0;
    };
}
