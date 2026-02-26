#pragma once
#include "image.h"

class Morphology {
public:
    static Image dilate(const Image& img, int kernel_size = 3);
    static Image erode(const Image& img, int kernel_size = 3);
    static Image opening(const Image& img, int kernel_size = 3);
    static Image closing(const Image& img, int kernel_size = 3);
    static Image gradient(const Image& img, int kernel_size = 3);
};
