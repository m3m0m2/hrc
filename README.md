# Hyper Rubik Cube

## Overview

This is a cross platform desktop application to play with a Rubik Cube extended
to 4D dimensions.
I wrote this project in 2009 and I released a short video overview on youtube
in January 2010. This project was left abandoned and forgotten, but in
November 2026 I found a 16 year old backup with its code, so I decided to
resurrect the project.

![Old screenshot from 2010](https://github.com/m3m0m2/hrc/blob/main/img/preview-2010-1.png?raw=true)


## Build

The build system uses CMake and requires a C++ compiler and these libraries:

- wxWidgets
- OpenGL
- GLUT

On Ubuntu 24 you can try to install these libraries with:

```
  sudo apt install libwxgtk3.2-dev libopengl-dev libglut3.12
```

To build the project:

```
  mkdir build
  cd build
  cmake ..
  make
```

The generated binary should be found in the src subdirectory.


## License and limitations

This project is currently released under the MIT license.
I reserve all the rights as the owner of this project.

Being this a very old project, which was abandoned for 16 years, the code is not
expected to be perfect considering that this was my first main project a
few years after learning C++.  Even as is, resurrecting this forgotten project
for me is already a major achivement.
