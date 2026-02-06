#pragma once

#include "BoundingBox.h"
#include <functional>
#include <array>
#include <cmath>
#include <limits>
#include <memory>
#include <vector>
#include <fstream>
#include <string>
#include <stdexcept>

namespace sampling_tree {

/**
 * @brief Configuration parameters for SamplingTree
 */
struct SamplingTreeConfig {
    double error_tolerance = 1e-3;  ///< Error threshold for subdivision
    int max_depth = 10;              ///< Maximum tree depth to prevent runaway subdivision
};

/**
 * @brief Adaptive spatial tree for caching expensive scalar field functions
 * 
 * @tparam N Spatial dimension (2 or 3)
 */
template<size_t N>
class SamplingTree {
public:
    using Point = std::array<double, N>;
    using ScalarFunction = std::function<double(double, double, double)>;
    
    /**
     * @brief Construct a sampling tree
     * 
     * @param min Minimum corner of domain bounding box
     * @param max Maximum corner of domain bounding box
     * @param func Scalar field function to cache
     * @param config Configuration parameters
     */
    SamplingTree(const Point& min, const Point& max, 
                 const ScalarFunction& func, 
                 const SamplingTreeConfig& config)
        : bounds_(min, max)
        , func_(func)
        , config_(config)
        , finalized_(false)
    {
        // Build the tree with adaptive subdivision
        root_ = buildTree(bounds_, 0);
    }
    
    /**
     * @brief Evaluate the cached function at a point
     * 
     * @param point Query point
     * @return Interpolated value at point (clamped to bounds if outside)
     */
    double evaluate(const Point& point) const {
        // Clamp point to bounds
        Point clamped_point = clampToBounds(point);
        
        // Find the leaf containing this point
        const TreeNode* leaf = findLeaf(root_.get(), clamped_point);
        
        if (!leaf) {
            return std::numeric_limits<double>::quiet_NaN();
        }
        
        // Interpolate using corner values
        return interpolate(leaf, clamped_point);
    }    
    /**
     * @brief Compute the gradient of the cached function at a point
     * 
     * @param point Query point
     * @return Gradient vector at the point
     */
    Point gradient(const Point& point) const {
        // Clamp point to bounds
        Point clamped_point = clampToBounds(point);
        
        // Find the leaf containing this point
        const TreeNode* leaf = findLeaf(root_.get(), clamped_point);
        
        if (!leaf) {
            Point result;
            result.fill(std::numeric_limits<double>::quiet_NaN());
            return result;
        }
        
        return computeGradient(leaf, clamped_point);
    }    
    /**
     * @brief Get the maximum depth of the tree
     */
    int getDepth() const {
        return computeDepth(root_.get());
    }
    
    /**
     * @brief Get the number of leaf nodes
     */
    int getLeafCount() const {
        return computeLeafCount(root_.get());
    }
    
    /**
     * @brief Finalize the tree structure (converts to SoA format)
     * 
     * Will be implemented in Milestone 5
     */
    void finalize() {
        // TODO: Implement in Milestone 5
        finalized_ = true;
    }
    
    /**
     * @brief Write tree structure to VTK file for visualization
     * 
     * @param filename Output VTK filename
     * @param leaf_only If true, only write leaf nodes; if false, write all nodes
     */
    void writeVTK(const std::string& filename, bool leaf_only = false) const {
        std::ofstream file(filename);
        if (!file.is_open()) {
            throw std::runtime_error("Failed to open file: " + filename);
        }
        
        // Collect all nodes
        std::vector<const TreeNode*> nodes;
        std::vector<int> depths;
        collectNodes(root_.get(), 0, leaf_only, nodes, depths);
        
        // VTK header
        file << "# vtk DataFile Version 3.0\n";
        file << "SamplingTree Structure\n";
        file << "ASCII\n";
        file << "DATASET UNSTRUCTURED_GRID\n";
        
        // Points (8 corners per box for 3D, 4 for 2D)
        const size_t corners_per_box = 1 << N;
        file << "POINTS " << (nodes.size() * corners_per_box) << " float\n";
        
        // VTK vertex ordering for hexahedron: edges connect bottom[i] to top[i]
        // Bottom face (z=min): 0=(xmin,ymin), 1=(xmax,ymin), 2=(xmax,ymax), 3=(xmin,ymax)
        // Top face (z=max): 4=(xmin,ymin), 5=(xmax,ymin), 6=(xmax,ymax), 7=(xmin,ymax)
        // Same XY winding for both faces (one normal in, one out)
        // Our bit ordering: bit0=x, bit1=y, bit2=z
        const std::array<size_t, 8> point_ordering_3d = {0, 1, 3, 2, 4, 5, 7, 6};
        const std::array<size_t, 4> point_ordering_2d = {0, 1, 3, 2};
        
        for (const auto* node : nodes) {
            if constexpr (N == 2) {
                for (size_t i = 0; i < corners_per_box; ++i) {
                    Point corner = node->bounds.getCorner(point_ordering_2d[i]);
                    file << corner[0] << " " << corner[1] << " 0.0\n";
                }
            } else {
                for (size_t i = 0; i < corners_per_box; ++i) {
                    Point corner = node->bounds.getCorner(point_ordering_3d[i]);
                    file << corner[0] << " " << corner[1] << " " << corner[2] << "\n";
                }
            }
        }
        
        // Cells (each box is one cell)
        const size_t cell_size = corners_per_box + 1;  // num_points + point_indices
        file << "CELLS " << nodes.size() << " " << (nodes.size() * cell_size) << "\n";
        
        // Since points are now in VTK order, cells just reference them sequentially
        for (size_t box_idx = 0; box_idx < nodes.size(); ++box_idx) {
            file << corners_per_box;
            for (size_t i = 0; i < corners_per_box; ++i) {
                file << " " << (box_idx * corners_per_box + i);
            }
            file << "\n";
        }
        
        // Cell types
        file << "CELL_TYPES " << nodes.size() << "\n";
        const int vtk_type = (N == 2) ? 9 : 12;  // VTK_QUAD=9, VTK_HEXAHEDRON=12
        for (size_t i = 0; i < nodes.size(); ++i) {
            file << vtk_type << "\n";
        }
        
        // Cell data - add depth and average value
        file << "CELL_DATA " << nodes.size() << "\n";
        
        // Depth
        file << "SCALARS depth int 1\n";
        file << "LOOKUP_TABLE default\n";
        for (int depth : depths) {
            file << depth << "\n";
        }
        
        // Average value at cell center
        file << "SCALARS value float 1\n";
        file << "LOOKUP_TABLE default\n";
        for (const auto* node : nodes) {
            Point center = node->bounds.getCenter();
            double value;
            if (node->isLeaf()) {
                value = interpolate(node, center);
            } else {
                value = evaluateFunction(center);
            }
            file << value << "\n";
        }
        
        // Is leaf flag
        file << "SCALARS is_leaf int 1\n";
        file << "LOOKUP_TABLE default\n";
        for (const auto* node : nodes) {
            file << (node->isLeaf() ? 1 : 0) << "\n";
        }
        
        file.close();
    }
    
private:
    struct TreeNode {
        BoundingBox<N> bounds;
        std::vector<std::unique_ptr<TreeNode>> children;  // Empty for leaves
        std::vector<double> corner_values;  // Only for leaves (2^N values)
        
        TreeNode(const BoundingBox<N>& b) : bounds(b) {}
        
        bool isLeaf() const { return children.empty(); }
    };
    
    /**
     * @brief Recursively build the tree
     */
    std::unique_ptr<TreeNode> buildTree(const BoundingBox<N>& bounds, int depth) {
        auto node = std::make_unique<TreeNode>(bounds);
        
        // Sample at all corners
        const size_t num_corners = 1 << N;  // 2^N
        std::vector<double> corner_values(num_corners);
        
        for (size_t i = 0; i < num_corners; ++i) {
            Point corner = bounds.getCorner(i);
            corner_values[i] = evaluateFunction(corner);
        }
        
        // Check if we should subdivide
        bool should_subdivide = false;
        
        if (depth < config_.max_depth) {
            // Compute error metric: compare center value to interpolated value
            Point center = bounds.getCenter();
            double actual_value = evaluateFunction(center);
            double interpolated_value = interpolateFromCorners(corner_values, center, bounds);
            double error = std::abs(actual_value - interpolated_value);
            
            if (error > config_.error_tolerance) {
                should_subdivide = true;
            }
        }
        
        if (should_subdivide) {
            // Subdivide into 2^N children
            auto child_boxes = bounds.subdivide();
            node->children.reserve(child_boxes.size());
            
            for (const auto& child_box : child_boxes) {
                node->children.push_back(buildTree(child_box, depth + 1));
            }
        } else {
            // This is a leaf - store corner values
            node->corner_values = std::move(corner_values);
        }
        
        return node;
    }
    
    /**
     * @brief Evaluate the function at a point
     */
    double evaluateFunction(const Point& point) const {
        if constexpr (N == 2) {
            return func_(point[0], point[1], 0.0);
        } else if constexpr (N == 3) {
            return func_(point[0], point[1], point[2]);
        }
    }
    
    /**
     * @brief Interpolate from corner values
     */
    double interpolateFromCorners(const std::vector<double>& corner_values,
                                   const Point& point,
                                   const BoundingBox<N>& bounds) const {
        // Compute normalized coordinates [0, 1] within the box
        Point t;
        const Point& min = bounds.getMin();
        const Point& max = bounds.getMax();
        
        for (size_t i = 0; i < N; ++i) {
            t[i] = (point[i] - min[i]) / (max[i] - min[i]);
            // Clamp to [0, 1] for safety
            t[i] = std::max(0.0, std::min(1.0, t[i]));
        }
        
        if constexpr (N == 2) {
            // Bilinear interpolation
            double v00 = corner_values[0];  // (0, 0)
            double v10 = corner_values[1];  // (1, 0)
            double v01 = corner_values[2];  // (0, 1)
            double v11 = corner_values[3];  // (1, 1)
            
            double v0 = v00 * (1.0 - t[0]) + v10 * t[0];
            double v1 = v01 * (1.0 - t[0]) + v11 * t[0];
            
            return v0 * (1.0 - t[1]) + v1 * t[1];
        } else if constexpr (N == 3) {
            // Trilinear interpolation
            double c000 = corner_values[0];
            double c100 = corner_values[1];
            double c010 = corner_values[2];
            double c110 = corner_values[3];
            double c001 = corner_values[4];
            double c101 = corner_values[5];
            double c011 = corner_values[6];
            double c111 = corner_values[7];
            
            // Interpolate along x
            double c00 = c000 * (1.0 - t[0]) + c100 * t[0];
            double c10 = c010 * (1.0 - t[0]) + c110 * t[0];
            double c01 = c001 * (1.0 - t[0]) + c101 * t[0];
            double c11 = c011 * (1.0 - t[0]) + c111 * t[0];
            
            // Interpolate along y
            double c0 = c00 * (1.0 - t[1]) + c10 * t[1];
            double c1 = c01 * (1.0 - t[1]) + c11 * t[1];
            
            // Interpolate along z
            return c0 * (1.0 - t[2]) + c1 * t[2];
        }
    }
    
    /**
     * @brief Find the leaf node containing a point
     */
    const TreeNode* findLeaf(const TreeNode* node, const Point& point) const {
        if (!node) {
            return nullptr;
        }
        
        if (node->isLeaf()) {
            return node;
        }
        
        // Find which child contains the point
        for (const auto& child : node->children) {
            if (child->bounds.contains(point)) {
                return findLeaf(child.get(), point);
            }
        }
        
        // If point is exactly on boundary between children, pick first one
        // This shouldn't happen often due to clamping
        if (!node->children.empty()) {
            return findLeaf(node->children[0].get(), point);
        }
        
        return nullptr;
    }
    
    /**
     * @brief Interpolate value at a point within a leaf
     */
    double interpolate(const TreeNode* leaf, const Point& point) const {
        return interpolateFromCorners(leaf->corner_values, point, leaf->bounds);
    }
    
    /**
     * @brief Compute gradient at a point within a leaf
     */
    Point computeGradient(const TreeNode* leaf, const Point& point) const {
        const Point& min = leaf->bounds.getMin();
        const Point& max = leaf->bounds.getMax();
        
        // Compute normalized coordinates [0, 1]
        Point t;
        for (size_t i = 0; i < N; ++i) {
            t[i] = (point[i] - min[i]) / (max[i] - min[i]);
            t[i] = std::max(0.0, std::min(1.0, t[i]));
        }
        
        Point grad;
        
        if constexpr (N == 2) {
            // Bilinear interpolation gradient
            double v00 = leaf->corner_values[0];
            double v10 = leaf->corner_values[1];
            double v01 = leaf->corner_values[2];
            double v11 = leaf->corner_values[3];
            
            // df/dt_x = (v10 - v00)*(1-ty) + (v11 - v01)*ty
            double df_dtx = (v10 - v00) * (1.0 - t[1]) + (v11 - v01) * t[1];
            
            // df/dt_y = (v01 - v00)*(1-tx) + (v11 - v10)*tx
            double df_dty = (v01 - v00) * (1.0 - t[0]) + (v11 - v10) * t[0];
            
            // Transform from normalized to world coordinates
            grad[0] = df_dtx / (max[0] - min[0]);
            grad[1] = df_dty / (max[1] - min[1]);
            
        } else if constexpr (N == 3) {
            // Trilinear interpolation gradient
            double c000 = leaf->corner_values[0];
            double c100 = leaf->corner_values[1];
            double c010 = leaf->corner_values[2];
            double c110 = leaf->corner_values[3];
            double c001 = leaf->corner_values[4];
            double c101 = leaf->corner_values[5];
            double c011 = leaf->corner_values[6];
            double c111 = leaf->corner_values[7];
            
            // df/dt_x = sum of terms with x-derivative
            double df_dtx = (c100 - c000) * (1.0 - t[1]) * (1.0 - t[2]) +
                           (c110 - c010) * t[1] * (1.0 - t[2]) +
                           (c101 - c001) * (1.0 - t[1]) * t[2] +
                           (c111 - c011) * t[1] * t[2];
            
            // df/dt_y = sum of terms with y-derivative
            double df_dty = (c010 - c000) * (1.0 - t[0]) * (1.0 - t[2]) +
                           (c110 - c100) * t[0] * (1.0 - t[2]) +
                           (c011 - c001) * (1.0 - t[0]) * t[2] +
                           (c111 - c101) * t[0] * t[2];
            
            // df/dt_z = sum of terms with z-derivative
            double df_dtz = (c001 - c000) * (1.0 - t[0]) * (1.0 - t[1]) +
                           (c101 - c100) * t[0] * (1.0 - t[1]) +
                           (c011 - c010) * (1.0 - t[0]) * t[1] +
                           (c111 - c110) * t[0] * t[1];
            
            // Transform from normalized to world coordinates
            grad[0] = df_dtx / (max[0] - min[0]);
            grad[1] = df_dty / (max[1] - min[1]);
            grad[2] = df_dtz / (max[2] - min[2]);
        }
        
        return grad;
    }
    
    /**
     * @brief Compute tree depth recursively
     */
    int computeDepth(const TreeNode* node) const {
        if (!node || node->isLeaf()) {
            return 0;
        }
        
        int max_child_depth = 0;
        for (const auto& child : node->children) {
            max_child_depth = std::max(max_child_depth, computeDepth(child.get()));
        }
        
        return 1 + max_child_depth;
    }
    
    /**
     * @brief Count leaf nodes recursively
     */
    int computeLeafCount(const TreeNode* node) const {
        if (!node) {
            return 0;
        }
        
        if (node->isLeaf()) {
            return 1;
        }
        
        int count = 0;
        for (const auto& child : node->children) {
            count += computeLeafCount(child.get());
        }
        
        return count;
    }
    
    /**
     * @brief Clamp a point to the domain bounds
     * 
     * @param point Query point
     * @return Point clamped to [min, max] in all dimensions
     */
    Point clampToBounds(const Point& point) const {
        Point clamped = point;
        const Point& min = bounds_.getMin();
        const Point& max = bounds_.getMax();
        
        for (size_t i = 0; i < N; ++i) {
            if (clamped[i] < min[i]) {
                clamped[i] = min[i];
            } else if (clamped[i] > max[i]) {
                clamped[i] = max[i];
            }
        }
        
        return clamped;
    }
    
    /**
     * @brief Collect all nodes (or just leaves) for VTK export
     */
    void collectNodes(const TreeNode* node, int depth, bool leaf_only,
                     std::vector<const TreeNode*>& nodes,
                     std::vector<int>& depths) const {
        if (!node) {
            return;
        }
        
        if (leaf_only) {
            if (node->isLeaf()) {
                nodes.push_back(node);
                depths.push_back(depth);
            }
        } else {
            nodes.push_back(node);
            depths.push_back(depth);
        }
        
        // Recurse to children
        for (const auto& child : node->children) {
            collectNodes(child.get(), depth + 1, leaf_only, nodes, depths);
        }
    }
    
    BoundingBox<N> bounds_;           ///< Domain bounds
    ScalarFunction func_;             ///< Function to cache
    SamplingTreeConfig config_;       ///< Configuration
    bool finalized_;                  ///< Whether tree is finalized
    
    std::unique_ptr<TreeNode> root_;  ///< Root of the tree
};

}  // namespace sampling_tree
