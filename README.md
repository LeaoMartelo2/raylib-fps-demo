# Raylib FPS demo

Small example using raylib with quake-inspired movement and SAT collision with support for ramps and non-aligned rectangular shapes.

This is a extracted and modified code from [my other project](https://github.com/LeaoMartelo2/wireframe_game) and [this other example](https://github.com/LeaoMartelo2/raylib-3D-collision-demo), simplified to be a template / example of 3D collisions and quake inspired first person movement in raylib.

## This is in no way the best or most efficient, it's very bare bones and it's only here to serve as a example. 

## Buildiing

Main build target is `Linux x86_64`, but can be cross-compiled to `Windows x64` trough `mingw-gcc`

Simply run `make` or `make win` to build
Uses `clang` for Linux / posix and `x86_64-w64-mingw32` for windows

### Current issues:
- Ramps / slopes can be climbed in way too steep angles, more than intended.
- Ramps / slopes give a huge speed boost when walking off them in steeper angles
