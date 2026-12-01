add_executable(Shooter
    ShooterGame.cpp
)

target_link_libraries(Shooter PRIVATE SDLGameEngine)

enable_warnings(Shooter)