#include "transforms.h"
#include <cmath>
#include <algorithm>

Image Transforms::resize(const Image& img, int nw, int nh) {
    Image result(nw, nh, img.channels());
    double sx = (double)img.width() / nw, sy = (double)img.height() / nh;
    for (int r = 0; r < nh; r++)
        for (int c = 0; c < nw; c++)
            for (int ch = 0; ch < img.channels(); ch++)
                result.at(r, c, ch) = img.at(std::min((int)(r*sy), img.height()-1), std::min((int)(c*sx), img.width()-1), ch);
    return result;
}
Image Transforms::flip_horizontal(const Image& img) {
    Image result(img.width(), img.height(), img.channels());
    for (int r = 0; r < img.height(); r++)
        for (int c = 0; c < img.width(); c++)
            for (int ch = 0; ch < img.channels(); ch++)
                result.at(r, c, ch) = img.at(r, img.width()-1-c, ch);
    return result;
}
Image Transforms::flip_vertical(const Image& img) {
    Image result(img.width(), img.height(), img.channels());
    for (int r = 0; r < img.height(); r++)
        for (int c = 0; c < img.width(); c++)
            for (int ch = 0; ch < img.channels(); ch++)
                result.at(r, c, ch) = img.at(img.height()-1-r, c, ch);
    return result;
}
Image Transforms::threshold(const Image& img, uint8_t thresh, uint8_t max_val) {
    Image result(img.width(), img.height(), 1);
    for (int r = 0; r < img.height(); r++)
        for (int c = 0; c < img.width(); c++)
            result.at(r, c) = (img.at(r, c) > thresh) ? max_val : 0;
    return result;
}
Image Transforms::crop(const Image& img, int x, int y, int w, int h) {
    Image result(w, h, img.channels());
    for (int r = 0; r < h; r++)
        for (int c = 0; c < w; c++)
            for (int ch = 0; ch < img.channels(); ch++)
                result.at(r, c, ch) = img.at(y+r, x+c, ch);
    return result;
}
Image Transforms::rotate(const Image& img, double deg) { return img.clone(); /* Simplified */ }
