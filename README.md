# Topgun 2 Mission Scene

## how to use
Open the Folder in Visual Studio, should work out of the box for Windows.

To use it on Linux, you should have the following packages installed:
```bash
build-essential
cmake
libsdl2-2.0-0
libsdl2-dev
```

To build the project:
```bash
cmake -DCMAKE_BUILD_TYPE=Release -S . -B out/build/release && cmake --build out/build/release
```

And then run the program:
```bash
./out/build/release/topgun
```

## controls

control the debug camera with arrow keys for movement, hold right mouse and move mouse to look around.
control the animation state with 1 and 2 keys, shot rockets with 3.


## preview

![demo gif](https://github.com/dlay/topgun-demo/blob/main/demo.gif?raw=true)