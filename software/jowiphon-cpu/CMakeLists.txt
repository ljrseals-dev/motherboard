cmake_minimum_required(VERSION 3.25)
project(jowiphon_cpu LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

add_library(jowcpu STATIC src/math_core.cpp src/memory.cpp src/cpu.cpp)

add_executable(jowcpu_demo src/demo.cpp)
target_link_libraries(jowcpu_demo PRIVATE jowcpu)

enable_testing()
add_executable(test_alu_math tests/test_alu_math.cpp)
target_link_libraries(test_alu_math PRIVATE jowcpu)
add_test(NAME test_alu_math COMMAND test_alu_math)

add_executable(test_cpu_prog tests/test_cpu_prog.cpp)
target_link_libraries(test_cpu_prog PRIVATE jowcpu)
add_test(NAME test_cpu_prog COMMAND test_cpu_prog)
