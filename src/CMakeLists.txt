add_library(stack INTERFACE)
target_include_directories(stack INTERFACE ${PROJECT_SOURCE_DIR}/include)

add_library(calculator STATIC tcalculator.cpp)
target_link_libraries(calculator PUBLIC stack)
