include(CMakePackageConfigHelpers)

add_library(UDSH
    src/Core/UDSH.cpp
)

if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
target_sources(UDSH PRIVATE src/Controllers/Linux/LinuxControllerDetection.cpp)
endif()

set_target_properties(UDSH PROPERTIES
    WINDOWS_EXPORT_ALL_SYMBOLS ON
)

add_library(UDSH::UDSH ALIAS UDSH)

target_compile_features(UDSH PUBLIC cxx_std_23)

target_include_directories(UDSH
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

install(
    DIRECTORY include/UDSH
    DESTINATION include
)
install(
    TARGETS UDSH
    EXPORT UDSHTargets
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
    RUNTIME DESTINATION bin
)
install(
    EXPORT UDSHTargets
    FILE UDSHTargets.cmake
    NAMESPACE UDSH::
    DESTINATION lib/cmake/UDSH
)

configure_package_config_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/UDSH/UDSHConfig.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/UDSHConfig.cmake"
    INSTALL_DESTINATION lib/cmake/UDSH
)
install(
    FILES "${CMAKE_CURRENT_BINARY_DIR}/UDSHConfig.cmake"
    DESTINATION lib/cmake/UDSH
)
write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/UDSHConfigVersion.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)
install(
    FILES
        "${CMAKE_CURRENT_BINARY_DIR}/UDSHConfigVersion.cmake"
    DESTINATION lib/cmake/UDSH
)