cmake_minimum_required(VERSION 3.16)
project(VillageManagement)

set(CMAKE_CXX_STANDARD 17)

find_package(SDL3 REQUIRED)

# Use pkg-config to locate SDL3_ttf
find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL3_TTF REQUIRED sdl3-ttf)

add_executable(VillageManagement
    src/main.cpp
    src/Config.hpp
    src/Building.hpp
    src/Building.cpp
    src/Resources.hpp
    src/Resources.cpp
    src/UI.hpp
    src/UI.cpp
    src/Rendering.hpp
    src/Rendering.cpp
    src/Input.hpp
    src/Input.cpp
    src/Game.hpp
    src/Game.cpp
    src/Coordinates.hpp
    src/Coordinates.cpp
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
