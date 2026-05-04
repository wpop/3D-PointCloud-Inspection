#include "Exporter.hpp"
#include <fstream>
#include <iostream>
#include <cstdlib>

// Simple CSV and PNG exporter for metrics data. Uses gnuplot for PNG generation.
void Exporter::saveCSV(const std::vector<double>& d, const std::string& path) {
    std::ofstream f(path);
    if (!f.is_open()) {
        std::cerr << "Failed to open " << path << "\n";
        return;
    }

    f << "idx,dist\n";
    for (size_t i = 0; i < d.size(); ++i)
        f << i << "," << d[i] << "\n";

    std::cout << "Saved CSV: " << path << "\n";
}

// Saves the stats in a simple CSV format. The first line is the header, the second line is the values. 
// This allows for easy parsing and visualization in tools like Excel or gnuplot.
void Exporter::saveStats(const Stats& s, const std::string& path) {
    std::ofstream f(path);
    if (!f.is_open()) {
        std::cerr << "Failed to open " << path << "\n";
        return;
    }

    f << "mean,max,std\n";
    f << s.mean << "," << s.max << "," << s.stddev << "\n";

    std::cout << "Saved stats: " << path << "\n";
}

// Saves a histogram of the data in CSV format. The first line is the header, 
// and each subsequent line contains the bin center and count.
void Exporter::saveHistogram(const std::vector<double>& d, const std::string& path) {
    std::ofstream f(path);
    if (!f.is_open()) {
        std::cerr << "Failed to open " << path << "\n";
        return;
    }

    int bins = 50;
    double maxv = 1e-9;

    for (double v : d)
        if (v > maxv) maxv = v;

    std::vector<int> hist(bins, 0);

    for (double v : d) {
        int b = std::min((int)(v / maxv * bins), bins - 1);
        hist[b]++;
    }

    f << "x,count\n";
    for (int i = 0; i < bins; ++i) {
        double x = maxv * i / bins;
        f << x << "," << hist[i] << "\n";
    }

    std::cout << "Saved histogram: " << path << "\n";
}

// Generates a PNG histogram from the CSV data using gnuplot. It creates a temporary gnuplot script, runs it, 
// and checks if the PNG was created successfully.
void Exporter::generatePNG(const std::string& csv_path, const std::string& png_path) {

    std::ifstream test(csv_path);
    if (!test.is_open()) {
        std::cerr << "CSV not found\n";
        return;
    }

    std::string script_path = "/tmp/plot.gp";

    std::ofstream gp(script_path);

    gp <<
        "set terminal png size 1000,600\n"
        "set output '" << png_path << "'\n"
        "set datafile separator ','\n"
        "set key left top\n"
        "set grid\n"
        "set title 'Distance Histogram'\n"
        "set xlabel 'Distance'\n"
        "set ylabel 'Count'\n"
        "plot '" << csv_path << "' using 1:2 every ::1 with lines title 'hist'\n";

    gp.close();

    std::cout << "Running gnuplot...\n";

    int res = system(("gnuplot " + script_path).c_str());

    if (res != 0) {
        std::cerr << "gnuplot failed\n";
        return;
    }

    std::ifstream img(png_path, std::ios::binary);
    if (!img.is_open() || img.peek() == EOF) {
        std::cerr << "PNG not created\n";
    } else {
        std::cout << "✔ PNG generated: " << png_path << "\n";
    }
}
