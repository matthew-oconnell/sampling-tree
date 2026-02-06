# sampling-tree

A C++17 library for adaptive spatial caching of expensive 3D/2D scalar field functions using octree/quadtree data structures.

## Overview

`sampling-tree` provides fast evaluation of slow-to-compute scalar fields by adaptively subdividing space and caching samples. It's designed for applications like CFD simulations where functions have regions of high variation that need fine resolution and nearly-constant regions that can use coarse representation.

## Features

- **Template-based design**: `SamplingTree<2>` for 2D (quadtree), `SamplingTree<3>` for 3D (octree)
- **Adaptive subdivision**: Automatically refines where error exceeds tolerance
- **Fast interpolation**: Bilinear (2D) and trilinear (3D) interpolation from cached corner values
- **Configurable**: Control error tolerance and maximum tree depth
- **VTK export**: Visualize tree structure in ParaView or VisIt
- **Header-only**: Just include and use

## Requirements

- C++17 compiler
- CMake 3.14+
- Catch2 v3 (automatically fetched for testing)

## Quick Start

```cpp
#include <sampling_tree/SamplingTree.h>

using namespace sampling_tree;

// Define your expensive function
auto my_func = [](double x, double y, double z) {
    return std::sin(x) * std::cos(y) * std::exp(-z);
};

// Create configuration
SamplingTreeConfig config;
config.error_tolerance = 1e-3;  // Subdivision threshold
config.max_depth = 10;          // Maximum tree depth

// Build the tree
SamplingTree<3> tree({0, 0, 0}, {1, 1, 1}, my_func, config);

// Fast evaluation
double value = tree.evaluate({0.5, 0.5, 0.5});

// Export for visualization
tree.writeVTK("output.vtk", true);  // true = leaves only
```

## Building

```bash
mkdir build && cd build
cmake ..
make
```

## Running Tests

```bash
cd build
ctest
# or
./sampling_tree_tests
```

## Examples

See `tools/visualize_tree.cpp` for a complete example that generates VTK visualizations of various test functions.

```bash
cd build
./visualize_tree output.vtk sine
paraview output_leaves.vtk
```

## API

### Construction

```cpp
SamplingTree<N>(min, max, function, config)
```
- `N`: 2 for 2D, 3 for 3D
- `min`, `max`: Domain bounds as `std::array<double, N>`
- `function`: `std::function<double(double, double, double)>`
- `config`: `SamplingTreeConfig` with error_tolerance and max_depth

### Evaluation

```cpp
double evaluate(const std::array<double, N>& point)
```
Thread-safe evaluation with trilinear/bilinear interpolation. Out-of-bounds points are clamped to domain.

### Inspection

```cpp
int getDepth() const;        // Maximum tree depth
int getLeafCount() const;    // Number of leaf nodes
```

### Export

```cpp
void writeVTK(const std::string& filename, bool leaf_only = false)
```
Export tree structure to VTK format for visualization.

## License

MIT License - see LICENSE file for details.

## Author

Matthew (2026)
