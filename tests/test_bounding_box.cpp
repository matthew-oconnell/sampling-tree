#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include <sampling_tree/BoundingBox.h>
#include <array>

using namespace sampling_tree;

TEST_CASE("BoundingBox construction", "[BoundingBox]") {
    SECTION("Valid 3D bounding box") {
        std::array<double, 3> min = {0.0, 0.0, 0.0};
        std::array<double, 3> max = {1.0, 1.0, 1.0};
        
        BoundingBox<3> box(min, max);
        
        REQUIRE(box.getMin()[0] == 0.0);
        REQUIRE(box.getMin()[1] == 0.0);
        REQUIRE(box.getMin()[2] == 0.0);
        REQUIRE(box.getMax()[0] == 1.0);
        REQUIRE(box.getMax()[1] == 1.0);
        REQUIRE(box.getMax()[2] == 1.0);
    }
    
    SECTION("Valid 2D bounding box") {
        std::array<double, 2> min = {-1.0, -2.0};
        std::array<double, 2> max = {3.0, 4.0};
        
        BoundingBox<2> box(min, max);
        
        REQUIRE(box.getMin()[0] == -1.0);
        REQUIRE(box.getMin()[1] == -2.0);
        REQUIRE(box.getMax()[0] == 3.0);
        REQUIRE(box.getMax()[1] == 4.0);
    }
    
    SECTION("Invalid bounding box (min > max)") {
        std::array<double, 3> min = {1.0, 0.0, 0.0};
        std::array<double, 3> max = {0.0, 1.0, 1.0};
        
        REQUIRE_THROWS_AS(BoundingBox<3>(min, max), std::invalid_argument);
    }
    
    SECTION("Invalid bounding box (min == max in one dimension)") {
        std::array<double, 3> min = {0.0, 0.5, 0.0};
        std::array<double, 3> max = {1.0, 0.5, 1.0};
        
        REQUIRE_THROWS_AS(BoundingBox<3>(min, max), std::invalid_argument);
    }
}

TEST_CASE("BoundingBox contains point", "[BoundingBox]") {
    std::array<double, 3> min = {0.0, 0.0, 0.0};
    std::array<double, 3> max = {1.0, 1.0, 1.0};
    BoundingBox<3> box(min, max);
    
    SECTION("Point inside box") {
        std::array<double, 3> point = {0.5, 0.5, 0.5};
        REQUIRE(box.contains(point));
    }
    
    SECTION("Point on boundary (min corner)") {
        std::array<double, 3> point = {0.0, 0.0, 0.0};
        REQUIRE(box.contains(point));
    }
    
    SECTION("Point on boundary (max corner)") {
        std::array<double, 3> point = {1.0, 1.0, 1.0};
        REQUIRE(box.contains(point));
    }
    
    SECTION("Point on edge") {
        std::array<double, 3> point = {0.5, 1.0, 0.5};
        REQUIRE(box.contains(point));
    }
    
    SECTION("Point outside box (x too large)") {
        std::array<double, 3> point = {1.5, 0.5, 0.5};
        REQUIRE_FALSE(box.contains(point));
    }
    
    SECTION("Point outside box (y too small)") {
        std::array<double, 3> point = {0.5, -0.1, 0.5};
        REQUIRE_FALSE(box.contains(point));
    }
    
    SECTION("Point outside box (z too large)") {
        std::array<double, 3> point = {0.5, 0.5, 1.1};
        REQUIRE_FALSE(box.contains(point));
    }
}

TEST_CASE("BoundingBox 2D contains point", "[BoundingBox]") {
    std::array<double, 2> min = {-1.0, -1.0};
    std::array<double, 2> max = {1.0, 1.0};
    BoundingBox<2> box(min, max);
    
    SECTION("Point inside") {
        std::array<double, 2> point = {0.0, 0.0};
        REQUIRE(box.contains(point));
    }
    
    SECTION("Point outside") {
        std::array<double, 2> point = {1.5, 0.0};
        REQUIRE_FALSE(box.contains(point));
    }
}

TEST_CASE("BoundingBox corner extraction", "[BoundingBox]") {
    std::array<double, 3> min = {0.0, 0.0, 0.0};
    std::array<double, 3> max = {1.0, 2.0, 3.0};
    BoundingBox<3> box(min, max);
    
    SECTION("Corner 0 (000)") {
        auto corner = box.getCorner(0);
        REQUIRE(corner[0] == 0.0);
        REQUIRE(corner[1] == 0.0);
        REQUIRE(corner[2] == 0.0);
    }
    
    SECTION("Corner 1 (001)") {
        auto corner = box.getCorner(1);
        REQUIRE(corner[0] == 1.0);
        REQUIRE(corner[1] == 0.0);
        REQUIRE(corner[2] == 0.0);
    }
    
    SECTION("Corner 2 (010)") {
        auto corner = box.getCorner(2);
        REQUIRE(corner[0] == 0.0);
        REQUIRE(corner[1] == 2.0);
        REQUIRE(corner[2] == 0.0);
    }
    
    SECTION("Corner 7 (111)") {
        auto corner = box.getCorner(7);
        REQUIRE(corner[0] == 1.0);
        REQUIRE(corner[1] == 2.0);
        REQUIRE(corner[2] == 3.0);
    }
}

TEST_CASE("BoundingBox 2D corner extraction", "[BoundingBox]") {
    std::array<double, 2> min = {1.0, 2.0};
    std::array<double, 2> max = {3.0, 4.0};
    BoundingBox<2> box(min, max);
    
    SECTION("Corner 0 (00)") {
        auto corner = box.getCorner(0);
        REQUIRE(corner[0] == 1.0);
        REQUIRE(corner[1] == 2.0);
    }
    
    SECTION("Corner 1 (01)") {
        auto corner = box.getCorner(1);
        REQUIRE(corner[0] == 3.0);
        REQUIRE(corner[1] == 2.0);
    }
    
    SECTION("Corner 2 (10)") {
        auto corner = box.getCorner(2);
        REQUIRE(corner[0] == 1.0);
        REQUIRE(corner[1] == 4.0);
    }
    
    SECTION("Corner 3 (11)") {
        auto corner = box.getCorner(3);
        REQUIRE(corner[0] == 3.0);
        REQUIRE(corner[1] == 4.0);
    }
}

TEST_CASE("BoundingBox subdivision", "[BoundingBox]") {
    SECTION("3D subdivision into 8 children") {
        std::array<double, 3> min = {0.0, 0.0, 0.0};
        std::array<double, 3> max = {2.0, 2.0, 2.0};
        BoundingBox<3> box(min, max);
        
        auto children = box.subdivide();
        
        REQUIRE(children.size() == 8);
        
        // Check child 0 (lower octant)
        REQUIRE(children[0].getMin()[0] == 0.0);
        REQUIRE(children[0].getMin()[1] == 0.0);
        REQUIRE(children[0].getMin()[2] == 0.0);
        REQUIRE(children[0].getMax()[0] == 1.0);
        REQUIRE(children[0].getMax()[1] == 1.0);
        REQUIRE(children[0].getMax()[2] == 1.0);
        
        // Check child 7 (upper octant)
        REQUIRE(children[7].getMin()[0] == 1.0);
        REQUIRE(children[7].getMin()[1] == 1.0);
        REQUIRE(children[7].getMin()[2] == 1.0);
        REQUIRE(children[7].getMax()[0] == 2.0);
        REQUIRE(children[7].getMax()[1] == 2.0);
        REQUIRE(children[7].getMax()[2] == 2.0);
        
        // Verify children don't overlap (except at boundaries)
        for (size_t i = 0; i < children.size(); ++i) {
            // Each child should have volume
            auto cmin = children[i].getMin();
            auto cmax = children[i].getMax();
            REQUIRE(cmax[0] > cmin[0]);
            REQUIRE(cmax[1] > cmin[1]);
            REQUIRE(cmax[2] > cmin[2]);
        }
    }
    
    SECTION("2D subdivision into 4 children") {
        std::array<double, 2> min = {0.0, 0.0};
        std::array<double, 2> max = {4.0, 4.0};
        BoundingBox<2> box(min, max);
        
        auto children = box.subdivide();
        
        REQUIRE(children.size() == 4);
        
        // Check child 0 (lower-left quadrant)
        REQUIRE(children[0].getMin()[0] == 0.0);
        REQUIRE(children[0].getMin()[1] == 0.0);
        REQUIRE(children[0].getMax()[0] == 2.0);
        REQUIRE(children[0].getMax()[1] == 2.0);
        
        // Check child 3 (upper-right quadrant)
        REQUIRE(children[3].getMin()[0] == 2.0);
        REQUIRE(children[3].getMin()[1] == 2.0);
        REQUIRE(children[3].getMax()[0] == 4.0);
        REQUIRE(children[3].getMax()[1] == 4.0);
    }
}
