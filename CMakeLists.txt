cmake_minimum_required(VERSION 3.23)
project(audio-player)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(OPUS REQUIRED opus)

add_executable(main src/main.cpp)

target_include_directories(main PRIVATE ${OPUS_INCLUDE_DIRS})
target_link_libraries(main PRIVATE SDL3 ${OPUS_LIBRARIES})
