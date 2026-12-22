set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}")

add_executable(sample_interpreter sample_interpreter.cpp)
target_link_libraries(sample_interpreter PRIVATE calculator)
