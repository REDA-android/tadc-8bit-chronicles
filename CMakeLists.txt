cmake_minimum_required(VERSION 3.16)
project(tadc_native_rpg LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(SDL2 REQUIRED)

add_executable(tadc_rpg
  src/main.cpp
  src/font.cpp
  src/audio.cpp
  src/sprites.cpp
  src/party.cpp
  src/world.cpp
  src/battle.cpp
)

target_include_directories(tadc_rpg PRIVATE ${SDL2_INCLUDE_DIRS} src)
target_link_libraries(tadc_rpg PRIVATE ${SDL2_LIBRARIES} m)
target_compile_options(tadc_rpg PRIVATE -O2 -Wall -Wextra)
if(MINGW)
  target_link_options(tadc_rpg PRIVATE -static-libgcc -static-libstdc++ -mwindows)
endif()
