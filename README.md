# OpenGraphL

A simple C application providing graph and functions representation with OpenGL using the GL4D module, with an interactive interface. The user is able to zoom in, zoom out, move around the graph, draw in the window, and reset their position, while seeing the function specified during execution.

<img src="assets/readme-1.png" width=500 alt="Example image">

## Compilation and Execution

To compile the program, simply type in the root folder:

```bash
make
```

To clean the folder, type in the root folder

```bash
make clean
```

Here you can see how to use the executable


```bash
usage: 

./opengraphl EXPRESSION

example: 

./opengraphl "sin(x)"
```

## Common issues

This application presents limits, mainly on the parser dependency(check the **Dependencies** part below). Here could be the explanation of why your expression is rejected.

- The only mathematical symbols accepted by the parser are **+**, **-**, **\*** and **/**. If you use any other symbol(such as √, ², ± and more), the parser will throw a syntax or unrecognised token error.
- The evaluator only expects **one** kind of variable(and not two or more different variables). This variable should be a letter of the uppercase or lowercase alphabet.

These are the most common reasons. You can check out more on the [Equation Solver](https://github.com/SofiaCetin/equation-solver/blob/main/README.md) README.

## Controls
<table>
  <thead>
    <tr>
      <th scope="col">Buttons</th>
      <th scope="col">Command</th>
      <th scope="col">Keybind</th>
    </tr>
  </thead>
  <tbody>
    <tr>
      <th scope="row">
        <img src="assets/plus.bmp">
    </th>
      <td>Zoom in</td>
      <td>Z</td>
    </tr>
    <tr>
      <th scope="row">
        <img src="assets/minus.bmp">
      </th>
      <td>Zoom out</td>
      <td>A</td>
    </tr>
    <tr>
      <th scope="row">
        <img src="assets/magic-pen.bmp">
      </th>
      <td>Draw (freezes controls)</td>
      <td>-</td>
    </tr>
    <tr>
      <th scope="row">
        <img src="assets/rotate-ccw.bmp">
      </th>
      <td>Reset position</td>
      <td>-</td>
    </tr>
        <tr>
      <th scope="row">-</th>
      <td>Move around</td>
      <td>Arrows</td>
    </tr>
  </tbody>
</table>

## Dependencies

This program uses the **[GL4D](https://github.com/noalien/GL4Dummies)** library, a library aimed at OpenGL learning and made by **[Farès Belhadj](https://expreg.org/amsi/C/)**.

The function drawing part depends on one of my other projects, **[Equation Solver](https://github.com/SofiaCetin/equation-solver)**. It is mostly an equation solver but it also has the ability to evaluate an x value in an expression. It also allows the project to not have to be re-compiled to launch it with another function. In the future functions will also be changeable during runtime, which is why I thought it would be relevant to include it.

Anything that links these two projects together, are in the [scripts.c](https://github.com/SofiaCetin/OpenGraphL/blob/main/src/script.c) file.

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
