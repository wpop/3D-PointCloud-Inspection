#pragma once
#include <open3d/Open3D.h>
#include <Eigen/Dense>
#include <vector>

// DefectDetector class for detecting defects in a point cloud based on distances to a plane model
class DefectDetector {
public:
    static std::vector<double> computeDistances(
        const open3d::geometry::PointCloud& cloud,
        const Eigen::Vector4d& plane);

    static std::vector<int> detect(
        const std::vector<double>& distances,
        double threshold);
};
