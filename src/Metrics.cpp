#include "Metrics.hpp"
#include <cmath>

/*
 * Computes the mean, standard deviation, and maximum of a vector of doubles.
 */
Stats Metrics::compute(const std::vector<double>& v) {
    Stats s{0, 0, 0};

    if (v.empty()) return s;

    double sum = 0;
    for (double x : v) {
        sum += x;
        if (x > s.max) s.max = x;
    }

    s.mean = sum / v.size();

    double var = 0;
    for (double x : v) {
        var += (x - s.mean) * (x - s.mean);
    }

    s.stddev = std::sqrt(var / v.size());
    return s;
}
