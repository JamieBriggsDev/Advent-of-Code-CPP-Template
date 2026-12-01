cmake_minimum_required(VERSION 3.30)
project(aoc LANGUAGES CXX)

# The Advent of Code event year. The only place it's set: change it with scripts/set-year.sh.
set(AOC_YEAR 2026)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# All solution and harness code, compiled once and shared by the app and the tests.
# OBJECT (not STATIC) so every Day's REGISTER_DAY object is linked in, even though
# nothing references it directly. CONFIGURE_DEPENDS picks up new files on the next build.
file(GLOB_RECURSE AOC_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/cpp/*.cpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/cpp/*.h"
)
add_library(aoc_lib OBJECT ${AOC_SOURCES})
target_include_directories(aoc_lib PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/cpp")
target_compile_definitions(aoc_lib PUBLIC AOC_ROOT_DIR="${CMAKE_CURRENT_SOURCE_DIR}" AOC_YEAR=${AOC_YEAR})
target_compile_options(aoc_lib PUBLIC $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall -Wextra>)

add_executable(aoc main.cpp)
target_link_libraries(aoc PRIVATE aoc_lib)

enable_testing()
add_subdirectory(tests)
