# Hyper Rubik Cube

## Overview

This is a cross platform desktop application to play with a Rubik Cube extended
to 4D dimensions.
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


## Theory

In a four dimensional Rubik Cube I denote the 4 axes as `x_1, x_2, x_3, x_4`.
The size of the cube is the number of splits present on any axis plus one.
With the term `Cuts` I include the splits and also the front and back face, so
the number of `Cuts` is equal to the size plus one.  For example a normal Rubik
Cube has size 3 because each axis is split by 2 planes and it has 4 `Cuts`.
The game allows playing with sizes != 3.

Any rotation can be identified by a source vector and a destination vector.

As we are only interested in 90 degre rotations preserving the integrity of
each facelet, we use an ordered pair of axes `<x_i, x_j>` to denote a rotation
that will change the vector `x_i` into the vector `x_j` within a given
subspace of the cube. These axes are referred to as the `From` axis and the
`To` axis respectively.  The inverse rotation can be expressed as `<x_j, x_i>`
applied to the same subpace, simply inverting `From` and `To`.

The subspace where the rotation is applied is defined by a `Cut` and by a
`Wise` for each axis orthogonal to both `From` and `To`.  The rest of the
hypercube is not affected by the rotation.

Each facelet has a width of 2 units. The selectable values for the `Cut` range
between `-size` to `+size` with increments multiple of 2.  This was done to
avoid dealing with fractional numbers. For example a cube of size 3 has 4
possible cuts at -3, -1, 1, 3. If I select `Cut x_k = -3` and `Wise x_k = +`
the rotation will be applied to all `x_k >= -3`.
If instead I select for the `Cut x_k = -1` and `Wise x_k = -`, then the
rotation will be applied to just the first section of that axis.

For the representation of a 4D Hyper Cube I've chosen to show the 4th axis as a
sort of depth extruding outside of an inner cube.  This is a neat idea, but the
downside of this is that the outer shell needs to be hidden to peek inside the
cube. To do so it's possible to toggle the `cover` checkbox. Alternatively it's
also possible to add additional views focusing on a specific subspace.  For
example it's possible to add a second view with a 3D cube representing just the
outer shell and this is defined by `x_4 = size`.


## History

I wrote this project in 2009 and in January 2010 I even released
[A short video overview on youtube](https://youtu.be/JUUI308Ykdg?si=IQiZnvVsIegQlYjw).

This project was left abandoned and forgotten, but in November 2026 I found a
16 year old backup with this code, so I decided to resurrect it. I fixed
several issues largely caused by breaking changes in wxWidgets. I cleaned up
the code a bit, made just a few minor improvements and I decided to release it
publicly.

This was my first main project just a few years after learning C++.  It's not
meant to be perfect, but resurrecting this forgotten project for me is already
a major achivement.


## License and author

This project is owned by the author Mauro Meneghin.
The code is currently released under the [MIT license](LICENSE).
