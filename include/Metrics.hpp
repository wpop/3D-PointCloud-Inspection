#pragma once
#include <vector>

// A simple struct to hold the computed statistics for a set of values.
struct Stats {
    double mean;
    double max;
    double stddev;
};

// The Metrics class provides a static method to compute statistics from a vector of double values.
class Metrics {
public:
    static Stats compute(const std::vector<double>& values);
};
