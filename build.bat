@echo off
rem Build the reservoir management system (ui_app.exe)
g++ -std=c++17 -Iinclude -o ui_app.exe ui/main.cpp ui/Menu.cpp src/FileManager.cpp src/HashTable.cpp src/ReservoirList.cpp src/Search.cpp src/Sort.cpp
if %errorlevel%==0 (
    echo Build OK: ui_app.exe
) else (
    echo Build FAILED
)
