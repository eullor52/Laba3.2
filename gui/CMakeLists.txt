cmake_minimum_required(VERSION 3.16)
project(lab3_2)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Charts)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Charts)

add_executable(lab3_2
        main.cpp
        MainWindow.h
        MainWindow.cpp
        DataManager.h
        KeyPanel.h
        ValuePanel.h
        PersonModul.cpp
        PersonModul.h
        IndexController.h
        TypedDataManager.h
        KeyBlock.h
)

target_include_directories(lab3_2 PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/../include"
)

target_link_libraries(lab3_2 PRIVATE
        Qt${QT_VERSION_MAJOR}::Widgets
        Qt${QT_VERSION_MAJOR}::Charts
)

if (WIN32)
    get_target_property(_qmake_executable Qt${QT_VERSION_MAJOR}::qmake IMPORTED_LOCATION)
    get_filename_component(_qt_bin_dir "${_qmake_executable}" DIRECTORY)
    find_program(WINDEPLOYQT_EXECUTABLE windeployqt HINTS "${_qt_bin_dir}")

    add_custom_command(TARGET lab3_2 POST_BUILD
            COMMAND "${WINDEPLOYQT_EXECUTABLE}"
            --no-translations
            "$<TARGET_FILE:lab3_2>"
            COMMENT "Deploying Qt DLLs..."
    )
endif()