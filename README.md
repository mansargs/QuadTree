# Quadtree

An interactive 2D quadtree visualization built with C++ and SFML. Click to insert points and watch the tree subdivide in real time. Toggle query mode to search for points inside a rectangular region.

## Screenshots

**Tree visualization** — white outlines show cell boundaries; dots are stored points.

![Quadtree visualization](img/quadtree.png)

**Range query** — press `Q` to enable query mode. The green rectangle follows the mouse; matching points are highlighted in green.

![Range query](img/query.png)

## Features

- Recursive spatial partitioning with configurable node capacity (default: 4 points per cell)
- Interactive point insertion via mouse click
- Range query with live visual feedback
- Clean separation between data structure, rendering, and application logic

## Requirements

- C++17 compiler (GCC, Clang, or MSVC)
- [CMake](https://cmake.org/) 3.10+
- [SFML](https://www.sfml-dev.org/) 2.5+ (graphics, window, system)

### Install SFML (Ubuntu / Debian)

```bash
sudo apt install libsfml-dev
```

## Build

```bash
git clone <https://github.com/mansargs/QuadTree.git>
cd QuadTree

mkdir build && cd build
cmake ..
make
```

Run the executable:

```bash
./quadtree
```

## Controls

| Input | Action |
|-------|--------|
| **Left click** | Insert a point at the cursor position |
| **Q** | Toggle range query mode on/off |
| **Close window** | Exit the application |

In query mode, a green rectangle centered on the mouse selects all points within that region.

## How It Works

A quadtree recursively divides 2D space into four quadrants. Each node stores up to `capacity` points (default 4). When a fifth point would be inserted, the node splits into four children and redistributes its points.

```
┌───────────────┬───────────────┐
│   Northwest   │   Northeast   │
├───────────────┼───────────────┤
│   Southwest   │   Southeast   │
└───────────────┴───────────────┘
```

**Insert** — A point is stored in the current node if there is room. Otherwise the node subdivides and the point is passed to the appropriate child.

**Query** — Given a rectangular range, the tree skips nodes that do not intersect the range, then collects all points inside it. This avoids checking every point in the tree.

## Project Structure

```
QuadTree/
├── include/
│   ├── geometry/
│   │   ├── Point.hpp          # 2D point
│   │   └── Rectangle.hpp      # Axis-aligned bounding box
│   └── Quadtree.hpp           # Core quadtree (no rendering)
├── src/
│   ├── main.cpp               # Entry point
│   ├── Application.hpp        # Window, input, and game loop
│   └── QuadtreeRenderer.hpp   # SFML drawing helpers
├── img/                       # Screenshots
└── CMakeLists.txt
```

| Component | Responsibility |
|-----------|----------------|
| `Quadtree.hpp` | Insert, subdivide, and range query |
| `QuadtreeRenderer.hpp` | Draw cell boundaries and points |
| `Application.hpp` | SFML window, event handling, render loop |

## License

This project is open source. Use and modify it freely.
