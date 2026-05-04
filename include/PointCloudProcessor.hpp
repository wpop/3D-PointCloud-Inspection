#pragma once
#include <open3d/Open3D.h>
#include <memory>
#include <string>

/*
 * PointCloudProcessor.hpp
 *
 * This header file defines the PointCloudProcessor class, which provides methods 
 * for processing point clouds.
 */

class PointCloudProcessor {
public:
    static std::shared_ptr<open3d::geometry::PointCloud>
    load(const std::string& path);

    static std::shared_ptr<open3d::geometry::PointCloud>
    downsample(const std::shared_ptr<open3d::geometry::PointCloud>& cloud,
               double voxel);

    static void estimateNormals(
        const std::shared_ptr<open3d::geometry::PointCloud>& cloud,
        double radius);
};
