cmake_minimum_required(VERSION 3.10)
project(bayan VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Boost REQUIRED COMPONENTS program_options filesystem)

add_executable(bayan
    src/main.cpp
    src/FileInfo.cpp
    src/Scanner.cpp
)

target_include_directories(bayan PRIVATE ${Boost_INCLUDE_DIRS})
target_link_libraries(bayan PRIVATE ${Boost_LIBRARIES})

if(WIN32)
    target_link_libraries(bayan PRIVATE ws2_32 bcrypt)
endif()
