cmake_minimum_required(VERSION 3.20)
project(array_bounds LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Library 
add_library(array_bounds
    array_bounds.cpp
)
target_include_directories(array_bounds PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(main
    main.cpp
)
target_link_libraries(main PRIVATE array_bounds)

# Catch2 tests-
include(FetchContent)
FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG v3.5.2
)
FetchContent_MakeAvailable(Catch2)

add_executable(tests
    test.cpp
)
target_link_libraries(tests PRIVATE array_bounds Catch2::Catch2WithMain)

# c test integration
include(CTest)
include(Catch)
catch_discover_tests(tests)
