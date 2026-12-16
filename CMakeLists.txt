cmake_minimum_required(VERSION 3.26)
project(Snake LANGUAGES CXX)

include(FetchContent)

# Récupère la librairie terminal_ctrl (commit fixé pour avoir la même version)
FetchContent_Declare(
    terminal_ctrl
    GIT_REPOSITORY https://github.com/dsmtE/terminal_ctrl
    GIT_TAG a911d289c86f812f02de5e16b4d39992b1d117cd
)
FetchContent_MakeAvailable(terminal_ctrl)

add_executable(snake
    src/main.cpp
    src/board.cpp
    src/Snake.cpp
    src/game.cpp
    src/menu.cpp
    src/levels.cpp
)
target_compile_features(snake PRIVATE cxx_std_20)
target_link_libraries(snake PRIVATE terminal_ctrl)
