add_executable(UDSHApiTests 
ApiTests.cpp
)
target_link_libraries(UDSHApiTests
    PRIVATE
        UDSH::UDSH
)
add_test(
    NAME UDSH.Api
    COMMAND UDSHApiTests
)