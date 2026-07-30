#pragma once

#include "GameState.hpp"
#include "../../../Engine/UI/HPP/Button.hpp"
#include "../../../Engine/UI/HPP/Panel.hpp"
#include "../../../Engine/UI/HPP/Text.hpp"

namespace Tron
{
    class GameManager;

    class MainMenu final : public GameState
    {
    public:
        explicit MainMenu(GameManager& gameManager);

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

        [[nodiscard]]
        GameStateType GetType() const noexcept override;

    private:
        GameManager& m_gameManager;
        Panel m_backgroundPanel;
        Text m_title;
        Button m_playButton;
        Button m_quitButton;
    };
}
