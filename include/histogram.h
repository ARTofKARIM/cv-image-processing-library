#pragma once
#include "image.h"
#include <vector>

class Histogram {
public:
    static std::vector<int> compute(const Image& img, int channel = 0);
    static Image equalize(const Image& img);
    static Image stretch(const Image& img);
    static std::vector<double> normalize(const std::vector<int>& hist);
};
