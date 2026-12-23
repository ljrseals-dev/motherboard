cmake_minimum_required(VERSION 3.25)
project(jowiphon_agentic_os LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_C_STANDARD 11)

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

add_library(jow_kernel_stubs STATIC kernel/kernel_stubs.c)
add_library(jow_runtime STATIC
    runtime/arena.cpp
    runtime/channel.cpp
    runtime/agent.cpp
    runtime/runtime.cpp
    llvm_service/llvm_service.cpp
)
target_link_libraries(jow_runtime PUBLIC jow_kernel_stubs)

add_library(jow_agents STATIC
    agents/compile_agent.cpp
    agents/orchestrator_agent.cpp
)
target_link_libraries(jow_agents PUBLIC jow_runtime)

add_executable(jow_demo runtime/main_demo.cpp)
target_link_libraries(jow_demo PRIVATE jow_agents jow_runtime)

add_executable(jow_boot_stub boot/early_init.c)
target_compile_definitions(jow_boot_stub PRIVATE JOW_BOOT_STANDALONE)
target_link_libraries(jow_boot_stub PRIVATE jow_kernel_stubs)

enable_testing()
add_executable(test_arena tests/test_arena.cpp)
target_link_libraries(test_arena PRIVATE jow_runtime)
add_test(NAME test_arena COMMAND test_arena)

add_executable(test_runtime tests/test_runtime.cpp)
target_link_libraries(test_runtime PRIVATE jow_runtime)
add_test(NAME test_runtime COMMAND test_runtime)
