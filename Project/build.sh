#!/bin/bash
cmake -S ../Framework -B ../Framework/build
cmake --build ../Framework/build
cp ../Framework/build/libFrameworkRelease.so.0.0.1 ./
#mv libFrameworkRelease.so.0.0.1 FrameworkRelease.so

export LD_LIBRARY_PATH=./
# Compiler and flags
CXX=g++
CXXFLAGS="-std=c++11 -Wall"

# Source files
SOURCES="game.cpp Player.cpp Hitbox.cpp Platform.cpp RandomFunction.cpp Projectile.cpp Monster.cpp Ability.cpp AbilityListener.cpp Observer.cpp Turret.cpp"

# Libraries
LIBS="libFrameworkRelease.so.0.0.1 -lSDL2 -lSDL2_image"

# Output executable
OUTPUT="game"

# Compile command
$CXX $CXXFLAGS -o $OUTPUT $SOURCES $LIBS

