#include "histogram.h"
#include <algorithm>

std::vector<int> Histogram::compute(const Image& img, int ch) {
    std::vector<int> hist(256, 0);
    for (int r = 0; r < img.height(); r++)
        for (int c = 0; c < img.width(); c++)
            hist[img.at(r, c, ch)]++;
    return hist;
}
Image Histogram::equalize(const Image& img) {
    auto hist = compute(img);
    int total = img.width() * img.height();
    std::vector<uint8_t> lut(256);
    int cum = 0;
    for (int i = 0; i < 256; i++) { cum += hist[i]; lut[i] = static_cast<uint8_t>(255.0 * cum / total); }
    Image result(img.width(), img.height(), 1);
    for (int r = 0; r < img.height(); r++)
        for (int c = 0; c < img.width(); c++)
            result.at(r, c) = lut[img.at(r, c)];
    return result;
}
Image Histogram::stretch(const Image& img) {
    uint8_t mn = 255, mx = 0;
    for (int r = 0; r < img.height(); r++)
        for (int c = 0; c < img.width(); c++) { mn = std::min(mn, img.at(r,c)); mx = std::max(mx, img.at(r,c)); }
    Image result(img.width(), img.height(), 1);
    double range = mx - mn + 1e-8;
    for (int r = 0; r < img.height(); r++)
        for (int c = 0; c < img.width(); c++)
            result.at(r, c) = static_cast<uint8_t>(255.0 * (img.at(r,c) - mn) / range);
    return result;
}
std::vector<double> Histogram::normalize(const std::vector<int>& hist) {
    double total = 0;
    for (int v : hist) total += v;
    std::vector<double> norm(256);
    for (int i = 0; i < 256; i++) norm[i] = hist[i] / (total + 1e-8);
    return norm;
}
