cmake_minimum_required(VERSION 3.16)
project(fe LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# --- library -------------------------------------------------------------
add_library(fe
    src/linalg/Matrix.cc
    src/linalg/GaussSolver.cc
    src/element/Element.cc
    src/element/BarElement.cc
    src/model/Model.cc
    src/analysis/Assembler.cc
    src/analysis/StaticAnalysis.cc
)
target_include_directories(fe PUBLIC include)
if(MSVC)
    target_compile_options(fe PRIVATE /W4)
else()
    target_compile_options(fe PRIVATE -Wall -Wextra -Wpedantic)
endif()

# --- example application -------------------------------------------------
add_executable(bar_example apps/bar_example.cc)
target_link_libraries(bar_example PRIVATE fe)

# --- tests ---------------------------------------------------------------
enable_testing()
add_executable(test_bar tests/test_bar.cc)
target_link_libraries(test_bar PRIVATE fe)
add_test(NAME bar COMMAND test_bar)
