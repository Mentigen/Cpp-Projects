include(FetchContent)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG release-1.12.1
)

# For Windows: Prevent overriding the parent project's compiler/linker settings
set(CMAKE_CONFIGURATION_TYPES "Release;Debug")
set(CMAKE_OVERRIDE_CONFIGURE_COMMAND "")

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(
    argparser_tests
    argparser_test.cpp
)

target_link_libraries(
    argparser_tests
    argparser
    GTest::gtest_main
)

target_include_directories(argparser_tests PRIVATE ../include)

include(GoogleTest)

gtest_discover_tests(argparser_tests)