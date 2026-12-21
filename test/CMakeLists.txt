add_executable(test_interpreter test_main.cpp)
target_link_libraries(test_interpreter PRIVATE stack GTest::gtest)

include(GoogleTest)
gtest_discover_tests(test_interpreter)
