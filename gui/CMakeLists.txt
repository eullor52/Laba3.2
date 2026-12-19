set(LAB3_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/..")

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    cmake_minimum_required(VERSION 3.18)
    project(lab3_2_gui LANGUAGES CXX)

    set(CMAKE_CXX_STANDARD 20)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
    set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

    if(WIN32)
        foreach(_hint "C:/Qt/6.12.0/mingw_64")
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
endif()

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Charts)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Charts)

add_executable(lab3_2
    "${LAB3_ROOT}/tempCode/main.cpp"
    "${LAB3_ROOT}/tempCode/PersonModul.cpp"
    "${LAB3_ROOT}/tempCode/PersonModul.h"
    MainWindow.cpp
    MainWindow.h
    MainWindow.tpp
    DataManager.h
    IndexController.h
    KeyBlock.h
    KeyPanel.h
    KeyPanel.tpp
    ValuePanel.h
    ValuePanel.tpp
    TypedModul.h
    TypedDataManager.h
    TypedDataManager.tpp
    TypedIndexController.h
    TypedIndexController.tpp
    TreeDiagram.h
    TreeDiagram.tpp
)

target_include_directories(lab3_2 PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${LAB3_ROOT}/tempCode"
)

target_link_libraries(lab3_2 PRIVATE
    lab_core
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::Charts
)

if(WIN32)
    get_target_property(_qmake_executable Qt${QT_VERSION_MAJOR}::qmake IMPORTED_LOCATION)
    get_filename_component(_qt_bin_dir "${_qmake_executable}" DIRECTORY)
    find_program(WINDEPLOYQT_EXECUTABLE windeployqt HINTS "${_qt_bin_dir}")
    if(WINDEPLOYQT_EXECUTABLE)
        add_custom_command(TARGET lab3_2 POST_BUILD
            COMMAND "${WINDEPLOYQT_EXECUTABLE}"
                --no-translations
                "$<TARGET_FILE:lab3_2>"
            COMMENT "Deploying Qt runtime next to lab3_2"
        )
    else()
        message(WARNING "windeployqt not found; Qt DLLs will not be copied next to lab3_2")
    endif()
endif()
