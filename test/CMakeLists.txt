add_executable(test_interpreter test_main.cpp test_tcalculator.cpp)
target_link_libraries(test_interpreter PRIVATE calculator GTest::gtest)

include(GoogleTest)
gtest_discover_tests(test_interpreter)
