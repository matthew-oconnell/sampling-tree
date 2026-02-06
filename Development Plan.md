
## Development Plan

### Milestone 1: Project Setup & BoundingBox
**Capability**: Basic project infrastructure with working build and test system

**Deliverables**:
- CMakeLists.txt with C++17, Catch2 integration
- Directory structure (include/, src/, tests/, tools/)
- BoundingBox class for N-dimensional AABBs

**Tests**:
- BoundingBox construction (valid/invalid bounds)
- `contains(point)` for points inside/outside/on boundary
- BoundingBox splitting (subdivide into 2^N children)
- Corner extraction (`getCorner(index)`)

**Output**: Can build, run tests, have reliable spatial bounds checking

---

### Milestone 2: Basic Tree Structure (No Subdivision)
**Capability**: Can construct a single-node tree and query it

**Deliverables**:
- `SamplingTree<N>` template class
- Constructor: takes bounds, function, config
- Single root node (no subdivision yet)
- Basic `evaluate(x, y, z)` that returns root value

**Tests**:
- Construct `SamplingTree<3>` with constant function
- Construct `SamplingTree<2>` with constant function
- Evaluate at various points (all return same value)
- Evaluate outside bounds (throw or return NaN)
- Different domain bounds (non-unit cube)

**Output**: Can cache a trivial constant function and query it

---

### Milestone 3: Dynamic Tree Building (Subdivision Logic)
**Capability**: Tree adaptively subdivides based on error threshold

**Deliverables**:
- Recursive subdivision algorithm
- Error metric (sample at children vs parent interpolation)
- Respect max_depth configuration
- Store function values at leaf corners

**Tests**:
- Linear function → minimal subdivision
- Step function → subdivides at discontinuity
- Sinusoidal function → more subdivision in high-curvature regions
- Max depth limiting (prevent infinite subdivision)
- 2D vs 3D subdivision (4 vs 8 children)

**Output**: Tree structure adapts to function complexity

---

### Milestone 4: Tree Traversal & Interpolation
**Capability**: Fast leaf lookup and accurate interpolation

**Deliverables**:
- `findLeaf(x, y, z)` traversal
- Trilinear interpolation (3D)
- Bilinear interpolation (2D)
- Handle edge cases (point exactly on boundary)

**Tests**:
- Find leaf containing query point
- Interpolation accuracy for linear functions (should be exact)
- Interpolation for quadratic function (measure error)
- Query points at leaf boundaries
- Performance test (many queries)

**Output**: Can accurately evaluate cached function at any point

---

### Milestone 5: Finalize & Structure of Arrays
**Capability**: Convert to cache-friendly SoA layout

**Deliverables**:
- `finalize()` method
- Flatten tree into arrays:
  - `node_bounds_min_`, `node_bounds_max_`
  - `node_children_` (child indices or -1)
  - `leaf_corners_` (values for interpolation)
- Update `evaluate()` to use SoA
- Prevent modification after finalize

**Tests**:
- Build tree, finalize, verify evaluation still works
- Check memory layout is contiguous
- Cannot modify after finalize
- Finalize with no subdivision (single node)
- Finalize with deep tree
- Compare evaluation before/after finalize (same results)

**Output**: Production-ready read-only structure with optimal memory layout

---

### Milestone 6: Thread Safety & Performance
**Capability**: Thread-safe queries with good performance

**Deliverables**:
- Verify thread-safe evaluation (const correctness)
- Add `const` to all query methods
- Performance benchmarks

**Tests**:
- Multi-threaded evaluation (verify no races)
- Benchmark: queries/second
- Memory usage measurement
- Cache locality analysis (optional)

**Output**: Library safe for parallel use cases

---

### Milestone 7: Invalid Domain Handling
**Capability**: Gracefully handle points outside CFD domain

**Deliverables**:
- Function signature: `std::optional<double>` or sentinel value
- Propagate invalid values through tree
- Return NaN or optional for invalid queries

**Tests**:
- Function returns invalid for some points
- Tree handles mixed valid/invalid regions
- Evaluate in invalid region returns appropriate value
- Subdivision stops at invalid boundaries

**Output**: Robust handling of sparse domains

---

### Milestone 8: Command-Line Tools
**Capability**: Practical utilities for testing and visualization

**Deliverables**:
- `sample_function`: Build tree from analytical function, export
- `query_tree`: Load tree, query at points
- `visualize_tree`: Export tree structure (JSON/VTK for plotting)

**Tests**:
- Integration tests using tools
- Verify tool output formats

**Output**: Usable toolkit for development and debugging

---

### Milestone 9: Optimization & Polish
**Capability**: Production-ready library

**Deliverables**:
- Optimize hot paths (profiling)
- Add move semantics
- Documentation (README, API docs)
- Example code

**Tests**:
- Regression tests for performance
- Edge case collection

**Output**: Polished, documented library ready for real use
