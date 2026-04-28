cmake_minimum_required(VERSION 4.0)
project(numerikus_generikus_integralo)

set(CMAKE_CXX_STANDARD 20)

add_executable(numerikus_generikus_integralo
        main_test.cpp
        integral.cpp
        memtrace.cpp
        integral.hpp)

target_compile_definitions(numerikus_generikus_integralo PRIVATE MEMTRACE)
