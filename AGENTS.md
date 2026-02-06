# Sampling Tree - Design Summary

## Project Overview

A C++17 library for adaptive spatial caching of expensive 3D/2D scalar field functions. Designed for CFD applications where the underlying function has regions of high variation/curvature and regions that are nearly constant.

## Core Requirements

- **Input**: `std::function<double(double, double, double)>` - slow function to cache
- **Output**: Fast `double evaluate(x, y, z)` method on finalized structure
- **Memory Layout**: Structure of Arrays (SoA) format after finalization
- **Build Process**: Dynamic allocation during build → `finalize()` → SoA read-only structure

## Design Decisions

### Spatial Data Structure: Octree (3D) / Quadtree (2D)

**Why?**
- Adaptive resolution: fine subdivision where needed, coarse where constant
- Memory efficient: only store detail where it matters
- SoA-friendly: can be linearized into flat arrays after building

### Template-Based Dimension Handling

Use `SamplingTree<N>` where `N = 2` or `N = 3`:
- `SamplingTree<2>`: Quadtree with bilinear interpolation
- `SamplingTree<3>`: Octree with trilinear interpolation
- Compile-time optimization, cleaner API

### Interpolation Strategy

**Trilinear (3D) / Bilinear (2D)**
- Store 8 corner values for 3D leaves (4 for 2D)
- Sweet spot for performance vs accuracy
- Higher-order (tricubic) requires 64 samples - too expensive for typical use case

### Invalid Domain Points

Some points inside AABB may be outside the actual CFD domain:
- Function should handle/signal invalid points during build
- Evaluation should return appropriate value for invalid regions (NaN or optional)

### Configuration Parameters

- **Domain bounds**: AABB specified at construction `[xmin,xmax] × [ymin,ymax] × [zmin,zmax]`
- **Error tolerance**: Configurable subdivision threshold (default: 1e-3)
- **Max depth**: Configurable maximum tree depth (prevents runaway subdivision)

### Thread Safety

- **Build phase**: Does NOT need to be thread-safe
- **Evaluation phase**: MUST be thread-safe (read-only after finalize())

## Implementation Plan

### Build System

- Modern CMake-based build
- C++17 standard
- Catch2 for unit testing
- TDD approach

### Project Structure

```
sampling-tree/
├── include/
│   └── sampling_tree/
│       ├── SamplingTree.h
│       └── BoundingBox.h
├── src/
│   └── (implementation files)
├── tests/
│   └── (Catch2 test files)
├── tools/
│   └── (command-line utilities)
└── CMakeLists.txt
```

### TDD Test Order

1. BoundingBox basics - `contains(x,y,z)`, construction, valid bounds
2. SamplingTree construction - create with domain bounds and simple constant function
3. Single-node evaluation - evaluate on tree with no subdivision
4. Octree subdivision - verify node splits into 8 children with proper bounds
5. Leaf finding - traverse tree to find leaf containing query point
6. Adaptive subdivision - build tree with error threshold
7. Finalize and evaluate - convert to SoA format, verify evaluation works

### SoA Layout (Post-Finalize)

Arrays to store:
- `node_bounds[]` - bounding boxes for each node
- `node_children[]` - child indices (-1 for leaves)
- `leaf_data[]` - corner values for interpolation (leaves only)

## Use Case Context

**Immediate Application**: 2D CFD domain
- Highly anisotropic trimesh with 50-100k triangles
- Need fast queries after expensive initial sampling
- Must handle both 2D and 3D cases elegantly

## Library Name

**sampling-tree** - descriptive and clean
- Main class: `SamplingTree<N>`
- Namespace: `sampling_tree`

## Style
Do not use doxygen style comments
