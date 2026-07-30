#include "GameApp.hpp"
#include <Windows.h>
#include <filesystem>
#include <algorithm>
#include <cmath>

namespace TronGame
{
    bool GameApp::Initialize()
    {
        const auto shaderDir = (std::filesystem::current_path() / "Shaders").wstring();
        if (!m_engine.Initialize(L"TRON - Direct3D 11",1280,720,shaderDir))
        {
            MessageBox(nullptr,L"Initialisation du moteur impossible.",L"Erreur",MB_ICONERROR);
            return false;
        }
        m_camera.position = {0.0f,0.0f,-8.0f};
        return true;
    }

    int GameApp::Run()
    {
        while (m_engine.BeginFrame())
        {
            Update(m_engine.GetTime().DeltaTime());
            Render();
            m_engine.EndFrame();
        }
        return 0;
    }

    void GameApp::ResetGame()
    {
        m_score = 0;
        m_health = 5;
        m_wave = 1;
        m_kills = 0;
        m_spawnTimer = 0.0f;
        m_shootCooldown = 0.0f;
        m_enemies.clear();
        m_projectiles.clear();
        m_camera.position = {0.0f,0.0f,-8.0f};
        m_camera.yaw = m_camera.pitch = 0.0f;
        m_engine.GetTime().SetTimeScale(1.0f);
    }

    void GameApp::Update(float dt)
    {
        m_stateTimer += m_engine.GetTime().UnscaledDeltaTime();
        switch (m_state)
        {
            case State::Splash:
                if (m_stateTimer > 2.0f) { m_state = State::Menu; m_stateTimer = 0.0f; }
                break;
            case State::Menu:
                UpdateMenu();
                break;
            case State::Playing:
                UpdatePlaying(dt);
                break;
            case State::Win:
            case State::Lose:
                if (m_engine.GetInput().KeyPressed('R'))
                {
                    ResetGame();
                    m_state = State::Playing;
                }
                if (m_engine.GetInput().KeyPressed(VK_ESCAPE))
                    m_state = State::Menu;
                break;
        }
    }

void GameApp::UpdateMenu()
{
    auto& input = m_engine.GetInput();

    if (input.KeyPressed(VK_RETURN))
    {
        ResetGame();
        m_state = State::Playing;
        m_stateTimer = 0.0f;
    }

    if (input.KeyPressed(VK_ESCAPE))
    {
        PostQuitMessage(0);
    }
}
    void GameApp::UpdatePlaying(float dt)
    {
        auto& input = m_engine.GetInput();
        if (input.KeyPressed(VK_ESCAPE)) { m_state = State::Menu; return; }

        m_camera.yaw += input.MouseDeltaX() * 0.003f;
        m_camera.pitch = std::clamp(m_camera.pitch + input.MouseDeltaY()*0.003f,-1.2f,1.2f);

        const float speed = 10.0f * dt;
        if (input.KeyDown('W') || input.KeyDown('Z')) m_camera.position.z += speed;
        if (input.KeyDown('S')) m_camera.position.z -= speed;
        if (input.KeyDown('A') || input.KeyDown('Q')) m_camera.position.x -= speed;
        if (input.KeyDown('D')) m_camera.position.x += speed;

        if (input.KeyDown(VK_SHIFT)) m_engine.GetTime().SetTimeScale(0.25f);
        else m_engine.GetTime().SetTimeScale(1.0f);

        m_shootCooldown -= dt;
        if ((input.MousePressed(0) || input.KeyPressed(VK_SPACE)) && m_shootCooldown <= 0.0f)
            Shoot();

        m_spawnTimer -= dt;
        if (m_spawnTimer <= 0.0f)
        {
            SpawnEnemy();
            m_spawnTimer = (std::max)(0.35f, 1.5f - m_wave * 0.08f);
        }

        for (auto& e : m_enemies)
        {
            if (!e.alive) continue;
            const Tron::Vec3 dir = Tron::Sub(m_camera.position,e.position);
            const float len = std::sqrt((std::max)(0.001f, Tron::LengthSq(dir)));
            e.position = Tron::Add(e.position,Tron::Mul(dir,(e.speed*dt)/len));
            if (len < 1.5f)
            {
                e.alive = false;
                --m_health;
                m_particles.Emit(e.position,20);
            }
        }

        for (auto& p : m_projectiles)
        {
            p.position = Tron::Add(p.position,Tron::Mul(p.velocity,dt));
            p.life -= dt;
            if (p.life <= 0.0f) p.alive = false;
        }

        ResolveCollisions();
        m_particles.Update(dt);

        std::erase_if(m_enemies,[](const Enemy& e){return !e.alive;});
        std::erase_if(m_projectiles,[](const Projectile& p){return !p.alive;});

        if (m_health <= 0) m_state = State::Lose;
        if (m_score >= 2000) m_state = State::Win;
        m_wave = 1 + m_score / 500;
    }

    void GameApp::SpawnEnemy()
    {
        std::uniform_real_distribution<float> x(-18.0f,18.0f);
        std::uniform_real_distribution<float> y(-8.0f,8.0f);
        std::uniform_real_distribution<float> z(35.0f,80.0f);
        m_enemies.push_back({{x(m_rng),y(m_rng),z(m_rng)},4.0f+0.4f*m_wave,1.0f,true});
    }

    void GameApp::Shoot()
    {
        using namespace DirectX;
        const XMVECTOR forward = XMVector3TransformNormal(XMVectorSet(0,0,1,0),
            XMMatrixRotationRollPitchYaw(m_camera.pitch,m_camera.yaw,0));
        Tron::Vec3 dir {};
        XMStoreFloat3(&dir,XMVector3Normalize(forward));
        m_projectiles.push_back({m_camera.position,Tron::Mul(dir,35.0f),3.0f,true});
        m_shootCooldown = 0.18f;
    }

    void GameApp::ResolveCollisions()
    {
        m_grid.Clear();
        for (std::uint32_t i=0;i<m_enemies.size();++i)
            if (m_enemies[i].alive) m_grid.Insert(i,m_enemies[i].position);

        for (auto& p : m_projectiles)
        {
            if (!p.alive) continue;
            for (auto id : m_grid.QueryNearby(p.position))
            {
                auto& e = m_enemies[id];
                if (!e.alive) continue;
                Tron::SphereCollider a {p.position,0.25f};
                Tron::SphereCollider b {e.position,e.radius};
                if (Tron::Intersects(a,b))
                {
                    p.alive = false;
                    e.alive = false;
                    m_score += 100;
                    ++m_kills;
                    m_particles.Emit(e.position,24);
                    break;
                }
            }
        }
    }

void GameApp::Render()
{
    auto& renderer = m_engine.GetRenderer();

    renderer.BeginFrame({
        0.005f,
        0.01f,
        0.03f,
        1.0f
    });

    renderer.SetPostProcess(
        0.02f,
        1.10f,
        1.25f
    );

    if (
        m_state == State::Playing ||
        m_state == State::Win ||
        m_state == State::Lose
    )
    {
        RenderWorld();
    }

    RenderUI();
}

    void GameApp::RenderWorld()
    {
        auto& r = m_engine.GetRenderer();

        for (int z=0; z<20; ++z)
            for (int x=-5; x<=5; ++x)
                r.DrawCube({{float(x)*4.0f,-6.0f,float(z)*8.0f},{1.8f,0.15f,3.5f},{0,0.25f,0.5f,1}},m_camera);

        for (const auto& e : m_enemies)
            r.DrawCube({e.position,{1,1,1},{1,0.1f,0.1f,1}},m_camera);

        for (const auto& p : m_projectiles)
            r.DrawCube({p.position,{0.12f,0.12f,0.8f},{0,1,1,1}},m_camera);

        for (const auto& p : m_particles.Particles())
            r.DrawCube({p.position,{0.08f,0.08f,0.08f},{1,0.5f,0.1f,p.life}},m_camera);
    }

    void GameApp::RenderUI()
    {
        auto& r = m_engine.GetRenderer();
        const Tron::Vec4 cyan {0,1,1,1};
        const Tron::Vec4 white {1,1,1,1};

        if (m_state == State::Splash)
        {
            r.DrawText5x7("TRON",520,280,10,cyan);
            r.DrawText5x7("LE PARADOXE DE LA PERFECTION",370,400,3,white);
            return;
        }

        if (m_state == State::Menu)
        {
            r.DrawRect(390,180,500,330,{0,0.05f,0.1f,0.85f});
            r.DrawText5x7("TRON",535,230,8,cyan);
            r.DrawText5x7("ENTREE POUR JOUER",470,360,3,white);
            r.DrawText5x7("ECHAP POUR QUITTER",455,410,3,white);
            return;
        }

        if (m_state == State::Playing)
        {
            r.DrawText5x7("SCORE: " + std::to_string(m_score),20,20,3,cyan);
            r.DrawText5x7("VIE: " + std::to_string(m_health),20,50,3,white);
            r.DrawText5x7("VAGUE: " + std::to_string(m_wave),20,80,3,white);
            r.DrawRect(635,350,10,2,cyan);
            r.DrawRect(639,346,2,10,cyan);
            return;
        }

        if (m_state == State::Win)
        {
            r.DrawText5x7("VICTOIRE",430,280,8,cyan);
            r.DrawText5x7("R POUR REJOUER",500,390,3,white);
        }
        else if (m_state == State::Lose)
        {
            r.DrawText5x7("DEFAITE",455,280,8,{1,0.1f,0.1f,1});
            r.DrawText5x7("R POUR REJOUER",500,390,3,white);
        }
    }
}
