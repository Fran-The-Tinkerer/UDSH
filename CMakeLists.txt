cmake_minimum_required(VERSION 3.20)

project(UDSH
    VERSION 0.2.0
    DESCRIPTION "Universal DualSense Haptics"
    LANGUAGES CXX
)
option(BUILD_SHARED_LIBS "Build UDSH as a shared library" OFF)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# UDSH components
add_subdirectory(Library)
add_subdirectory(App)

include(CTest)
if(BUILD_TESTING)
    add_subdirectory(Tests)
endif()