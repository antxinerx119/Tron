#include "../HPP/GameManager.hpp"
#include "../HPP/LoseScreen.hpp"
#include "../HPP/MainMenu.hpp"
#include "../HPP/SplashScreen.hpp"
#include "../HPP/WinScreen.hpp"

namespace Tron
{
    namespace
    {
        class PlayingState final : public GameState
        {
        public:
            explicit PlayingState(GameManager& gameManager)
                : m_gameManager(gameManager)
            {
            }

            void OnEnter() override
            {
                m_gameManager.ResetGame();
            }

            void OnExit() override {}

            void Update(const float deltaTime) override
            {
                (void)deltaTime;
            }

            void Render(IUIRenderer& renderer) const override
            {
                m_gameManager.GetHUD().Render(renderer);
            }

            [[nodiscard]]
            GameStateType GetType() const noexcept override
            {
                return GameStateType::Playing;
            }

        private:
            GameManager& m_gameManager;
        };
    }

    GameManager::GameManager() = default;

    void GameManager::Initialize()
    {
        m_states.clear();

        m_states.emplace(
            GameStateType::Splash,
            std::make_unique<SplashScreen>(*this)
        );

        m_states.emplace(
            GameStateType::MainMenu,
            std::make_unique<MainMenu>(*this)
        );

        m_states.emplace(
            GameStateType::Playing,
            std::make_unique<PlayingState>(*this)
        );

        m_states.emplace(
            GameStateType::Win,
            std::make_unique<WinScreen>(*this)
        );

        m_states.emplace(
            GameStateType::Lose,
            std::make_unique<LoseScreen>(*this)
        );

        m_running = true;
        ChangeState(GameStateType::Splash);
    }

    bool GameManager::ChangeState(const GameStateType state)
    {
        const auto iterator = m_states.find(state);

        if (iterator == m_states.end())
        {
            return false;
        }

        if (m_currentState != nullptr)
        {
            m_currentState->OnExit();
        }

        m_currentState = iterator->second.get();
        m_currentStateType = state;
        m_currentState->OnEnter();

        return true;
    }

    void GameManager::Update(const float deltaTime)
    {
        if (m_currentState != nullptr)
        {
            m_currentState->Update(deltaTime);
        }
    }

    void GameManager::Render(IUIRenderer& renderer) const
    {
        if (m_currentState != nullptr)
        {
            m_currentState->Render(renderer);
        }
    }

    void GameManager::ProcessMouse(
        const float mouseX,
        const float mouseY,
        const bool leftButtonDown,
        const bool leftButtonPressed
    )
    {
        switch (m_currentStateType)
        {
            case GameStateType::MainMenu:
                static_cast<MainMenu*>(m_currentState)->ProcessMouse(
                    mouseX,
                    mouseY,
                    leftButtonDown,
                    leftButtonPressed
                );
                break;

            case GameStateType::Win:
                static_cast<WinScreen*>(m_currentState)->ProcessMouse(
                    mouseX,
                    mouseY,
                    leftButtonDown,
                    leftButtonPressed
                );
                break;

            case GameStateType::Lose:
                static_cast<LoseScreen*>(m_currentState)->ProcessMouse(
                    mouseX,
                    mouseY,
                    leftButtonDown,
                    leftButtonPressed
                );
                break;

            default:
                break;
        }
    }

    void GameManager::AddScore(const std::uint32_t amount)
    {
        m_hud.AddScore(amount);
    }

    void GameManager::ResetGame()
    {
        m_hud.ResetScore();
    }

    void GameManager::WinGame()
    {
        ChangeState(GameStateType::Win);
    }

    void GameManager::LoseGame()
    {
        ChangeState(GameStateType::Lose);
    }

    void GameManager::RequestExit() noexcept
    {
        m_running = false;
        m_currentStateType = GameStateType::Exit;
    }

    bool GameManager::IsRunning() const noexcept
    {
        return m_running;
    }

    GameStateType GameManager::GetCurrentStateType() const noexcept
    {
        return m_currentStateType;
    }

    HUD& GameManager::GetHUD() noexcept
    {
        return m_hud;
    }
}
