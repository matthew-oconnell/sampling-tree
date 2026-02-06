#pragma once

#include <array>
#include <vector>
#include <stdexcept>
#include <cmath>

namespace sampling_tree {

/**
 * @brief N-dimensional axis-aligned bounding box
 * 
 * @tparam N Dimension (2 for 2D, 3 for 3D)
 */
template<size_t N>
class BoundingBox {
public:
    using Point = std::array<double, N>;
    
    /**
     * @brief Construct a bounding box from min and max points
     * 
     * @param min Minimum corner coordinates
     * @param max Maximum corner coordinates
     * @throws std::invalid_argument if min >= max in any dimension
     */
    BoundingBox(const Point& min, const Point& max) 
        : min_(min), max_(max) 
    {
        // Validate that min < max in all dimensions
        for (size_t i = 0; i < N; ++i) {
            if (min_[i] >= max_[i]) {
                throw std::invalid_argument(
                    "BoundingBox: min must be strictly less than max in all dimensions");
            }
        }
    }
    
    /**
     * @brief Check if a point is contained within the bounding box (inclusive)
     * 
     * @param point Point to test
     * @return true if point is inside or on the boundary
     */
    bool contains(const Point& point) const {
        for (size_t i = 0; i < N; ++i) {
            if (point[i] < min_[i] || point[i] > max_[i]) {
                return false;
            }
        }
        return true;
    }
    
    /**
     * @brief Get the minimum corner of the bounding box
     */
    const Point& getMin() const { return min_; }
    
    /**
     * @brief Get the maximum corner of the bounding box
     */
    const Point& getMax() const { return max_; }
    
    /**
     * @brief Get a specific corner of the bounding box
     * 
     * Corner indexing uses binary representation:
     * - In 2D: 0=(min,min), 1=(max,min), 2=(min,max), 3=(max,max)
     * - In 3D: 0=(min,min,min), 1=(max,min,min), ..., 7=(max,max,max)
     * 
     * @param index Corner index [0, 2^N)
     * @return Point at the specified corner
     */
    Point getCorner(size_t index) const {
        Point corner;
        for (size_t i = 0; i < N; ++i) {
            // Bit i of index determines if we use min or max for dimension i
            corner[i] = (index & (1 << i)) ? max_[i] : min_[i];
        }
        return corner;
    }
    
    /**
     * @brief Subdivide the bounding box into 2^N children
     * 
     * @return Vector of 2^N child bounding boxes
     */
    std::vector<BoundingBox<N>> subdivide() const {
        // Calculate midpoint
        Point mid;
        for (size_t i = 0; i < N; ++i) {
            mid[i] = 0.5 * (min_[i] + max_[i]);
        }
        
        // Create 2^N children
        const size_t num_children = 1 << N;  // 2^N
        std::vector<BoundingBox<N>> children;
        children.reserve(num_children);
        
        for (size_t child_idx = 0; child_idx < num_children; ++child_idx) {
            Point child_min, child_max;
            
            for (size_t i = 0; i < N; ++i) {
                // Bit i determines which half along dimension i
                if (child_idx & (1 << i)) {
                    // Upper half
                    child_min[i] = mid[i];
                    child_max[i] = max_[i];
                } else {
                    // Lower half
                    child_min[i] = min_[i];
                    child_max[i] = mid[i];
                }
            }
            
            children.emplace_back(child_min, child_max);
        }
        
        return children;
    }
    
    /**
     * @brief Get the center point of the bounding box
     */
    Point getCenter() const {
        Point center;
        for (size_t i = 0; i < N; ++i) {
            center[i] = 0.5 * (min_[i] + max_[i]);
        }
        return center;
    }
    
    /**
     * @brief Get the extent (size) along each dimension
     */
    Point getExtent() const {
        Point extent;
        for (size_t i = 0; i < N; ++i) {
            extent[i] = max_[i] - min_[i];
        }
        return extent;
    }

private:
    Point min_;  ///< Minimum corner
    Point max_;  ///< Maximum corner
};

}  // namespace sampling_tree
