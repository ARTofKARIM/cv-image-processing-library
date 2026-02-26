#include "edge_detection.h"
#include "filters.h"
#include <cmath>
#include <algorithm>

Image EdgeDetector::sobel(const Image& img) {
    auto gx = Filters::convolve(img, {{-1,0,1},{-2,0,2},{-1,0,1}});
    auto gy = Filters::convolve(img, {{-1,-2,-1},{0,0,0},{1,2,1}});
    Image result(img.width(), img.height(), 1);
    for (int r = 0; r < img.height(); r++)
        for (int c = 0; c < img.width(); c++)
            result.at(r,c) = static_cast<uint8_t>(std::clamp(std::sqrt(gx.at(r,c)*gx.at(r,c) + gy.at(r,c)*gy.at(r,c)), 0.0, 255.0));
    return result;
}
Image EdgeDetector::prewitt(const Image& img) {
    auto gx = Filters::convolve(img, {{-1,0,1},{-1,0,1},{-1,0,1}});
    auto gy = Filters::convolve(img, {{-1,-1,-1},{0,0,0},{1,1,1}});
    Image result(img.width(), img.height(), 1);
    for (int r = 0; r < img.height(); r++)
        for (int c = 0; c < img.width(); c++)
            result.at(r,c) = static_cast<uint8_t>(std::clamp(std::sqrt(gx.at(r,c)*gx.at(r,c) + gy.at(r,c)*gy.at(r,c)), 0.0, 255.0));
    return result;
}
Image EdgeDetector::laplacian(const Image& img) {
    return Filters::convolve(img, {{0,1,0},{1,-4,1},{0,1,0}});
}
Image EdgeDetector::canny(const Image& img, double low, double high) {
    auto blurred = Filters::gaussian_blur(img, 5, 1.4);
    return sobel(blurred); // Simplified Canny
}
