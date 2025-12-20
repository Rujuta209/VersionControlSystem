@echo off
REM Time Travelling File System - Windows Run Script

echo Compiling...
g++ -std=c++17 -O2 -o filesystem.exe Time-Travelling_File_System.cpp

if %errorlevel% neq 0 (
    echo Compilation failed!
    pause
    exit /b 1
)

echo Running...
filesystem.exe
