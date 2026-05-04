# 3D Surface Inspection (C++)

## Overview
Industrial-style 3D inspection pipeline for detecting surface deviations using point clouds.

## Features
- ICP alignment (point-to-plane)
- Plane fitting (RANSAC)
- Deviation measurement
- Heatmap visualization
- Statistical analysis

## Pipeline
Scan → Downsample → Normals → ICP → Plane → Distance → Metrics → Visualization

## Output
- Heatmap (blue=flat, red=defect)
- Mean / max / std deviation

## Build
mkdir build && cd build
cmake .. && make

## Run
./app

## Why this matters
Simulates real industrial metrology tasks (flatness, alignment, defect detection).

## Future Work
- DBSCAN clustering
- multi-plane segmentation
- GPU acceleration
