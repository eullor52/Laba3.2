set(LAB3_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/..")

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    cmake_minimum_required(VERSION 3.18)
    project(lab3_2_tests LANGUAGES CXX)

    set(CMAKE_CXX_STANDARD 20)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
    set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

    if(WIN32)
        foreach(_hint
            "C:/vcpkg/installed/x64-mingw-dynamic"
            "C:/googletest/install")
            if(EXISTS "${_hint}")
                list(APPEND CMAKE_PREFIX_PATH "${_hint}")
            endif()
        endforeach()
        list(REMOVE_DUPLICATES CMAKE_PREFIX_PATH)
    endif()

    add_library(lab_core INTERFACE)
    add_library(lab3_2::core ALIAS lab_core)
    target_include_directories(lab_core INTERFACE "${LAB3_ROOT}/include")
    target_compile_features(lab_core INTERFACE cxx_std_20)

    enable_testing()
endif()

option(LAB3_FETCH_GTEST "Download GoogleTest when find_package cannot find it" ON)

find_package(GTest QUIET)

if(NOT GTest_FOUND)
    if(NOT LAB3_FETCH_GTEST)
        find_package(GTest REQUIRED)
    else()
        include(FetchContent)
        FetchContent_Declare(
            googletest
            GIT_REPOSITORY https://github.com/google/googletest.git
            GIT_TAG v1.15.2
            GIT_SHALLOW TRUE
        )
        set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
        set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
        set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
        FetchContent_MakeAvailable(googletest)
    endif()
endif()

add_executable(lab_tests
    test_main.cpp
    test_exceptions.cpp
    test_dynamic_array.cpp
    test_linked_list.cpp
    test_sequence.cpp
    test_array_sequence.cpp
    test_list_sequence.cpp
    test_stack.cpp
    test_pair.cpp
    test_tuple.cpp
    test_person.cpp
    test_complex.cpp
    test_idictionary.cpp
    test_bplus_tree.cpp
    fixtures.hpp
    fixtures.tpp
)

target_include_directories(lab_tests PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}"
)

target_link_libraries(lab_tests PRIVATE
    lab_core
    GTest::gtest
)

if(WIN32 AND TARGET GTest::gtest)
    get_target_property(_gtest_type GTest::gtest TYPE)
    if(_gtest_type STREQUAL "SHARED_LIBRARY")
        add_custom_command(TARGET lab_tests POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "$<TARGET_FILE:GTest::gtest>"
                "$<TARGET_FILE_DIR:lab_tests>"
            COMMENT "Copy gtest runtime next to lab_tests"
        )
    endif()
endif()

include(GoogleTest)
gtest_discover_tests(lab_tests DISCOVERY_MODE PRE_TEST)
