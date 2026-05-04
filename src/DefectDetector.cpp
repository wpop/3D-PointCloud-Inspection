#include "DefectDetector.hpp"
#include <cmath>

// Compute the distance from each point in the cloud to the plane 
// defined by the equation ax + by + cz + d = 0, 
// where plane = (a, b, c, d).
std::vector<double> DefectDetector::computeDistances(
    const open3d::geometry::PointCloud& cloud,
    const Eigen::Vector4d& plane) {

    std::vector<double> d;

    for (auto& p : cloud.points_) {
        double dist =
            std::abs(plane[0]*p[0] +
                     plane[1]*p[1] +
                     plane[2]*p[2] +
                     plane[3]) /
            std::sqrt(plane.head<3>().squaredNorm());

        d.push_back(dist);
    }

    return d;
}

// Detect the indices of points whose distance to the plane is greater than the threshold.
std::vector<int> DefectDetector::detect(
    const std::vector<double>& d,
    double threshold) {

    std::vector<int> idx;
    for (int i = 0; i < d.size(); i++) {
        if (d[i] > threshold) idx.push_back(i);
    }
    return idx;
}
