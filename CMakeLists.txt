cmake_minimum_required(VERSION 3.26)
project(WordCount)

set(CMAKE_C_STANDARD 11)

add_executable(WordCount main.c)
add_compile_options("$<$<C_COMPILER_ID:MSVC>:/utf-8>")
add_compile_options("$<$<CXX_COMPILER_ID:MSVC>:/utf-8>")
