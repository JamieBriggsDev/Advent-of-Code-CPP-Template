include(FetchContent)

FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.tar.gz
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# Every *.cpp under tests/ is a test source: no CMake edits needed when adding one.
file(GLOB_RECURSE AOC_TEST_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/*.h"
)
add_executable(aoc_tests ${AOC_TEST_SOURCES})
target_link_libraries(aoc_tests PRIVATE aoc_lib GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(aoc_tests DISCOVERY_MODE PRE_TEST)
