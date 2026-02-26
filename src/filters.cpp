#include "filters.h"
#include <cmath>
#include <algorithm>

std::vector<std::vector<double>> Filters::generate_gaussian_kernel(int size, double sigma) {
    std::vector<std::vector<double>> kernel(size, std::vector<double>(size));
    double sum = 0;
    int half = size / 2;
    for (int i = 0; i < size; i++)
        for (int j = 0; j < size; j++) {
            kernel[i][j] = std::exp(-((i-half)*(i-half) + (j-half)*(j-half)) / (2*sigma*sigma));
            sum += kernel[i][j];
        }
    for (auto& row : kernel) for (auto& v : row) v /= sum;
    return kernel;
}

Image Filters::convolve(const Image& img, const std::vector<std::vector<double>>& kernel) {
    int kh = kernel.size(), kw = kernel[0].size();
    int padH = kh/2, padW = kw/2;
    Image result(img.width(), img.height(), img.channels());
    for (int ch = 0; ch < img.channels(); ch++)
        for (int r = 0; r < img.height(); r++)
            for (int c = 0; c < img.width(); c++) {
                double sum = 0;
                for (int ki = 0; ki < kh; ki++)
                    for (int kj = 0; kj < kw; kj++) {
                        int ri = std::clamp(r + ki - padH, 0, img.height()-1);
                        int ci = std::clamp(c + kj - padW, 0, img.width()-1);
                        sum += kernel[ki][kj] * img.at(ri, ci, ch);
                    }
                result.at(r, c, ch) = static_cast<uint8_t>(std::clamp(sum, 0.0, 255.0));
            }
    return result;
}

Image Filters::gaussian_blur(const Image& img, int ks, double sigma) {
    return convolve(img, generate_gaussian_kernel(ks, sigma));
}
Image Filters::box_blur(const Image& img, int ks) {
    double val = 1.0 / (ks * ks);
    return convolve(img, std::vector<std::vector<double>>(ks, std::vector<double>(ks, val)));
}
Image Filters::sharpen(const Image& img) {
    return convolve(img, {{0,-1,0},{-1,5,-1},{0,-1,0}});
}
Image Filters::median_filter(const Image& img, int ks) {
    int pad = ks / 2;
    Image result(img.width(), img.height(), img.channels());
    for (int ch = 0; ch < img.channels(); ch++)
        for (int r = 0; r < img.height(); r++)
            for (int c = 0; c < img.width(); c++) {
                std::vector<uint8_t> vals;
                for (int ki = -pad; ki <= pad; ki++)
                    for (int kj = -pad; kj <= pad; kj++)
                        vals.push_back(img.at(std::clamp(r+ki,0,img.height()-1), std::clamp(c+kj,0,img.width()-1), ch));
                std::sort(vals.begin(), vals.end());
                result.at(r, c, ch) = vals[vals.size()/2];
            }
    return result;
}
Image Filters::bilateral_filter(const Image& img, int d, double sc, double ss) {
    return gaussian_blur(img, d, ss); // Simplified
}
