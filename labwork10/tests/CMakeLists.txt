include(FetchContent)

FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG release-1.12.1
)

# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(
  itmoscript_tests
  function_test.cpp
  types_test.cpp
  loop_and_branch_test.cpp
  mod_exp_test.cpp
  illegal_ops_test.cpp
  compound_assignment_test.cpp
  types_test.cpp
  stdlib_test.cpp
  list_functions_test.cpp
  string_functions_test.cpp
  system_functions_test.cpp
  error_handling_test.cpp
  edge_cases_test.cpp
  scoping_test.cpp
  regression_test.cpp
  simple_tests.cpp
)

target_link_libraries(
  itmoscript_tests
  itmoscript
  GTest::gtest_main
)

target_include_directories(itmoscript_tests PUBLIC ${PROJECT_SOURCE_DIR})

include(GoogleTest)

gtest_discover_tests(itmoscript_tests)