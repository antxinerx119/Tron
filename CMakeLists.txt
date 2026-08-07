cmake_minimum_required(VERSION 3.20)

project(TronDemo LANGUAGES CXX)

add_library(TronEngine SHARED
    Engine/UI/CPP/Button.cpp
    Engine/UI/CPP/Panel.cpp
    Engine/UI/CPP/Text.cpp
    Game/Level/CPP/DifficultyManager.cpp
    Game/Level/CPP/EnemyWaveManager.cpp
    Game/Level/CPP/LevelGenerator.cpp
    Game/Gameplay/CPP/TronGame.cpp
    Game/Menu/CPP/Crosshair.cpp
    Game/Menu/CPP/GameManager.cpp
    Game/Menu/CPP/HUD.cpp
    Game/Menu/CPP/LoseScreen.cpp
    Game/Menu/CPP/MainMenu.cpp
    Game/Menu/CPP/ScoreDisplay.cpp
    Game/Menu/CPP/SplashScreen.cpp
    Game/Menu/CPP/WinScreen.cpp
)

set_target_properties(TronEngine PROPERTIES WINDOWS_EXPORT_ALL_SYMBOLS ON)
target_compile_features(TronEngine PUBLIC cxx_std_17)

add_executable(
    TronDemo
    WIN32
    Direct3D.cpp
    Engine/Graphics/CPP/Direct3DRenderer.cpp
)
target_compile_features(TronDemo PRIVATE cxx_std_17)
target_compile_definitions(TronDemo PRIVATE UNICODE _UNICODE)
target_link_libraries(
    TronDemo
    PRIVATE TronEngine d2d1 d3d11 d3dcompiler dwrite user32
)

add_custom_command(TARGET TronDemo POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory
        "$<TARGET_FILE_DIR:TronDemo>/Shaders"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/Shaders/PostProcess.hlsl"
        "$<TARGET_FILE_DIR:TronDemo>/Shaders/PostProcess.hlsl"
)
