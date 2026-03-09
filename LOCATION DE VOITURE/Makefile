# Snake Game - Makefile for MinGW
# Requires raylib installed at C:\raylib

RAYLIB_PATH = C:/raylib/raylib-5.0_win64_mingw-w64

CXX = C:/w64devkit/w64devkit/bin/g++
CXXFLAGS = -std=c++14 -Wall -I"$(RAYLIB_PATH)/include"
LDFLAGS = -L"$(RAYLIB_PATH)/lib" -lraylib -lopengl32 -lgdi32 -lwinmm -static

TARGET = snake.exe
SRC = main.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET) $(LDFLAGS)

clean:
	del /Q $(TARGET) 2>nul

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run
