cmake_minimum_required(VERSION 3.16)
project(fe LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# --- library -------------------------------------------------------------
add_library(fe
    src/Utilities/standard_includes.cc
    src/linalg/Matrix.cc
    src/mesh/Node.cc
    src/main/Main.cc
)
target_include_directories(fe PUBLIC include)
if(MSVC)
    target_compile_options(fe PRIVATE /W4)
else()
    target_compile_options(fe PRIVATE -Wall -Wextra -Wpedantic)
endif()

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/exe/${CMAKE_BUILD_TYPE})
add_executable(fe_tool src/main/Main.cc)

# --- example application -------------------------------------------------
# add_executable(bar_example apps/bar_example.cc)
# target_link_libraries(bar_example PRIVATE fe)

# --- tests ---------------------------------------------------------------
# enable_testing()
# add_executable(test_bar tests/test_bar.cc)
# target_link_libraries(test_bar PRIVATE fe)
# add_test(NAME bar COMMAND test_bar)
