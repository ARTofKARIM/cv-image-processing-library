#include "morphology.h"
#include <algorithm>

Image Morphology::dilate(const Image& img, int ks) {
    int pad = ks / 2;
    Image result(img.width(), img.height(), 1);
    for (int r = 0; r < img.height(); r++)
        for (int c = 0; c < img.width(); c++) {
            uint8_t max_val = 0;
            for (int ki = -pad; ki <= pad; ki++)
                for (int kj = -pad; kj <= pad; kj++)
                    max_val = std::max(max_val, img.at(std::clamp(r+ki,0,img.height()-1), std::clamp(c+kj,0,img.width()-1)));
            result.at(r, c) = max_val;
        }
    return result;
}
Image Morphology::erode(const Image& img, int ks) {
    int pad = ks / 2;
    Image result(img.width(), img.height(), 1);
    for (int r = 0; r < img.height(); r++)
        for (int c = 0; c < img.width(); c++) {
            uint8_t min_val = 255;
            for (int ki = -pad; ki <= pad; ki++)
                for (int kj = -pad; kj <= pad; kj++)
                    min_val = std::min(min_val, img.at(std::clamp(r+ki,0,img.height()-1), std::clamp(c+kj,0,img.width()-1)));
            result.at(r, c) = min_val;
        }
    return result;
}
Image Morphology::opening(const Image& img, int ks) { return dilate(erode(img, ks), ks); }
Image Morphology::closing(const Image& img, int ks) { return erode(dilate(img, ks), ks); }
Image Morphology::gradient(const Image& img, int ks) {
    auto d = dilate(img, ks), e = erode(img, ks);
    Image result(img.width(), img.height(), 1);
    for (int r = 0; r < img.height(); r++)
        for (int c = 0; c < img.width(); c++)
            result.at(r, c) = d.at(r, c) - e.at(r, c);
    return result;
}
