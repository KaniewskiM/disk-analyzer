cmake_minimum_required(VERSION 3.16)
project(DiskAnalyzer VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Automatyczne wsparcie dla Qt5 lub Qt6
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core Gui Widgets Network)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core Gui Widgets Network)

add_executable(DiskAnalyzer
    main.cpp
    mainwindow.cpp mainwindow.h
    scanner.cpp scanner.h
    stylesheet.h
    filetablemodel.cpp filetablemodel.h
    aianalyzer.cpp aianalyzer.h
)

target_link_libraries(DiskAnalyzer PRIVATE 
    Qt${QT_VERSION_MAJOR}::Core 
    Qt${QT_VERSION_MAJOR}::Gui 
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::Network
)
