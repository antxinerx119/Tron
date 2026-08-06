#pragma once

#include "GameState.hpp"
#include "../../../Engine/UI/HPP/Button.hpp"
#include "../../../Engine/UI/HPP/Text.hpp"

namespace Tron
{
    class GameManager;

    class WinScreen final : public GameState
    {
    public:
        explicit WinScreen(GameManager& gameManager);

        void OnEnter() override;
        void OnExit() override;
        void Update(float deltaTime) override;
        void Render(IUIRenderer& renderer) const override;

        void ProcessMouse(
            float mouseX,
            float mouseY,
            bool leftButtonDown,
            bool leftButtonPressed
        );

    private:
        GameManager& m_gameManager;
        Text m_title;
        Button m_menuButton;
    };
}
