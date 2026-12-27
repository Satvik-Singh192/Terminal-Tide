# Terminal-Tide

Terminal-Tide is a terminal-based 2D fluid simulator written in C++. It takes any plain-text file as input, turns its contents into fluid particles and solid walls, and simulates them in real time directly inside your terminal.

You can create custom containers, waterfalls, obstacles, or even pass in a source code file and watch its contents melt into fluid.

## Demo

<video src="./assets/demo.mp4" controls muted loop playsinline></video>

## Getting Started

All you need is a C++17-compatible compiler and a terminal. No external libraries or dependencies are required.

Clone the repository:

```bash
https://github.com/Satvik-Singh192/Terminal-Tide
cd Terminal-Tide
```

Compile and run:

```bash
g++ -std=c++17 -O2 main.cpp -o main
./main target.txt
```

## Try Your Own Files

Terminal-Tide can take any plain-text file as input, including `.txt`, `.cpp`, `.py`, `.md`, and more.

The input is interpreted as follows:

- `#` -> Solid, stationary walls.
- Spaces -> Empty space.
- Everything else -> Fluid particles.

For example, create a file called `tank.txt`:

```text
#                       #
#                :)     #
#                       #
#  i am about to        #
#   become water        #
#                 hehe  #
#                       #
#########################
```

Run it:

```bash
./main tank.txt
```

Or, for something more chaotic, feed it its own source code:

```bash
./main main.cpp
```

You can experiment with different layouts, containers and obstacles to create your own simulations.

Press `Ctrl+C` to stop the simulation.

## Inspiration

Inspired by [Yusuke Endoh's winning entry in IOCCC 2012](https://www.ioccc.org/2012/endoh1/).

I wanted to see if I could recreate something similar in readable C++ without relying on external physics or graphics libraries. This is the result.