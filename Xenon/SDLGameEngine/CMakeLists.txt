add_library(SDLGameEngine STATIC
    include/engine/Game.h
    src/EntryPoint.cpp
)

target_include_directories(SDLGameEngine
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(SDLGameEngine
    PRIVATE SDL3::SDL3 box2d::box2d glad::glad glm::glm
)

enable_warnings(SDLGameEngine)