cmake_minimum_required(VERSION 3.14)
project(Orderbook CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ---- GoogleTest via FetchContent ----
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.zip
)
# For Windows: prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# ---- Main application ----
add_executable(orderbook
  main.cpp
  Orderbook.cpp
)

# ---- Tests ----
# test.cpp #includes ../Orderbook.cpp directly, so it is the only source needed.
enable_testing()

add_executable(orderbook_tests
  OrderbookTest/test.cpp
)
target_include_directories(orderbook_tests PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${CMAKE_CURRENT_SOURCE_DIR}/OrderbookTest
)
target_link_libraries(orderbook_tests PRIVATE GTest::gtest_main)

# The test fixture loads TestFiles/ relative to the working directory,
# so copy it next to the test binary after each build.
add_custom_command(TARGET orderbook_tests POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_CURRENT_SOURCE_DIR}/OrderbookTest/TestFiles
    $<TARGET_FILE_DIR:orderbook_tests>/TestFiles
)

include(GoogleTest)
gtest_discover_tests(orderbook_tests
  WORKING_DIRECTORY $<TARGET_FILE_DIR:orderbook_tests>
)
