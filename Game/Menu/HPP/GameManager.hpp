#pragma once

#include "GameState.hpp"
#include "HUD.hpp"

#include <memory>
#include <unordered_map>

namespace Tron
{
    class GameManager
    {
    public:
        GameManager();

        GameManager(const GameManager&) = delete;
        GameManager& operator=(const GameManager&) = delete;

        void Initialize();

        bool ChangeState(GameStateType state);
        void Update(float deltaTime);
        void Render(IUIRenderer& renderer) const;

        void ProcessMouse(
            float mouseX,
            float mouseY,
            bool leftButtonDown,
            bool leftButtonPressed
        );

        void AddScore(std::uint32_t amount);
        void ResetGame();

        void WinGame();
        void LoseGame();
        void RequestExit() noexcept;

        [[nodiscard]] bool IsRunning() const noexcept;
        [[nodiscard]] GameStateType GetCurrentStateType() const noexcept;
        [[nodiscard]] HUD& GetHUD() noexcept;

    private:
        struct EnumHash
        {
            template<typename T>
            std::size_t operator()(T value) const noexcept
            {
                return static_cast<std::size_t>(value);
            }
        };

        std::unordered_map<
            GameStateType,
            std::unique_ptr<GameState>,
            EnumHash
        > m_states;

        GameState* m_currentState {nullptr};
        GameStateType m_currentStateType {GameStateType::Splash};
        HUD m_hud;
        bool m_running {true};
    };
}
