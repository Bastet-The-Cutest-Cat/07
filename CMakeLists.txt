cmake_minimum_required(VERSION 3.30)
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

install(TARGETS bayan RUNTIME DESTINATION bin)
set(CPACK_GENERATOR "DEB")
set(CPACK_PACKAGE_NAME "bayan")
set(CPACK_PACKAGE_VERSION_MAJOR "${PROJECT_VERSION_MAJOR}")
set(CPACK_PACKAGE_VERSION_MINOR "${PROJECT_VERSION_MINOR}")
set(CPACK_PACKAGE_VERSION_PATCH "${PROJECT_VERSION_PATCH}")
set(CPACK_PACKAGE_CONTACT "student@university.edu")
set(CPACK_DEBIAN_PACKAGE_MAINTAINER "Student")
include(CPack)
