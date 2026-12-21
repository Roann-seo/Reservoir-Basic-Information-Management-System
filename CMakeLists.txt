cmake_minimum_required(VERSION 3.16)
project(reservoir-management)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 头文件目录
include_directories(include)

# UI 界面程序（你写的这部分）
add_executable(ui_app
    ui/main.cpp
    ui/Menu.cpp
    src/FileManager.cpp
    src/HashTable.cpp
    src/ReservoirList.cpp
    src/Search.cpp
    src/Sort.cpp
)