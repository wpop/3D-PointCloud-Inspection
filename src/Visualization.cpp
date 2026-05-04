#include "Visualization.hpp"

/*
 * Shows the reference point cloud and the scan point cloud with colors representing distances.
 * @param reference The reference point cloud.
 * @param scan The scan point cloud.
 * @param distances The vector of distances from each scan point to the reference plane.
 */
void Visualization::showWithDistances(
    const std::shared_ptr<open3d::geometry::PointCloud>& reference,
    const std::shared_ptr<open3d::geometry::PointCloud>& scan,
    const std::vector<double>& distances) {

    using namespace open3d;

    // Копия scan для окрашивания
    auto colored = std::make_shared<geometry::PointCloud>(*scan);

    colored->colors_.resize(colored->points_.size());

    // Нормализация distances → [0,1]
    double max_d = 1e-9;
    for (double d : distances)
        if (d > max_d) max_d = d;

    for (size_t i = 0; i < colored->points_.size(); ++i) {
        double v = distances[i] / max_d;

        // heatmap: blue → red
        colored->colors_[i] = Eigen::Vector3d(v, 0.0, 1.0 - v);
    }

    reference->PaintUniformColor(Eigen::Vector3d(0.7, 0.7, 0.7));

    visualization::DrawGeometries(
        {reference, colored},
        "Inspection Result"
    );
}
