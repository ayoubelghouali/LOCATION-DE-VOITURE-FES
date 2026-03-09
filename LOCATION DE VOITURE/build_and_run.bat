@echo off
set PATH=C:\w64devkit\w64devkit\bin;%PATH%
echo Compiling Snake Game...
g++ -std=c++14 -Wall -I"C:/raylib/raylib-5.0_win64_mingw-w64/include" main.cpp -o snake.exe -L"C:/raylib/raylib-5.0_win64_mingw-w64/lib" -lraylib -lopengl32 -lgdi32 -lwinmm -static
if %ERRORLEVEL% == 0 (
    echo Compilation successful!
    echo Running snake.exe...
    snake.exe
) else (
    echo Compilation failed!
    pause
)
