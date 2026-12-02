add_library(engine STATIC
    src/shaders.cpp
    src/texture.cpp
    src/resourceManager.cpp
    src/physics.cpp
    src/input.cpp
    src/window.cpp
    src/renderer.cpp
    src/parallaxLayer.cpp
    src/spriteSheet.cpp
    src/actor.cpp
    src/level.cpp
    "include/game.h"
)

target_include_directories(engine PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(engine PRIVATE
    SDL3::SDL3
    glad::glad
    glm::glm
    box2d::box2d
)

if(MSVC)
    target_compile_options(engine PRIVATE /W4)
else()
    target_compile_options(engine PRIVATE -Wall -Wextra -Wpedantic)
endif()