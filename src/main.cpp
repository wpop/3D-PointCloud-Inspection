#include <iostream>
#include <filesystem>

#include "PointCloudProcessor.hpp"
#include "ICPAlignment.hpp"
#include "PlaneDetector.hpp"
#include "DefectDetector.hpp"
#include "Metrics.hpp"
#include "Visualization.hpp"
#include "Exporter.hpp"
#include "Config.hpp"

namespace fs = std::filesystem;

/*
 * Main function for the 3D point cloud inspection application.
 */
int main(int argc, char** argv) {
    std::string ref = "data/reference.ply";
    std::string scan = "data/scan.ply";

    if (argc >= 3) {
        ref = argv[1];
        scan = argv[2];
    }

    // Create output directory if it doesn't exist
    std::string output_dir = fs::absolute("output").string();
    fs::create_directories(output_dir);

    std::cout << "Output dir: " << output_dir << "\n";

    auto reference = PointCloudProcessor::load(ref);
    auto cloud = PointCloudProcessor::load(scan);

    if (!reference || !cloud) {
        std::cerr << "Load failed\n";
        return -1;
    }

    // Downsample and estimate normals for better ICP results
    PointCloudProcessor::downsample(reference, 0.005);
    PointCloudProcessor::downsample(cloud, 0.005);

    PointCloudProcessor::estimateNormals(reference, 0.01);
    PointCloudProcessor::estimateNormals(cloud, 0.01);

    // Align scan to reference using ICP
    auto T = ICPAlignment::compute(cloud, reference);
    cloud->Transform(T);

    // Detect plane in reference and compute distances from scan points to this plane
    auto plane = PlaneDetector::detectPlane(reference, 0.01, 3, 1000);

    // Compute distances and statistics for defect detection
    auto distances = DefectDetector::computeDistances(*cloud, plane);
    auto stats = Metrics::compute(distances);

    std::cout << "Mean: " << stats.mean << "\n";

    // Save results to CSV and generate PNG histogram 
    std::string csv = output_dir + "/distances.csv";
    std::string hist = output_dir + "/hist.csv";
    std::string png = output_dir + "/hist.png";

    // Save distances and stats to CSV files
    Exporter::saveCSV(distances, csv);
    Exporter::saveStats(stats, output_dir + "/stats.csv");
    Exporter::saveHistogram(distances, hist);

    // PNG histogram generation 
    Exporter::generatePNG(hist, png);

    // Save aligned point cloud
    open3d::io::WritePointCloud(output_dir + "/aligned.ply", *cloud);

    // Visualize results
    Visualization::showWithDistances(reference, cloud, distances);

    return 0;
}
