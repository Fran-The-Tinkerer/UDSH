cmake_minimum_required(VERSION 3.20)

project(UDSHExternalTest LANGUAGES CXX)
find_package(UDSH REQUIRED)
add_executable(ExternalTest main.cpp)

target_link_libraries(ExternalTest
    PRIVATE
        UDSH::UDSH
)