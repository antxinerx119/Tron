file(GLOB_RECURSE ENGINE_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/Source/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Source/*.hpp"
)

add_library(TronEngine SHARED ${ENGINE_SOURCES})

target_include_directories(TronEngine
    PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/Source"
)

target_compile_definitions(TronEngine PRIVATE TRON_ENGINE_EXPORTS UNICODE _UNICODE)
target_link_libraries(TronEngine
    PUBLIC d3d11 dxgi d3dcompiler
)
