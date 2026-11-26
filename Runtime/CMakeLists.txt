add_executable(Game
    src/main.cpp
    ${CMAKE_SOURCE_DIR}/Sandbox/src/Editor/SceneSerializer.cpp
)

target_include_directories(Game PRIVATE
    ${CMAKE_SOURCE_DIR}/Sandbox/src
    ${CMAKE_SOURCE_DIR}/Sandbox/src/Editor
)

target_link_libraries(Game PRIVATE ForgeEngine)

set_target_properties(Game PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
    WIN32_EXECUTABLE TRUE
)
