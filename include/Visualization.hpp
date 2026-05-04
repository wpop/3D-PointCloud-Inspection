#pragma once
#include <memory>
#include <vector>
#include <open3d/Open3D.h>

/*
 * Visualization.hpp
 *
 * This header file defines the Visualization class, which provides methods for visualizing point clouds.
 */
class Visualization {
public:
    static void showWithDistances(
        const std::shared_ptr<open3d::geometry::PointCloud>& reference,
        const std::shared_ptr<open3d::geometry::PointCloud>& scan,
        const std::vector<double>& distances
    );
};
