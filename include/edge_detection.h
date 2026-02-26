#pragma once
#include "image.h"

class EdgeDetector {
public:
    static Image sobel(const Image& img);
    static Image prewitt(const Image& img);
    static Image laplacian(const Image& img);
    static Image canny(const Image& img, double low_thresh = 50, double high_thresh = 150);
};
