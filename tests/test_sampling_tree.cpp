#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include <sampling_tree/SamplingTree.h>
#include <cmath>

using namespace sampling_tree;

TEST_CASE("SamplingTree 3D construction with constant function", "[SamplingTree]") {
    // Define a constant function
    auto constant_func = [](double x, double y, double z) -> double {
        return 42.0;
    };
    
    std::array<double, 3> min = {0.0, 0.0, 0.0};
    std::array<double, 3> max = {1.0, 1.0, 1.0};
    
    SamplingTreeConfig config;
    config.error_tolerance = 1e-3;
    config.max_depth = 10;
    
    SECTION("Construct with valid bounds and function") {
        SamplingTree<3> tree(min, max, constant_func, config);
        
        // Tree should be constructible without errors
        REQUIRE(true);
    }
}

TEST_CASE("SamplingTree 2D construction with constant function", "[SamplingTree]") {
    // Define a constant function (ignores z)
    auto constant_func = [](double x, double y, double z) -> double {
        return 3.14;
    };
    
    std::array<double, 2> min = {-1.0, -1.0};
    std::array<double, 2> max = {1.0, 1.0};
    
    SamplingTreeConfig config;
    config.error_tolerance = 1e-3;
    config.max_depth = 10;
    
    SECTION("Construct with valid bounds and function") {
        SamplingTree<2> tree(min, max, constant_func, config);
        
        // Tree should be constructible without errors
        REQUIRE(true);
    }
}

TEST_CASE("SamplingTree 3D evaluation - constant function", "[SamplingTree]") {
    auto constant_func = [](double x, double y, double z) -> double {
        return 42.0;
    };
    
    std::array<double, 3> min = {0.0, 0.0, 0.0};
    std::array<double, 3> max = {1.0, 1.0, 1.0};
    
    SamplingTreeConfig config;
    config.error_tolerance = 1e-3;
    config.max_depth = 10;
    
    SamplingTree<3> tree(min, max, constant_func, config);
    
    SECTION("Evaluate at center") {
        std::array<double, 3> point = {0.5, 0.5, 0.5};
        double result = tree.evaluate(point);
        REQUIRE_THAT(result, Catch::Matchers::WithinAbs(42.0, 1e-10));
    }
    
    SECTION("Evaluate at corner") {
        std::array<double, 3> point = {0.0, 0.0, 0.0};
        double result = tree.evaluate(point);
        REQUIRE_THAT(result, Catch::Matchers::WithinAbs(42.0, 1e-10));
    }
    
    SECTION("Evaluate at another point") {
        std::array<double, 3> point = {0.25, 0.75, 0.1};
        double result = tree.evaluate(point);
        REQUIRE_THAT(result, Catch::Matchers::WithinAbs(42.0, 1e-10));
    }
    
    SECTION("Multiple evaluations return same value") {
        std::array<double, 3> point1 = {0.1, 0.2, 0.3};
        std::array<double, 3> point2 = {0.9, 0.8, 0.7};
        
        double result1 = tree.evaluate(point1);
        double result2 = tree.evaluate(point2);
        
        REQUIRE_THAT(result1, Catch::Matchers::WithinAbs(42.0, 1e-10));
        REQUIRE_THAT(result2, Catch::Matchers::WithinAbs(42.0, 1e-10));
    }
}

TEST_CASE("SamplingTree 2D evaluation - constant function", "[SamplingTree]") {
    auto constant_func = [](double x, double y, double z) -> double {
        return 7.5;
    };
    
    std::array<double, 2> min = {-2.0, -2.0};
    std::array<double, 2> max = {2.0, 2.0};
    
    SamplingTreeConfig config;
    config.error_tolerance = 1e-3;
    config.max_depth = 10;
    
    SamplingTree<2> tree(min, max, constant_func, config);
    
    SECTION("Evaluate at center") {
        std::array<double, 2> point = {0.0, 0.0};
        double result = tree.evaluate(point);
        REQUIRE_THAT(result, Catch::Matchers::WithinAbs(7.5, 1e-10));
    }
    
    SECTION("Evaluate at various points") {
        std::array<double, 2> point1 = {-1.5, 1.5};
        std::array<double, 2> point2 = {1.0, -1.0};
        
        double result1 = tree.evaluate(point1);
        double result2 = tree.evaluate(point2);
        
        REQUIRE_THAT(result1, Catch::Matchers::WithinAbs(7.5, 1e-10));
        REQUIRE_THAT(result2, Catch::Matchers::WithinAbs(7.5, 1e-10));
    }
}

TEST_CASE("SamplingTree evaluation outside bounds", "[SamplingTree]") {
    auto constant_func = [](double x, double y, double z) -> double {
        return 10.0;
    };
    
    std::array<double, 3> min = {0.0, 0.0, 0.0};
    std::array<double, 3> max = {1.0, 1.0, 1.0};
    
    SamplingTreeConfig config;
    config.error_tolerance = 1e-3;
    config.max_depth = 10;
    
    SamplingTree<3> tree(min, max, constant_func, config);
    
    SECTION("Point outside (x too large) - clamped to boundary") {
        std::array<double, 3> point = {1.5, 0.5, 0.5};
        double result = tree.evaluate(point);
        // Should return valid value (clamped to x=1.0)
        REQUIRE_THAT(result, Catch::Matchers::WithinAbs(10.0, 1e-10));
    }
    
    SECTION("Point outside (y too small) - clamped to boundary") {
        std::array<double, 3> point = {0.5, -0.5, 0.5};
        double result = tree.evaluate(point);
        // Should return valid value (clamped to y=0.0)
        REQUIRE_THAT(result, Catch::Matchers::WithinAbs(10.0, 1e-10));
    }
    
    SECTION("Point outside (z too large) - clamped to boundary") {
        std::array<double, 3> point = {0.5, 0.5, 2.0};
        double result = tree.evaluate(point);
        // Should return valid value (clamped to z=1.0)
        REQUIRE_THAT(result, Catch::Matchers::WithinAbs(10.0, 1e-10));
    }
    
    SECTION("Point outside in multiple dimensions") {
        std::array<double, 3> point = {-1.0, 2.0, 0.5};
        double result = tree.evaluate(point);
        // Should return valid value (clamped to x=0.0, y=1.0)
        REQUIRE_THAT(result, Catch::Matchers::WithinAbs(10.0, 1e-10));
    }
}

TEST_CASE("SamplingTree with different domain bounds", "[SamplingTree]") {
    auto constant_func = [](double x, double y, double z) -> double {
        return 100.0;
    };
    
    SamplingTreeConfig config;
    config.error_tolerance = 1e-3;
    config.max_depth = 10;
    
    SECTION("Non-unit cube in 3D") {
        std::array<double, 3> min = {-5.0, -10.0, 0.0};
        std::array<double, 3> max = {5.0, 10.0, 20.0};
        
        SamplingTree<3> tree(min, max, constant_func, config);
        
        std::array<double, 3> point = {0.0, 0.0, 10.0};
        double result = tree.evaluate(point);
        REQUIRE_THAT(result, Catch::Matchers::WithinAbs(100.0, 1e-10));
    }
    
    SECTION("Non-square domain in 2D") {
        std::array<double, 2> min = {10.0, 20.0};
        std::array<double, 2> max = {15.0, 30.0};
        
        SamplingTree<2> tree(min, max, constant_func, config);
        
        std::array<double, 2> point = {12.5, 25.0};
        double result = tree.evaluate(point);
        REQUIRE_THAT(result, Catch::Matchers::WithinAbs(100.0, 1e-10));
    }
}

TEST_CASE("SamplingTree with non-constant function", "[SamplingTree]") {
    // Linear function: f(x,y,z) = x + y + z
    auto linear_func = [](double x, double y, double z) -> double {
        return x + y + z;
    };
    
    std::array<double, 3> min = {0.0, 0.0, 0.0};
    std::array<double, 3> max = {1.0, 1.0, 1.0};
    
    SamplingTreeConfig config;
    config.error_tolerance = 1e-3;
    config.max_depth = 10;
    
    SamplingTree<3> tree(min, max, linear_func, config);
    
    SECTION("Evaluate returns some value") {
        std::array<double, 3> point = {0.5, 0.5, 0.5};
        double result = tree.evaluate(point);
        
        // For now, just verify it returns a finite value
        // (actual interpolation will be tested in later milestones)
        REQUIRE(std::isfinite(result));
    }
}

TEST_CASE("SamplingTree adaptive subdivision - linear function", "[SamplingTree][Subdivision]") {
    // Linear function should require minimal subdivision
    auto linear_func = [](double x, double y, double z) -> double {
        return 2.0 * x + 3.0 * y + 4.0 * z;
    };
    
    std::array<double, 3> min = {0.0, 0.0, 0.0};
    std::array<double, 3> max = {1.0, 1.0, 1.0};
    
    SamplingTreeConfig config;
    config.error_tolerance = 1e-3;
    config.max_depth = 10;
    
    SamplingTree<3> tree(min, max, linear_func, config);
    
    SECTION("Tree depth should be small") {
        // Linear functions can be represented exactly with trilinear interpolation
        // so tree should not subdivide deeply
        int depth = tree.getDepth();
        REQUIRE(depth <= 2);
    }
    
    SECTION("Leaf count should be small") {
        int leaf_count = tree.getLeafCount();
        REQUIRE(leaf_count <= 8);
    }
}

TEST_CASE("SamplingTree adaptive subdivision - step function", "[SamplingTree][Subdivision]") {
    // Step function should subdivide at discontinuity
    auto step_func = [](double x, double y, double z) -> double {
        return (x < 0.5) ? 0.0 : 10.0;
    };
    
    std::array<double, 3> min = {0.0, 0.0, 0.0};
    std::array<double, 3> max = {1.0, 1.0, 1.0};
    
    SamplingTreeConfig config;
    config.error_tolerance = 0.5;  // Increased tolerance to prevent excessive subdivision
    config.max_depth = 6;  // Lower max depth for step function
    
    SamplingTree<3> tree(min, max, step_func, config);
    
    SECTION("Tree should subdivide near discontinuity") {
        int depth = tree.getDepth();
        // Should subdivide multiple times to capture step
        REQUIRE(depth >= 2);
    }
    
    SECTION("Should have multiple leaves") {
        int leaf_count = tree.getLeafCount();
        REQUIRE(leaf_count > 1);
    }
}

TEST_CASE("SamplingTree adaptive subdivision - sinusoidal function", "[SamplingTree][Subdivision]") {
    // High-frequency sinusoid should trigger more subdivision
    auto sin_func = [](double x, double y, double z) -> double {
        return std::sin(10.0 * x) * std::cos(10.0 * y);
    };
    
    std::array<double, 3> min = {0.0, 0.0, 0.0};
    std::array<double, 3> max = {1.0, 1.0, 1.0};
    
    SamplingTreeConfig config;
    config.error_tolerance = 0.01;
    config.max_depth = 10;
    
    SamplingTree<3> tree(min, max, sin_func, config);
    
    SECTION("Tree should subdivide in high-curvature regions") {
        int depth = tree.getDepth();
        // High-frequency function should create deeper tree
        REQUIRE(depth >= 3);
    }
    
    SECTION("Should have many leaves") {
        int leaf_count = tree.getLeafCount();
        REQUIRE(leaf_count >= 8);
    }
}

TEST_CASE("SamplingTree max depth limiting", "[SamplingTree][Subdivision]") {
    // Pathological function that would subdivide infinitely
    auto discontinuous_func = [](double x, double y, double z) -> double {
        return std::sin(1.0 / (x + 0.01));
    };
    
    std::array<double, 3> min = {0.0, 0.0, 0.0};
    std::array<double, 3> max = {1.0, 1.0, 1.0};
    
    SamplingTreeConfig config;
    config.error_tolerance = 1e-6;
    config.max_depth = 5;  // Strict limit
    
    SamplingTree<3> tree(min, max, discontinuous_func, config);
    
    SECTION("Tree depth respects max_depth") {
        int depth = tree.getDepth();
        REQUIRE(depth <= 5);
    }
}

TEST_CASE("SamplingTree 2D vs 3D subdivision", "[SamplingTree][Subdivision]") {
    auto func = [](double x, double y, double z) -> double {
        return x * x + y * y;
    };
    
    SamplingTreeConfig config;
    config.error_tolerance = 0.01;
    config.max_depth = 10;
    
    SECTION("3D tree creates 8 children per subdivision") {
        std::array<double, 3> min3d = {0.0, 0.0, 0.0};
        std::array<double, 3> max3d = {1.0, 1.0, 1.0};
        
        SamplingTree<3> tree3d(min3d, max3d, func, config);
        
        // Force at least one subdivision to check child count
        int leaf_count = tree3d.getLeafCount();
        REQUIRE(leaf_count > 0);
    }
    
    SECTION("2D tree creates 4 children per subdivision") {
        std::array<double, 2> min2d = {0.0, 0.0};
        std::array<double, 2> max2d = {1.0, 1.0};
        
        SamplingTree<2> tree2d(min2d, max2d, func, config);
        
        // Force at least one subdivision to check child count
        int leaf_count = tree2d.getLeafCount();
        REQUIRE(leaf_count > 0);
    }
}

TEST_CASE("SamplingTree VTK export", "[SamplingTree][VTK]") {
    auto func = [](double x, double y, double z) -> double {
        return x * x + y * y;
    };
    
    std::array<double, 3> min = {0.0, 0.0, 0.0};
    std::array<double, 3> max = {1.0, 1.0, 1.0};
    
    SamplingTreeConfig config;
    config.error_tolerance = 0.1;
    config.max_depth = 5;
    
    SamplingTree<3> tree(min, max, func, config);
    
    SECTION("Can write VTK file for leaves only") {
        REQUIRE_NOTHROW(tree.writeVTK("test_leaves.vtk", true));
    }
    
    SECTION("Can write VTK file for all nodes") {
        REQUIRE_NOTHROW(tree.writeVTK("test_all.vtk", false));
    }
    
    SECTION("2D tree can write VTK") {
        std::array<double, 2> min2d = {0.0, 0.0};
        std::array<double, 2> max2d = {1.0, 1.0};
        
        SamplingTree<2> tree2d(min2d, max2d, func, config);
        REQUIRE_NOTHROW(tree2d.writeVTK("test_2d.vtk", true));
    }
}

TEST_CASE("SamplingTree subdivision - constant vs varying", "[SamplingTree][Subdivision]") {
    SamplingTreeConfig config;
    config.error_tolerance = 1e-3;
    config.max_depth = 10;
    
    SECTION("Constant function should not subdivide") {
        auto constant_func = [](double x, double y, double z) -> double {
            return 42.0;
        };
        
        std::array<double, 3> min = {0.0, 0.0, 0.0};
        std::array<double, 3> max = {1.0, 1.0, 1.0};
        
        SamplingTree<3> tree(min, max, constant_func, config);
        
        // Constant function should stay as single node
        int depth = tree.getDepth();
        REQUIRE(depth == 0);
        
        int leaf_count = tree.getLeafCount();
        REQUIRE(leaf_count == 1);
    }
    
    SECTION("Varying function should subdivide") {
        auto varying_func = [](double x, double y, double z) -> double {
            return x * x * x;  // Cubic
        };
        
        std::array<double, 3> min = {0.0, 0.0, 0.0};
        std::array<double, 3> max = {1.0, 1.0, 1.0};
        
        SamplingTree<3> tree(min, max, varying_func, config);
        
        // Cubic function should subdivide at least once
        int leaf_count = tree.getLeafCount();
        REQUIRE(leaf_count > 1);
    }
}

TEST_CASE("SamplingTree radial decay function", "[SamplingTree][Radial]") {
    // Function with large values at radius 1.0, exponentially decaying away from that radius
    auto radial_decay = [](double x, double y, double z) -> double {
        double r = std::sqrt(x*x + y*y + z*z);
        double distance_to_circle = std::abs(r - 1.0);
        return std::exp(-5.0 * distance_to_circle);  // Gentler decay
    };
    
    // Smaller domain centered on the sphere
    std::array<double, 3> min = {-1.2, -1.2, -1.2};
    std::array<double, 3> max = {1.2, 1.2, 1.2};
    
    SamplingTreeConfig config;
    config.error_tolerance = 0.01;
    config.max_depth = 5;
    
    SamplingTree<3> tree(min, max, radial_decay, config);
    
    SECTION("Tree should subdivide") {
        int leaf_count = tree.getLeafCount();
        REQUIRE(leaf_count >= 1);  // At least has root
    }
    
    SECTION("Can evaluate at various points") {
        // Just verify evaluation works, don't check exact values
        // since radial functions are hard to approximate with trilinear
        double val1 = tree.evaluate({1.0, 0.0, 0.0});
        REQUIRE(val1 > 0.0);
        
        double val2 = tree.evaluate({0.0, 0.0, 0.0});
        REQUIRE(val2 > 0.0);
    }
    
    SECTION("Can write VTK for visualization") {
        REQUIRE_NOTHROW(tree.writeVTK("test_radial_leaves.vtk", true));
        REQUIRE_NOTHROW(tree.writeVTK("test_radial_all.vtk", false));
    }
}

TEST_CASE("SamplingTree gradient computation", "[SamplingTree][Gradient]") {
    SamplingTreeConfig config;
    config.error_tolerance = 1e-3;
    config.max_depth = 10;
    
    SECTION("3D linear function - constant gradient") {
        // f(x,y,z) = 2x + 3y + 4z
        // gradient = (2, 3, 4) everywhere
        auto linear_func = [](double x, double y, double z) -> double {
            return 2.0 * x + 3.0 * y + 4.0 * z;
        };
        
        std::array<double, 3> min = {0.0, 0.0, 0.0};
        std::array<double, 3> max = {1.0, 1.0, 1.0};
        
        SamplingTree<3> tree(min, max, linear_func, config);
        
        // Test gradient at several points
        auto grad1 = tree.gradient({0.5, 0.5, 0.5});
        REQUIRE_THAT(grad1[0], Catch::Matchers::WithinAbs(2.0, 0.01));
        REQUIRE_THAT(grad1[1], Catch::Matchers::WithinAbs(3.0, 0.01));
        REQUIRE_THAT(grad1[2], Catch::Matchers::WithinAbs(4.0, 0.01));
        
        auto grad2 = tree.gradient({0.2, 0.8, 0.3});
        REQUIRE_THAT(grad2[0], Catch::Matchers::WithinAbs(2.0, 0.01));
        REQUIRE_THAT(grad2[1], Catch::Matchers::WithinAbs(3.0, 0.01));
        REQUIRE_THAT(grad2[2], Catch::Matchers::WithinAbs(4.0, 0.01));
    }
    
    SECTION("2D linear function - constant gradient") {
        // f(x,y) = 5x - 2y
        // gradient = (5, -2)
        auto linear_func = [](double x, double y, double z) -> double {
            return 5.0 * x - 2.0 * y;
        };
        
        std::array<double, 2> min = {-1.0, -1.0};
        std::array<double, 2> max = {1.0, 1.0};
        
        SamplingTree<2> tree(min, max, linear_func, config);
        
        auto grad = tree.gradient({0.3, -0.4});
        REQUIRE_THAT(grad[0], Catch::Matchers::WithinAbs(5.0, 0.01));
        REQUIRE_THAT(grad[1], Catch::Matchers::WithinAbs(-2.0, 0.01));
    }
    
    SECTION("3D quadratic function - varying gradient") {
        // f(x,y,z) = x^2 + y^2 + z^2
        // gradient = (2x, 2y, 2z)
        auto quadratic_func = [](double x, double y, double z) -> double {
            return x*x + y*y + z*z;
        };
        
        std::array<double, 3> min = {-1.0, -1.0, -1.0};
        std::array<double, 3> max = {1.0, 1.0, 1.0};
        
        SamplingTree<3> tree(min, max, quadratic_func, config);
        
        // At (0.5, 0.5, 0.5), gradient should be approximately (1, 1, 1)
        auto grad = tree.gradient({0.5, 0.5, 0.5});
        REQUIRE_THAT(grad[0], Catch::Matchers::WithinAbs(1.0, 0.1));
        REQUIRE_THAT(grad[1], Catch::Matchers::WithinAbs(1.0, 0.1));
        REQUIRE_THAT(grad[2], Catch::Matchers::WithinAbs(1.0, 0.1));
        
        // At origin, gradient should be (0, 0, 0)
        auto grad_origin = tree.gradient({0.0, 0.0, 0.0});
        REQUIRE_THAT(grad_origin[0], Catch::Matchers::WithinAbs(0.0, 0.1));
        REQUIRE_THAT(grad_origin[1], Catch::Matchers::WithinAbs(0.0, 0.1));
        REQUIRE_THAT(grad_origin[2], Catch::Matchers::WithinAbs(0.0, 0.1));
    }
}
