#pragma once
#include <vector>
#include <string>
#include <cstdint>

class Image {
public:
    Image();
    Image(int width, int height, int channels = 1);
    Image(const Image& other) = default;
    uint8_t& at(int row, int col, int ch = 0);
    uint8_t at(int row, int col, int ch = 0) const;
    int width() const { return width_; }
    int height() const { return height_; }
    int channels() const { return channels_; }
    bool load_ppm(const std::string& filepath);
    bool save_ppm(const std::string& filepath) const;
    Image to_grayscale() const;
    Image clone() const;
private:
    int width_, height_, channels_;
    std::vector<uint8_t> data_;
};
