cmake_minimum_required(VERSION 3.25)
project(jowiphon_agentic_os LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_C_STANDARD 11)

option(JOW_ENABLE_ASAN "Enable AddressSanitizer" OFF)
option(JOW_ENABLE_UBSAN "Enable UndefinedBehaviorSanitizer" OFF)

if(JOW_ENABLE_ASAN)
  add_compile_options(-fsanitize=address -fno-omit-frame-pointer)
  add_link_options(-fsanitize=address)
endif()
if(JOW_ENABLE_UBSAN)
  add_compile_options(-fsanitize=undefined)
  add_link_options(-fsanitize=undefined)
endif()

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

add_library(jow_kernel_stubs STATIC kernel/kernel_stubs.c)

add_library(jow_runtime STATIC
  runtime/arena.cpp
  runtime/channel.cpp
  runtime/agent.cpp
  runtime/runtime.cpp
  llvm_service/llvm_service.cpp
  intelligence/memory/hierarchical_memory.cpp
  security/capability_gate.cpp
  hal/host/host_platform.cpp
)
target_link_libraries(jow_runtime PUBLIC jow_kernel_stubs)

add_library(jow_agents STATIC
  agents/compile_agent.cpp
  agents/orchestrator_agent.cpp
  agents/monitor_agent.cpp
  agents/memory_agent.cpp
  agents/diagnostic_agent.cpp
)
target_link_libraries(jow_agents PUBLIC jow_runtime)

add_executable(jow_demo runtime/main_demo.cpp)
target_link_libraries(jow_demo PRIVATE jow_agents jow_runtime)

add_executable(jow_integration runtime/integration_demo.cpp)
target_link_libraries(jow_integration PRIVATE jow_agents jow_runtime)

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

add_executable(test_memory tests/unit/test_memory.cpp)
target_link_libraries(test_memory PRIVATE jow_runtime)
add_test(NAME test_memory COMMAND test_memory)

add_executable(test_hal tests/unit/test_hal.cpp)
target_link_libraries(test_hal PRIVATE jow_runtime)
add_test(NAME test_hal COMMAND test_hal)

add_executable(test_security tests/unit/test_security.cpp)
target_link_libraries(test_security PRIVATE jow_runtime)
add_test(NAME test_security COMMAND test_security)
