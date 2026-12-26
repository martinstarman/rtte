cmake_minimum_required(VERSION 4.3)

project(rtte CXX)

set(CMAKE_CXX_STANDARD 17)

find_package(raylib CONFIG REQUIRED)
find_package(toml11 CONFIG REQUIRED)

add_executable(rtte
  src/animation.cpp
  src/area.cpp
  src/drawable.cpp
  src/footprint.cpp
  src/character.cpp
  src/main.cpp
  src/mission.cpp
  src/movable.cpp
  src/movable_sprite.cpp
  src/navigation.cpp
  src/sprite.cpp
  src/static_sprite.cpp
)

target_include_directories(rtte PRIVATE src)
target_link_libraries(rtte PRIVATE raylib toml11::toml11)
