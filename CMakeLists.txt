cmake_minimum_required(VERSION 3.10)
project(PointCloudInspection)

set(CMAKE_CXX_STANDARD 17)

find_package(Open3D REQUIRED)

include_directories(include)

add_executable(app
    src/main.cpp

    src/PointCloudProcessor.cpp
    src/PlaneDetector.cpp
    src/DefectDetector.cpp
    src/Visualization.cpp
    src/ICPAlignment.cpp
    src/Metrics.cpp
    src/Config.cpp
    src/Exporter.cpp
)

target_link_libraries(app Open3D::Open3D)
