#pragma once
#include <string>

struct Config {
    double voxel_size = 0.005;
    double normal_radius = 0.01;

    double icp_max_distance = 0.02;
    int icp_iterations = 50;

    double plane_threshold = 0.01;
    int plane_ransac_n = 3;
    int plane_iterations = 1000;

    std::string output_dir = "output";
};

// A simple JSON loader (without external libraries)
class ConfigLoader {
public:
    static Config load(const std::string& path);
};
