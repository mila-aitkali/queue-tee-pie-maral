cmake_minimum_required(VERSION 3.24)

project(queue_tee_pie)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG        v3.8.1
)

FetchContent_MakeAvailable(Catch2)

# hello.cpp is #included by hello.hpp (template trick) — do NOT add it as a
# compiled source or you will get duplicate symbol linker errors.
add_executable(hello_test tests/hello_test.cpp)
add_executable(main main.cpp)

target_include_directories(hello_test PRIVATE ${CMAKE_SOURCE_DIR})
target_include_directories(main       PRIVATE ${CMAKE_SOURCE_DIR})

target_link_libraries(hello_test PRIVATE Catch2::Catch2WithMain)

enable_testing()
add_test(NAME QueueTeesTests COMMAND hello_test)