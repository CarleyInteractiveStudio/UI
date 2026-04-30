cmake_minimum_required(VERSION 3.10)
project(PCUI)

set(CMAKE_CXX_STANDARD 17)

include_directories(include)

find_package(X11 REQUIRED)

file(GLOB_RECURSE SOURCES "src/*.cpp")

add_executable(pcui ${SOURCES})
target_link_libraries(pcui ${X11_LIBRARIES})
