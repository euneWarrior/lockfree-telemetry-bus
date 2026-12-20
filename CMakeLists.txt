cmake_minimum_required(VERSION 3.16)
project(lockless_telemetry_bus VERSION 0.1.0)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_compile_options(-Wall -Wextra -Werror -O2)

add_library(telemetry_core STATIC src/frame.cpp)
target_include_directories(telemetry_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

enable_testing()
add_executable(test_buffer tests/spsc_buffer/test_buffer.cpp)
target_link_libraries(test_buffer PRIVATE telemetry_core pthread)
add_test(NAME SpscRingBufferTests COMMAND test_buffer)
