# OpenGraphL

A simple C application providing graph and functions representation with OpenGL using the GL4D module, with an interactive interface. The user is able to zoom in, zoom out, move around the graph, draw in the window, and reset their position, while seeing the function specified during execution.

```bash
usage: 

./opengraphl EXPRESSION

example: 

./opengraphl "2x+3"
```

## Dependencies

The function drawing part depends on one of my other projects, **[Equation Solver](https://github.com/SofiaCetin/equation-solver)**. It is mostly an equation solver but it also has the ability to evaluate an x value in an expression. It also allows the project to not have to be re-compiled to launch it with another function. In the future functions will also be changeable during runtime, which is why I thought it would be relevant to include it.

Anything that links these two projects together, are in the **[scripts.c](https://github.com/SofiaCetin/OpenGraphL/blob/main/src/script.c)** file.

Beware that this dependency may present some limitation or specific mathematical syntax. Not every symbol or function is parseable yet, you may refer to the [README](https://github.com/SofiaCetin/equation-solver/blob/main/README.md), especially the **Functions Table** part.

*For instance, the square root symbol is not recognized. Instead you may use the function sqrt in your expression.*

## Architecture

Quick description of how the project is organized.

**[graph.c](https://github.com/SofiaCetin/OpenGraphL/blob/main/src/graph.c)** - Functions related to graph creation, modification and drawing

**[misc.c](https://github.com/SofiaCetin/OpenGraphL/blob/main/src/misc.c)** - Lines algorithm(Horizontal, vertical, Bresenham's)

**[gui.c](https://github.com/SofiaCetin/OpenGraphL/blob/main/src/gui.c)** - Code for the interface(toolbar and buttons)

**[script.c](https://github.com/SofiaCetin/OpenGraphL/blob/main/src/script.c)** - Code for the function parsing and evaluation

## Future implementations

- Text rendering
- Changing functions during runtime with a new button
- Function expression in form of text at the top left of the window
- Coordinates where the mouse clicked, on the top right

## Sources and Special Thanks

- [Based my project on this file,](https://code.up8.edu/amsi/capg/src/branch/main/01_GL4D_beginners/sc_00_03_paint-0.1.tgz) by [Farès Belhadj, university lecturer at Université Paris 8](https://expreg.org/amsi/C/)
- [GL4D](https://github.com/noalien/GL4Dummies)
- [GL4D documentation](https://gl4d.api8.fr/doxygen/html/index.html)
- [SDL2](https://github.com/libsdl-org/SDL/tree/SDL2)
- [Equation solver](https://github.com/SofiaCetin/equation-solver)
- [Bresenham's algorithm](https://fr.wikipedia.org/wiki/Algorithme_de_trac%C3%A9_de_segment_de_Bresenham)
