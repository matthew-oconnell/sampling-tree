#include <sampling_tree/SamplingTree.h>
#include <iostream>
#include <cmath>
#include <string>

using namespace sampling_tree;

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cout << "Usage: " << argv[0] << " <output.vtk> [function_type]\n";
        std::cout << "  function_type: constant, linear, step, sine, cubic (default: step)\n";
        return 1;
    }
    
    std::string output_file = argv[1];
    std::string func_type = (argc >= 3) ? argv[2] : "step";
    
    // Define the function to visualize
    std::function<double(double, double, double)> func;
    
    if (func_type == "constant") {
        func = [](double x, double y, double z) { return 42.0; };
    } else if (func_type == "linear") {
        func = [](double x, double y, double z) { return 2.0 * x + 3.0 * y + 4.0 * z; };
    } else if (func_type == "step") {
        func = [](double x, double y, double z) { return (x < 0.5) ? 0.0 : 10.0; };
    } else if (func_type == "sine") {
        func = [](double x, double y, double z) { 
            return std::sin(5.0 * x) * std::cos(5.0 * y); 
        };
    } else if (func_type == "cubic") {
        func = [](double x, double y, double z) { return x * x * x + y * y * y; };
    } else {
        std::cerr << "Unknown function type: " << func_type << "\n";
        return 1;
    }
    
    // Create the tree
    std::array<double, 3> min = {0.0, 0.0, 0.0};
    std::array<double, 3> max = {1.0, 1.0, 1.0};
    
    SamplingTreeConfig config;
    config.error_tolerance = 0.1;
    config.max_depth = 8;
    
    std::cout << "Building sampling tree for function: " << func_type << "\n";
    SamplingTree<3> tree(min, max, func, config);
    
    std::cout << "Tree depth: " << tree.getDepth() << "\n";
    std::cout << "Leaf count: " << tree.getLeafCount() << "\n";
    
    // Write VTK files
    std::string leaves_file = output_file;
    std::string all_nodes_file = output_file;
    
    // Insert "_leaves" and "_all" before the extension
    size_t dot_pos = output_file.find_last_of('.');
    if (dot_pos != std::string::npos) {
        leaves_file = output_file.substr(0, dot_pos) + "_leaves" + output_file.substr(dot_pos);
        all_nodes_file = output_file.substr(0, dot_pos) + "_all" + output_file.substr(dot_pos);
    } else {
        leaves_file = output_file + "_leaves.vtk";
        all_nodes_file = output_file + "_all.vtk";
    }
    
    std::cout << "Writing leaf nodes to: " << leaves_file << "\n";
    tree.writeVTK(leaves_file, true);  // Leaves only
    
    std::cout << "Writing all nodes to: " << all_nodes_file << "\n";
    tree.writeVTK(all_nodes_file, false);  // All nodes
    
    std::cout << "Done! Visualize with ParaView or VisIt\n";
    
    return 0;
}
