#pragma once
#include "image.h"
#include <vector>

class Filters {
public:
    static Image convolve(const Image& img, const std::vector<std::vector<double>>& kernel);
    static Image gaussian_blur(const Image& img, int kernel_size = 5, double sigma = 1.0);
    static Image box_blur(const Image& img, int kernel_size = 3);
    static Image sharpen(const Image& img);
    static Image median_filter(const Image& img, int kernel_size = 3);
    static Image bilateral_filter(const Image& img, int d = 5, double sigma_color = 75, double sigma_space = 75);
private:
    static std::vector<std::vector<double>> generate_gaussian_kernel(int size, double sigma);
};
