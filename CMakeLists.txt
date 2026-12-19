cmake_minimum_required(VERSION 3.18)

project(lab3_2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(LAB3_BUILD_GUI "Build the Qt GUI application" ON)
option(LAB3_BUILD_TESTS "Build the GoogleTest suite" ON)

if(WIN32)
    foreach(_hint
        "C:/Qt/6.12.0/mingw_64"
        "C:/vcpkg/installed/x64-mingw-dynamic"
        "C:/googletest/install")
        if(EXISTS "${_hint}")
            list(APPEND CMAKE_PREFIX_PATH "${_hint}")
        endif()
    endforeach()
    list(REMOVE_DUPLICATES CMAKE_PREFIX_PATH)
endif()

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")

add_library(lab_core INTERFACE)
add_library(lab3_2::core ALIAS lab_core)
target_include_directories(lab_core INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_compile_features(lab_core INTERFACE cxx_std_20)

target_sources(lab_core INTERFACE
    "${CMAKE_CURRENT_SOURCE_DIR}/include/ArraySequence.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/ArraySequence.tpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/BPlusTree.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/BPlusTree.tpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/BPlusTreeSnapshot.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/BPlusTreeSnapshot.tpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/Complex.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/Complex.tpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/DynamicArray.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/DynamicArray.tpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/exceptions.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/exceptions.tpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/IDictionary.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/LinkedList.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/LinkedList.tpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/ListSequence.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/ListSequence.tpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/Pair.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/Pair.tpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/Person.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/Person.tpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/Sequence.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/Sequence.tpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/Stack.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/Stack.tpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/Tuple.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/Tuple.tpp"
)

if(LAB3_BUILD_GUI)
    add_subdirectory(gui)
endif()

if(LAB3_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
