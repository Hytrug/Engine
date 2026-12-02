add_library(SDLGameEngine STATIC
    include/engine/Engine.h
    include/engine/Game.h
    src/Engine.cpp
    src/EntryPoint.cpp
    src/Mesh.cpp
    src/Mesh.h
    src/Platform.cpp
    src/Platform.h
    src/Shader.cpp
    src/Shader.h
    src/SpriteSheet.h
    src/Texture.cpp
    src/Texture.h
)

target_include_directories(SDLGameEngine
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(SDLGameEngine
    PRIVATE SDL3::SDL3 box2d::box2d glad::glad glm::glm
)

enable_warnings(SDLGameEngine)