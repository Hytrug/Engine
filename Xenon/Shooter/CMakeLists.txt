add_executable(Shooter
    ShooterGame.cpp
)

add_custom_target(copy_shooter_assets ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_CURRENT_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:Shooter>/assets
)
add_dependencies(Shooter copy_shooter_assets)

target_link_libraries(Shooter PRIVATE SDLGameEngine)

enable_warnings(Shooter)