file(GLOB_RECURSE GAME_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/Source/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Source/*.hpp"
)

add_executable(TronGame WIN32 ${GAME_SOURCES})

target_include_directories(TronGame PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/Source"
)

target_link_libraries(TronGame PRIVATE TronEngine)
target_compile_definitions(TronGame PRIVATE UNICODE _UNICODE)

add_custom_command(TARGET TronGame POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/Engine/Shaders"
        "$<TARGET_FILE_DIR:TronGame>/Shaders"
)
