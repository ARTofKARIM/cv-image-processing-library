#pragma once
#include "image.h"

class Transforms {
public:
    static Image resize(const Image& img, int new_width, int new_height);
    static Image rotate(const Image& img, double angle_degrees);
    static Image flip_horizontal(const Image& img);
    static Image flip_vertical(const Image& img);
    static Image crop(const Image& img, int x, int y, int w, int h);
    static Image threshold(const Image& img, uint8_t thresh, uint8_t max_val = 255);
};
