find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()

qt_add_executable(UDSH-App
    src/main.cpp
)

target_link_libraries(UDSH-App
    PRIVATE
        Qt6::Widgets
        UDSH::UDSH
)
