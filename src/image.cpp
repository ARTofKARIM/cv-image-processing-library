#include "image.h"
#include <fstream>
#include <algorithm>

Image::Image() : width_(0), height_(0), channels_(1) {}
Image::Image(int w, int h, int c) : width_(w), height_(h), channels_(c), data_(w * h * c, 0) {}

uint8_t& Image::at(int r, int c, int ch) { return data_[(r * width_ + c) * channels_ + ch]; }
uint8_t Image::at(int r, int c, int ch) const { return data_[(r * width_ + c) * channels_ + ch]; }

Image Image::clone() const { Image img(*this); return img; }

Image Image::to_grayscale() const {
    if (channels_ == 1) return clone();
    Image gray(width_, height_, 1);
    for (int r = 0; r < height_; r++)
        for (int c = 0; c < width_; c++)
            gray.at(r, c) = static_cast<uint8_t>(0.299 * at(r, c, 0) + 0.587 * at(r, c, 1) + 0.114 * at(r, c, 2));
    return gray;
}

bool Image::load_ppm(const std::string& fp) {
    std::ifstream f(fp, std::ios::binary);
    if (!f) return false;
    std::string magic; int maxval;
    f >> magic >> width_ >> height_ >> maxval;
    f.get();
    channels_ = (magic == "P6") ? 3 : 1;
    data_.resize(width_ * height_ * channels_);
    f.read(reinterpret_cast<char*>(data_.data()), data_.size());
    return true;
}

bool Image::save_ppm(const std::string& fp) const {
    std::ofstream f(fp, std::ios::binary);
    if (!f) return false;
    f << (channels_ == 3 ? "P6" : "P5") << "\n" << width_ << " " << height_ << "\n255\n";
    f.write(reinterpret_cast<const char*>(data_.data()), data_.size());
    return true;
}
