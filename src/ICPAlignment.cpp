#include "ICPAlignment.hpp"

// This function computes the transformation matrix (4x4) that aligns the source point cloud 
// to the target point cloud using the Iterative Closest Point (ICP) algorithm. 
// It takes in two shared pointers to Open3D point clouds, a maximum correspondence distance, 
// and a maximum number of iterations for the ICP algorithm. 
// The function returns the resulting transformation matrix as an Eigen::Matrix4d.
Eigen::Matrix4d ICPAlignment::compute(
    const std::shared_ptr<open3d::geometry::PointCloud>& source,
    const std::shared_ptr<open3d::geometry::PointCloud>& target,
    double max_correspondence_distance,
    int max_iterations) {

    using namespace open3d;

    // Initial transformation (identity)
    Eigen::Matrix4d init = Eigen::Matrix4d::Identity();

    // Stopping criteria
    pipelines::registration::ICPConvergenceCriteria criteria;
    criteria.max_iteration_ = max_iterations;

    // Point-to-plane ICP (предполагает нормали)
    auto result =
        pipelines::registration::RegistrationICP(
            *source,
            *target,
            max_correspondence_distance,
            init,
            pipelines::registration::TransformationEstimationPointToPlane(),
            criteria
        );

    return result.transformation_;
}
