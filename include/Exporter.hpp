#pragma once
#include <vector>
#include <string>
#include "Metrics.hpp"

// This class is responsible for exporting data to various formats (CSV, PNG, etc.)
class Exporter {
public:
    static void saveCSV(const std::vector<double>& d, const std::string& path);
    static void saveStats(const Stats& s, const std::string& path);
    static void saveHistogram(const std::vector<double>& d, const std::string& path);
    static void generatePNG(const std::string& csv_path, const std::string& png_path);
};
