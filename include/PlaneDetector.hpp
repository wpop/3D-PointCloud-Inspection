#pragma once

#include <open3d/Open3D.h>
#include <Eigen/Dense>
#include <memory>

/*
 * PlaneDetector.hpp
 *
 * This header file defines the PlaneDetector class, which provides a method 
 * to detect a plane in a point cloud using the RANSAC algorithm.
 */
class PlaneDetector {
public:
    // Detect plane using RANSAC
    static Eigen::Vector4d detectPlane(
        const std::shared_ptr<open3d::geometry::PointCloud>& cloud,
        double distance_threshold,
        int ransac_n,
        int num_iterations);
};
