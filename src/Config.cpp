#include "Config.hpp"
#include <fstream>
#include <sstream>

// A very simple "key: value" parser
// Note: This is not a robust parser and is only intended for demonstration purposes.
static double findDouble(const std::string& s, const std::string& key, double def) {
    auto pos = s.find(key);
    if (pos == std::string::npos) return def;
    pos = s.find(":", pos);
    if (pos == std::string::npos) return def;
    return std::stod(s.substr(pos + 1));
}

// Similar to findDouble but for integers
static int findInt(const std::string& s, const std::string& key, int def) {
    auto pos = s.find(key);
    if (pos == std::string::npos) return def;
    pos = s.find(":", pos);
    if (pos == std::string::npos) return def;
    return std::stoi(s.substr(pos + 1));
}

// Load configuration from a file and return a Config object with the loaded values (or defaults if not found)
Config ConfigLoader::load(const std::string& path) {
    Config cfg;

    std::ifstream f(path);
    if (!f.is_open()) return cfg;

    std::stringstream buffer;
    buffer << f.rdbuf();
    std::string content = buffer.str();

    cfg.voxel_size = findDouble(content, "voxel_size", cfg.voxel_size);
    cfg.normal_radius = findDouble(content, "normal_radius", cfg.normal_radius);
    cfg.icp_max_distance = findDouble(content, "icp_max_distance", cfg.icp_max_distance);
    cfg.icp_iterations = findInt(content, "icp_iterations", cfg.icp_iterations);
    cfg.plane_threshold = findDouble(content, "plane_threshold", cfg.plane_threshold);
    cfg.plane_iterations = findInt(content, "plane_iterations", cfg.plane_iterations);

    return cfg;
}
