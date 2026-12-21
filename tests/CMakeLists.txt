
include(FetchContent)
FetchContent_Declare(
	googletest
	GIT_REPOSITORY https://github.com/google/googletest.git
	GIT_TAG v1.15.2
	GIT_SHALLOW TRUE
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(ShaderDNATests
	GenomeTests.cpp
	GenomeStorageTests.cpp
)

set_target_properties(ShaderDNATests PROPERTIES
    CXX_STANDARD 20
    CXX_STANDARD_REQUIRED ON
)

target_link_libraries(ShaderDNATests PRIVATE ShaderDNACore GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(ShaderDNATests)