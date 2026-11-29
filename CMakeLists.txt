cmake_minimum_required(VERSION 3.16)
project(tadc_native_rpg LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(SDL2 REQUIRED)
find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL2_IMAGE REQUIRED SDL2_image)
pkg_check_modules(SDL2_MIXER REQUIRED SDL2_mixer)

add_executable(tadc_rpg
  src/main.cpp
  src/font.cpp
  src/audio.cpp
  src/sprites.cpp
  src/party.cpp
  src/world.cpp
  src/battle.cpp
)

target_include_directories(tadc_rpg PRIVATE
  ${SDL2_INCLUDE_DIRS}
  ${SDL2_IMAGE_INCLUDE_DIRS}
  ${SDL2_MIXER_INCLUDE_DIRS}
  src
)
target_link_libraries(tadc_rpg PRIVATE
  ${SDL2_LIBRARIES}
  ${SDL2_IMAGE_LIBRARIES}
  ${SDL2_MIXER_LIBRARIES}
  m
)
target_compile_options(tadc_rpg PRIVATE -O2 -Wall -Wextra)
if(MINGW)
  target_link_options(tadc_rpg PRIVATE -static-libgcc -static-libstdc++ -mwindows)
endif()
