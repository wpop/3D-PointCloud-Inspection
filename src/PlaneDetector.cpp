#include "PlaneDetector.hpp"
#include <iostream>

/*
 * Detects a plane in the given point cloud using RANSAC.
 * @param cloud The point cloud to analyze.
 * @param distance_threshold The maximum distance for a point to be considered an inlier.
 * @param ransac_n The number of points to sample for each RANSAC iteration.
 * @param num_iterations The number of RANSAC iterations to perform.
 * @return The coefficients of the detected plane (a, b, c, d).
 */
Eigen::Vector4d PlaneDetector::detectPlane(
    const std::shared_ptr<open3d::geometry::PointCloud>& cloud,
    double distance_threshold,
    int ransac_n,
    int num_iterations) {

    auto result = cloud->SegmentPlane(
        distance_threshold,
        ransac_n,
        num_iterations
    );

    Eigen::Vector4d plane = std::get<0>(result);

    std::cout << "Plane detected: "
              << plane.transpose() << std::endl;

    return plane;
}
