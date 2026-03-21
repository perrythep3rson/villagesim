cmake_minimum_required(VERSION 3.16)
project(VillageManagement)

set(CMAKE_CXX_STANDARD 17)

find_package(SDL3 REQUIRED)

# Use pkg-config to locate SDL3_ttf
find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL3_TTF REQUIRED sdl3-ttf)

add_executable(VillageManagement
    main.cpp
    Config.hpp
    Building.hpp
    Building.cpp
    Resources.hpp
    Resources.cpp
    UI.hpp
    UI.cpp
    Rendering.hpp
    Rendering.cpp
    Input.hpp
    Input.cpp
    Game.hpp
    Game.cpp
    Coordinates.hpp
    Coordinates.cpp
)

# Add include paths from pkg-config
target_include_directories(VillageManagement PRIVATE
    ${SDL3_TTF_INCLUDE_DIRS}
)

# Add library paths
target_link_directories(VillageManagement PRIVATE
    ${SDL3_TTF_LIBRARY_DIRS}
)

# Link SDL3 and SDL3_ttf
target_link_libraries(VillageManagement
    PRIVATE
        SDL3::SDL3
        ${SDL3_TTF_LIBRARIES}
)
