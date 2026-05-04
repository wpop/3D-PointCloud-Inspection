#pragma once
#include <memory>
#include <Eigen/Dense>
#include <open3d/Open3D.h>

/*******************************************************
 * ICPAlignment.hpp
 *
 * This header file defines the ICPAlignment class, which provides a method 
 * to compute the transformation matrix (4x4) using the Iterative Closest Point (ICP) algorithm. 
 * The compute function takes two point clouds (source and target) and returns the transformation matrix 
 * that aligns the source point cloud to the target point cloud. 
 * The function also allows specifying the maximum correspondence distance 
 * and the maximum number of iterations for the ICP algorithm.
 *******************************************************/

class ICPAlignment {
public:
    // Возвращает матрицу преобразования (4x4)
    static Eigen::Matrix4d compute(
        const std::shared_ptr<open3d::geometry::PointCloud>& source,
        const std::shared_ptr<open3d::geometry::PointCloud>& target,
        double max_correspondence_distance = 0.02,
        int max_iterations = 50
    );
};
