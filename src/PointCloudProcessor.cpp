#include "PointCloudProcessor.hpp"
#include <iostream>

// Implementation of PointCloudProcessor methods defined in PointCloudProcessor.hpp
std::shared_ptr<open3d::geometry::PointCloud>
PointCloudProcessor::load(const std::string& path) {
    auto cloud = std::make_shared<open3d::geometry::PointCloud>();

    if (!open3d::io::ReadPointCloud(path, *cloud)) {
        std::cerr << "Load failed\n";
        return nullptr;
    }

    return cloud;
}

// Downsample the point cloud using voxel grid filtering with the specified voxel size 
// and return the downsampled point cloud.
std::shared_ptr<open3d::geometry::PointCloud>
PointCloudProcessor::downsample(
    const std::shared_ptr<open3d::geometry::PointCloud>& cloud,
    double voxel) {

    return cloud->VoxelDownSample(voxel);
}

// Estimate the normals of the point cloud using a hybrid search method with the specified radius 
// and a maximum of 30 nearest neighbors.
void PointCloudProcessor::estimateNormals(
    const std::shared_ptr<open3d::geometry::PointCloud>& cloud,
    double radius) {

    cloud->EstimateNormals(
        open3d::geometry::KDTreeSearchParamHybrid(radius, 30));
}
